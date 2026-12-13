#pragma once
#include <JuceHeader.h>
#include <array>
#include <atomic>
#include <cmath>
#include <algorithm>
#include "AllPhaseParameterLayout.h"
#include "PolyModMatrix32.h"
#include "VirusTI2ParityDSP.h"
#include "SchemaV3Migrator.h"

namespace Redtails::Synth {

/**
 * Lock-free, zero-allocation audio-thread bridge between JUCE APVTS
 * (Phases 1-4 parameters) and the Phase 4 PolyModMatrix32 + VirusTI2ParityDSP engines.
 *
 * Usage in PluginProcessor:
 *   1. Call ParamIDs::addAllPhasedParameters(layout) inside createParameterLayout().
 *   2. Call bridge.bindParameters(apvts) once in PluginProcessor constructor.
 *   3. Call bridge.prepare(sampleRate) in prepareToPlay().
 *   4. Call bridge.syncBlockParameters() at the top of processBlock().
 *   5. Per voice / control-rate tick, call bridge.evaluateModMatrix(sources) and read
 *      getMod(ModDestination32::...) for all 32 destinations.
 */
class PhasedAudioLoopBridge
{
public:
    static constexpr int kSlots   = PolyModMatrix32::kNumSlots;
    static constexpr int kTargets = PolyModMatrix32::kTargetsPerSlot;

    void bindParameters(juce::AudioProcessorValueTreeState& apvts)
    {
        // Cache atomic pointers for all 6 x 3 ModMatrix32 parameters
        for (int s = 0; s < kSlots; ++s)
        {
            slotSrcPtrs[s]  = apvts.getRawParameterValue(ParamIDs::modSlotSourceId(s));
            slotMutePtrs[s] = apvts.getRawParameterValue(ParamIDs::modSlotMuteId(s));
            for (int t = 0; t < kTargets; ++t)
            {
                slotDstPtrs[s][t] = apvts.getRawParameterValue(ParamIDs::modSlotDestId(s, t));
                slotAmtPtrs[s][t] = apvts.getRawParameterValue(ParamIDs::modSlotAmtId(s, t));
            }
        }

        // Cache Phase 2-4 voice/parity parameter pointers
        satCurvePtr       = apvts.getRawParameterValue(ParamIDs::satCurve);
        satDrivePtr       = apvts.getRawParameterValue(ParamIDs::satDrive);
        satRoutingPtr     = apvts.getRawParameterValue(ParamIDs::satRouting);
        satAutoGainPtr    = apvts.getRawParameterValue(ParamIDs::satAutoGain);

        ampSlopePtr       = apvts.getRawParameterValue(ParamIDs::ampSustainSlope);
        fltSlopePtr       = apvts.getRawParameterValue(ParamIDs::fltSustainSlope);

        cascadeModePtr    = apvts.getRawParameterValue(ParamIDs::fltCascadeMode);
        cascadeOverloadPtr= apvts.getRawParameterValue(ParamIDs::fltCascadeOverload);
        lofiModePtr       = apvts.getRawParameterValue(ParamIDs::satLoFiMode);
        lofiAmtPtr        = apvts.getRawParameterValue(ParamIDs::satLoFiAmount);
        knobQuantizePtr   = apvts.getRawParameterValue(ParamIDs::knobQuantizeMode);

        bound = true;
    }

    void prepare(double sampleRate) noexcept
    {
        currentSampleRate = std::max(1.0, sampleRate);
        modMatrix.reset();
        cascadeFilterL.prepare(currentSampleRate);
        cascadeFilterR.prepare(currentSampleRate);
        lofiSatL.reset();
        lofiSatR.reset();
        knobQuantizer.reset();
    }

    /**
     * Call once per processBlock() on the audio thread.
     * Pulls all 6 x 3 ModMatrix32 slot assignments from cached APVTS atomics.
     */
    void syncBlockParameters() noexcept
    {
        if (!bound)
            return;

        for (int s = 0; s < kSlots; ++s)
        {
            PolyModMatrix32::SlotConfig cfg {};
            cfg.sourceIndex = loadInt(slotSrcPtrs[s], 0);
            cfg.muted       = loadFloat(slotMutePtrs[s], 0.0f) >= 0.5f;

            for (int t = 0; t < kTargets; ++t)
            {
                const int dstIdx = std::clamp(loadInt(slotDstPtrs[s][t], 0), 0, PolyModMatrix32::kNumDests - 1);
                cfg.targets[t].destination = static_cast<ModDestination32>(dstIdx);
                cfg.targets[t].amount      = loadFloat(slotAmtPtrs[s][t], 0.0f);
            }
            modMatrix.setSlot(s, cfg);
        }
    }

    /**
     * Evaluates all 32 modulation destinations against the current 16-element source array.
     */
    /**
     * Copies the current block's 6x3 slot configuration into a per-voice PolyModMatrix32
     * for true polyphonic evaluation inside HyperION16Voice::renderNextBlock().
     */
    void copySlotsTo(PolyModMatrix32& target) const noexcept
    {
        for (int s = 0; s < kSlots; ++s)
            target.setSlot(s, modMatrix.getSlot(s));
    }

    void evaluateModMatrix(const std::array<float, PolyModMatrix32::kNumSources>& sources) noexcept
    {
        modMatrix.process(sources);
    }

    float getMod(ModDestination32 dest) const noexcept
    {
        return modMatrix.getDestinationMod(dest);
    }

    /**
     * Applies optional Phase 4 Analog Cascade Filter and Digital Lo-Fi Saturation
     * to a stereo sample pair, modulated by PolyModMatrix32 destinations.
     */
    void processParityInsertStereo(float& left, float& right,
                                   float baseCutoffHz, float baseReso) noexcept
    {
        const int poles = loadInt(cascadeModePtr, 0);
        if (poles > 0)
        {
            const float overload = std::clamp(
                loadFloat(cascadeOverloadPtr, 0.0f) + getMod(ModDestination32::VoiceSatDrive) * 0.5f,
                0.0f, 1.0f);
            const float modCutoff = std::clamp(
                baseCutoffHz * std::pow(2.0f, getMod(ModDestination32::F1Cutoff) * 3.0f),
                20.0f, static_cast<float>(currentSampleRate * 0.45));
            const float modReso = std::clamp(
                baseReso + getMod(ModDestination32::F1Resonance) * 0.5f,
                0.0f, 1.0f);

            left  = cascadeFilterL.processSample(left,  modCutoff, modReso, overload, poles);
            right = cascadeFilterR.processSample(right, modCutoff, modReso, overload, poles);
        }

        const int lofiModeIdx = loadInt(lofiModePtr, 0);
        if (lofiModeIdx > 0)
        {
            const auto mode = static_cast<DigitalLoFiSaturation::Mode>(lofiModeIdx);
            const float amt = std::clamp(
                loadFloat(lofiAmtPtr, 0.0f) + getMod(ModDestination32::VoiceSatDrive) * 0.5f,
                0.0f, 1.0f);
            left  = lofiSatL.processSample(left,  mode, amt);
            right = lofiSatR.processSample(right, mode, amt);
        }
    }

    /**
     * Applies optional Virus TI2 Knob Quantize stepping to a normalized parameter value.
     */
    float applyKnobQuantize(float normValue, double bpm) noexcept
    {
        const int mode = loadInt(knobQuantizePtr, 0);
        if (mode <= 0)
            return normValue;

        static constexpr double kBeatsPerStep[] = { 0.0, 1.0, 0.5, 0.25, 0.125 }; // Off, 1/4, 1/8, 1/16, 1/32
        const double safeBpm = std::clamp(bpm, 20.0, 300.0);
        const double secPerStep = (60.0 / safeBpm) * kBeatsPerStep[std::clamp(mode, 0, 4)];
        const int samplesPerStep = std::max(1, static_cast<int>(secPerStep * currentSampleRate));
        return knobQuantizer.process(normValue, samplesPerStep);
    }

    /**
     * Convenience state loader for PluginProcessor::setStateInformation().
     * Automatically migrates legacy v1/v2 XML states to Schema v3 before replacing APVTS state.
     */
    static bool loadMigratedState(juce::AudioProcessorValueTreeState& apvts,
                                  const void* data, int sizeInBytes)
    {
        std::unique_ptr<juce::XmlElement> xmlState(
            juce::AudioProcessor::getXmlFromBinary(data, sizeInBytes));
        if (xmlState == nullptr)
            return false;

        auto tree = juce::ValueTree::fromXml(*xmlState);
        if (!tree.isValid())
            return false;

        SchemaV3Migrator::migrateSinglePatchToV3(tree);
        apvts.replaceState(tree);
        return true;
    }

    float getAmpSustainSlope() const noexcept { return loadFloat(ampSlopePtr, 0.0f); }
    float getFltSustainSlope() const noexcept { return loadFloat(fltSlopePtr, 0.0f); }

private:
    static float loadFloat(const std::atomic<float>* ptr, float fallback) noexcept
    {
        return ptr != nullptr ? ptr->load(std::memory_order_relaxed) : fallback;
    }

    static int loadInt(const std::atomic<float>* ptr, int fallback) noexcept
    {
        return ptr != nullptr ? static_cast<int>(std::lround(ptr->load(std::memory_order_relaxed))) : fallback;
    }

    bool bound = false;
    double currentSampleRate = 44100.0;

    PolyModMatrix32 modMatrix;
    AnalogCascadeFilter cascadeFilterL, cascadeFilterR;
    DigitalLoFiSaturation lofiSatL, lofiSatR;
    KnobQuantizer knobQuantizer;

    std::array<std::atomic<float>*, kSlots> slotSrcPtrs {};
    std::array<std::atomic<float>*, kSlots> slotMutePtrs {};
    std::array<std::array<std::atomic<float>*, kTargets>, kSlots> slotDstPtrs {};
    std::array<std::array<std::atomic<float>*, kTargets>, kSlots> slotAmtPtrs {};

    std::atomic<float>* satCurvePtr        = nullptr;
    std::atomic<float>* satDrivePtr        = nullptr;
    std::atomic<float>* satRoutingPtr      = nullptr;
    std::atomic<float>* satAutoGainPtr     = nullptr;
    std::atomic<float>* ampSlopePtr        = nullptr;
    std::atomic<float>* fltSlopePtr        = nullptr;
    std::atomic<float>* cascadeModePtr     = nullptr;
    std::atomic<float>* cascadeOverloadPtr = nullptr;
    std::atomic<float>* lofiModePtr        = nullptr;
    std::atomic<float>* lofiAmtPtr         = nullptr;
    std::atomic<float>* knobQuantizePtr    = nullptr;
};

} // namespace Redtails::Synth
