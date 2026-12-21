#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Synth/Phase4ParameterDefs.h"
#include "Synth/SubNoiseRingMod.h"
#include <string>
#include <type_traits>
#include <unordered_map>

namespace {
template <typename T, typename = void>
struct HasLoadPresetByIdToTree : std::false_type {};

template <typename T>
struct HasLoadPresetByIdToTree<T, std::void_t<decltype(
    std::declval<T&>().loadPresetByIdToTree(
        std::declval<const juce::String&>(),
        std::declval<juce::ValueTree&>()))>> : std::true_type {};

struct HyperION16Sound : public juce::SynthesiserSound {
    bool appliesToNote(int) override { return true; }
    bool appliesToChannel(int) override { return true; }
};

class HyperION16Voice : public juce::SynthesiserVoice {
public:
    HyperION16Voice(int partIdx,
                    int voiceIdx,
                    const HyperION16AudioProcessor& procRef,
                    const Redtails::Synth::WavetableBank& bankRef,
                    Redtails::Synth::AnalogDriftEngine& driftRef,
                    const HyperION16AudioProcessor::PartParamValues& paramVals,
                    const Redtails::Synth::ArpeggiatorEngine& arpRef)
        : partIndex(partIdx),
          voiceIndex(voiceIdx),
          processor(procRef),
          bank(bankRef),
          driftEngine(driftRef),
          params(paramVals),
          arpEngine(arpRef) {}

    bool canPlaySound(juce::SynthesiserSound* s) override {
        return dynamic_cast<HyperION16Sound*>(s) != nullptr;
    }

    void startNote(int midiNoteNumber, float velocity, juce::SynthesiserSound*, int currentPitchWheelPosition) override {
        baseMidiNote = midiNoteNumber;
        noteVelocity = velocity;
        const double pwNorm = (static_cast<double>(currentPitchWheelPosition) - 8192.0) / 8192.0;
        const double pbRange = (pwNorm >= 0.0)
            ? static_cast<double>(params.pitchBendUp.load(std::memory_order_relaxed))
            : static_cast<double>(params.pitchBendDown.load(std::memory_order_relaxed));
        pitchWheelSemis = pwNorm * pbRange;

        const float glideAmt = params.portamentoTime.load(std::memory_order_relaxed);
        if (!hasPlayedNote || glideAmt <= 0.001f)
            currentGlideNote = static_cast<double>(midiNoteNumber);
        hasPlayedNote = true;
        oscSyncPhase = 0.0;

        const double sr = getSampleRate();
        if (std::abs(sr - preparedSampleRate) > 1.0e-3) {
            preparedSampleRate = sr;
            osc1.prepare(sr);
            osc2.prepare(sr);
            osc3.prepare(sr);
            subNoiseRingMod.prepare(sr);
            filter1Ladder.prepare(sr);
            filter1SEM.prepare(sr);
            filter2Ladder.prepare(sr);
            filter2SVF.prepare(sr);
            env1Amp.prepare(sr);
            env2Filter.prepare(sr);
            env3Mod.prepare(sr);
            env4Mod.prepare(sr);
            lfo1.prepare(sr);
            lfo2.prepare(sr);
            lfo3.prepare(sr);
            satDcL.prepare(sr);
            satDcR.prepare(sr);
        } else {
            filter1Ladder.reset();
            filter1SEM.reset();
            filter2Ladder.reset();
            filter2SVF.reset();
        }

        const bool lockPhase = (params.oscPhaseInit.load(std::memory_order_relaxed) > 0.5f);
        osc1.setExtendedOptions(
            params.wtInterpolation.load(std::memory_order_relaxed) < 0.5f,
            params.wtFormantShift.load(std::memory_order_relaxed),
            params.oscPunch.load(std::memory_order_relaxed),
            lockPhase,
            params.hypersawSubMix.load(std::memory_order_relaxed),
            params.hypersawSync.load(std::memory_order_relaxed) > 0.5f);
        osc1.triggerNoteOn(0.0);
        if (lockPhase) {
            osc2.resetPhases(0.0);
            osc3.resetPhases(0.0);
        } else {
            osc2.randomizePhases();
            osc3.randomizePhases();
        }

        subNoiseRingMod.reset(0x9E3779B9u ^ (static_cast<uint32_t>(voiceIndex + 1) * 2654435761u));
        osc3BuiltinPhase = 0.0;
        lastOsc3Mono = 0.0f;
        lastOsc2Mono = 0.0f;
        lofiHoldL = lofiHoldR = 0.0f;
        lofiRateCounter = 0;
        lofiFilterL = lofiFilterR = 0.0f;
        satDcL.reset();
        satDcR.reset();
        cascadeStateL.fill(0.0f);
        cascadeStateR.fill(0.0f);

        const float vintageAmt = params.vintageDrift.load(std::memory_order_relaxed);
        const float spreadAmt  = params.voiceSpread.load(std::memory_order_relaxed);
        const auto offsets = driftEngine.computeVoiceOffsets(voiceIndex, 1, vintageAmt, spreadAmt);
        voiceEnvScale = offsets.envMult;

        updateEnvelopeParameters();
        env1Amp.noteOn();
        env2Filter.noteOn();
        env3Mod.noteOn();
        env4Mod.noteOn();

        lfo1.triggerNoteOn(params.lfo1Retrig.load(std::memory_order_relaxed) > 0.5f, 0.0);
        lfo2.triggerNoteOn(params.lfo2Retrig.load(std::memory_order_relaxed) > 0.5f, 0.0);
        lfo3.triggerNoteOn(params.lfo3Retrig.load(std::memory_order_relaxed) > 0.5f, 0.0);
    }

    void stopNote(float, bool allowTailOff) override {
        if (allowTailOff) {
            env1Amp.noteOff();
            env2Filter.noteOff();
            env3Mod.noteOff();
            env4Mod.noteOff();
        } else {
            env1Amp.reset();
            env2Filter.reset();
            env3Mod.reset();
            env4Mod.reset();
            clearCurrentNote();
        }
    }

    void pitchWheelMoved(int newPitchWheelValue) override {
        const double pwNorm = (static_cast<double>(newPitchWheelValue) - 8192.0) / 8192.0;
        const double pbRange = (pwNorm >= 0.0)
            ? static_cast<double>(params.pitchBendUp.load(std::memory_order_relaxed))
            : static_cast<double>(params.pitchBendDown.load(std::memory_order_relaxed));
        pitchWheelSemis = pwNorm * pbRange;
    }

    void controllerMoved(int, int) override {}

    void renderNextBlock(juce::AudioBuffer<float>& outputBuffer, int startSample, int numSamples) override {
        if (!isVoiceActive() || numSamples <= 0)
            return;

        updateEnvelopeParameters();

        const auto bankId = static_cast<Redtails::Synth::SynthBankId>(
            static_cast<int>(params.osc1Bank.load(std::memory_order_relaxed)));
        const int waveIdx  = static_cast<int>(params.osc1Wave.load(std::memory_order_relaxed));
        const int wave2Idx = static_cast<int>(params.osc2Wave.load(std::memory_order_relaxed));
        const int wave3Idx = static_cast<int>(params.osc3Wave.load(std::memory_order_relaxed));
        const float wavePosBase = params.wavePos.load(std::memory_order_relaxed);

        const bool hsEnabled = (params.hypersawEnable.load(std::memory_order_relaxed) > 0.5f);
        const int unisonIdx = static_cast<int>(params.unisonVoices.load(std::memory_order_relaxed));
        static constexpr int kUnisonCounts[5] = { 1, 3, 5, 7, 9 };
        const int unisonCount = hsEnabled
            ? std::clamp(static_cast<int>(std::lround(params.hypersawDensity.load(std::memory_order_relaxed))), 1, 9)
            : kUnisonCounts[std::clamp(unisonIdx, 0, 4)];
        const float unisonDetuneBase = hsEnabled
            ? params.hypersawDetune.load(std::memory_order_relaxed)
            : params.unisonDetune.load(std::memory_order_relaxed);
        const float unisonSpreadBase = params.unisonSpread.load(std::memory_order_relaxed);
        const float unisonMixBase    = params.unisonMix.load(std::memory_order_relaxed);

        // Phase 4 TI2 Parity Voice Parameters
        const int   osc3ModeVal     = static_cast<int>(params.osc3Mode.load(std::memory_order_relaxed));
        const float oscBalanceVal   = std::clamp(params.oscBalance.load(std::memory_order_relaxed), -1.0f, 1.0f);
        const float osc1BalGain     = std::clamp(1.0f - std::max(0.0f, oscBalanceVal), 0.0f, 1.0f);
        const float osc2BalGain     = std::clamp(1.0f + std::min(0.0f, oscBalanceVal), 0.0f, 1.0f);
        const int   oscFmModeVal    = static_cast<int>(params.oscFmMode.load(std::memory_order_relaxed));
        const float oscFmAmtVal     = params.oscFmAmount.load(std::memory_order_relaxed);
        const bool  wtSteppedVal    = (params.wtInterpolation.load(std::memory_order_relaxed) < 0.5f);
        const float wtFormantVal    = params.wtFormantShift.load(std::memory_order_relaxed);
        const float oscPunchVal     = params.oscPunch.load(std::memory_order_relaxed);
        const bool  oscPhaseLockVal = (params.oscPhaseInit.load(std::memory_order_relaxed) > 0.5f);
        const float hsSubMixVal     = hsEnabled ? params.hypersawSubMix.load(std::memory_order_relaxed) : 0.0f;
        const bool  hsSyncVal       = hsEnabled && (params.hypersawSync.load(std::memory_order_relaxed) > 0.5f);
        const double fltKeyBase     = static_cast<double>(std::clamp(params.fltKeyBaseNote.load(std::memory_order_relaxed), 0.0f, 127.0f));
        const int   fltCascadePoles = std::clamp(static_cast<int>(params.fltCascadeMode.load(std::memory_order_relaxed)), 0, 4);
        const float fltCascadeDrive = params.fltCascadeOverload.load(std::memory_order_relaxed);
        const int   satLoFiModeVal  = static_cast<int>(params.satLoFiMode.load(std::memory_order_relaxed));
        const float satLoFiAmtVal   = params.satLoFiAmount.load(std::memory_order_relaxed);

        osc1.setExtendedOptions(wtSteppedVal, wtFormantVal, oscPunchVal, oscPhaseLockVal, hsSubMixVal, hsSyncVal);

        const float osc2MixBase  = params.osc2Mix.load(std::memory_order_relaxed);
        const float osc2SemiBase = params.osc2Semi.load(std::memory_order_relaxed);
        const float osc2FineBase = params.osc2Fine.load(std::memory_order_relaxed);
        const float osc3MixBase  = params.osc3Mix.load(std::memory_order_relaxed);
        const float osc3SemiBase = params.osc3Semi.load(std::memory_order_relaxed);
        const float osc3FineBase = params.osc3Fine.load(std::memory_order_relaxed);

        const float subMixBase    = params.subMix.load(std::memory_order_relaxed);
        const int   subShape      = static_cast<int>(params.subShape.load(std::memory_order_relaxed));
        const float noiseLevel    = params.noiseLevel.load(std::memory_order_relaxed);
        const float noiseColor    = params.noiseColor.load(std::memory_order_relaxed);
        const float ringModMixVal = std::clamp(params.ringModMix.load(std::memory_order_relaxed), 0.0f, 1.0f);

        const int rawFilter1Model = static_cast<int>(params.filter1Model.load(std::memory_order_relaxed));
        const auto filter1Model = static_cast<Redtails::Synth::Filter1Model>(
            std::clamp(rawFilter1Model, 0, static_cast<int>(Redtails::Synth::Filter1Model::DivaMultimode)));
        const auto filterRouting = static_cast<Redtails::Synth::DualFilterRouting>(
            static_cast<int>(params.filterRouting.load(std::memory_order_relaxed)));

        const float f1CutoffBase = params.filter1Cutoff.load(std::memory_order_relaxed);
        const float f1ResBase    = params.filter1Res.load(std::memory_order_relaxed);
        const float f1EnvAmt     = params.filter1EnvAmt.load(std::memory_order_relaxed);
        const float f1DriveBase  = params.filter1Drive.load(std::memory_order_relaxed);
        const float semMorphBase = params.semMorph.load(std::memory_order_relaxed);
        const float keyTrackAmt  = params.keyTrack.load(std::memory_order_relaxed);

        const float f2CutoffBase = params.filter2Cutoff.load(std::memory_order_relaxed);
        const float f2ResBase    = params.filter2Res.load(std::memory_order_relaxed);
        const float f2EnvAmt     = params.f2EnvAmt.load(std::memory_order_relaxed);
        const float f2Spread     = params.f2Spread.load(std::memory_order_relaxed);
        const int   f2Mode       = static_cast<int>(params.filter2Mode.load(std::memory_order_relaxed));

        const float vintageAmt   = params.vintageDrift.load(std::memory_order_relaxed);
        const float spreadBase   = params.voiceSpread.load(std::memory_order_relaxed);

        Redtails::Synth::PolyModSettings xmod;
        xmod.osc3ToOsc1Pitch = params.xmodOsc3Pitch.load(std::memory_order_relaxed);
        xmod.osc3ToWavePos   = params.xmodOsc3Wave.load(std::memory_order_relaxed);
        xmod.osc3ToF1Cutoff  = params.xmodOsc3Filt.load(std::memory_order_relaxed);
        xmod.env2ToOsc1Pitch = params.xmodEnv2Pitch.load(std::memory_order_relaxed);

        const float animate1 = params.animate1.load(std::memory_order_relaxed);
        const float animate2 = params.animate2.load(std::memory_order_relaxed);

        std::array<Redtails::Synth::ModSlot, Redtails::Synth::ModMatrixEngine::kNumSlots> slots;
        for (int s = 0; s < Redtails::Synth::ModMatrixEngine::kNumSlots; ++s) {
            const auto us = static_cast<size_t>(s);
            slots[us].source = static_cast<Redtails::Synth::ModSource>(
                static_cast<int>(params.modSlots[us].src.load(std::memory_order_relaxed)));
            slots[us].dest = static_cast<Redtails::Synth::ModDest>(
                static_cast<int>(params.modSlots[us].dst.load(std::memory_order_relaxed)));
            slots[us].amount = params.modSlots[us].amt.load(std::memory_order_relaxed);
        }
        Redtails::Synth::ModMatrixEngine::CompactSlotList compactSlots;
        compactSlots.buildFrom(slots);

        auto table1 = bank.getWavetable(bankId, waveIdx);
        auto table2 = bank.getWavetable(bankId, wave2Idx);
        auto table3 = bank.getWavetable(bankId, wave3Idx);
        if (table1 == nullptr)
            return;

        const auto offsets = driftEngine.computeVoiceOffsets(voiceIndex, numSamples, vintageAmt, spreadBase);
        const float voicePanPos = driftEngine.getPanPosition(voiceIndex);
        const double hostBpm = processor.getCurrentHostBpm();
        const float modWheel = processor.getModWheelValue();
        const float aftertouch = processor.getAftertouchValue();
        const float keyTrackBipolar = std::clamp(static_cast<float>(baseMidiNote - 60) / 48.0f, -1.0f, 1.0f);

        lfo1.setExtendedParameters(
            static_cast<Redtails::Synth::LFOMode>(static_cast<int>(params.lfo1Mode.load(std::memory_order_relaxed))),
            params.lfo1Contour.load(std::memory_order_relaxed),
            params.lfo1Keyfollow.load(std::memory_order_relaxed),
            baseMidiNote);
        lfo1.setParameters(
            static_cast<Redtails::Synth::LFOWaveform>(static_cast<int>(params.lfo1Wave.load(std::memory_order_relaxed))),
            params.lfo1Sync.load(std::memory_order_relaxed) > 0.5f,
            params.lfo1Rate.load(std::memory_order_relaxed),
            static_cast<Redtails::Synth::LFOSyncDivision>(static_cast<int>(params.lfo1Div.load(std::memory_order_relaxed))),
            hostBpm, 0.0f, cachedLfo1RateMod);
        lfo2.setExtendedParameters(
            static_cast<Redtails::Synth::LFOMode>(static_cast<int>(params.lfo2Mode.load(std::memory_order_relaxed))),
            params.lfo2Contour.load(std::memory_order_relaxed),
            params.lfo2Keyfollow.load(std::memory_order_relaxed),
            baseMidiNote);
        lfo2.setParameters(
            static_cast<Redtails::Synth::LFOWaveform>(static_cast<int>(params.lfo2Wave.load(std::memory_order_relaxed))),
            params.lfo2Sync.load(std::memory_order_relaxed) > 0.5f,
            params.lfo2Rate.load(std::memory_order_relaxed),
            static_cast<Redtails::Synth::LFOSyncDivision>(static_cast<int>(params.lfo2Div.load(std::memory_order_relaxed))),
            hostBpm, 0.0f, cachedLfo2RateMod);
        lfo3.setParameters(
            static_cast<Redtails::Synth::LFOWaveform>(static_cast<int>(params.lfo3Wave.load(std::memory_order_relaxed))),
            params.lfo3Sync.load(std::memory_order_relaxed) > 0.5f,
            params.lfo3Rate.load(std::memory_order_relaxed),
            static_cast<Redtails::Synth::LFOSyncDivision>(static_cast<int>(params.lfo3Div.load(std::memory_order_relaxed))),
            hostBpm, 0.0f, 0.0f);

        float lfo1Val = 0.0f;
        float lfo2Val = 0.0f;
        float lfo3Val = 0.0f;

        const float glideTimeAmt = params.portamentoTime.load(std::memory_order_relaxed);
        const float osc1SemiOff  = params.osc1Semi.load(std::memory_order_relaxed);
        const float osc1FineOff  = params.osc1Fine.load(std::memory_order_relaxed);
        const bool  oscSyncOn    = (params.oscSync.load(std::memory_order_relaxed) > 0.5f);
        if (glideTimeAmt <= 0.001f)
            currentGlideNote = static_cast<double>(baseMidiNote);
        const double baseNote = currentGlideNote + pitchWheelSemis + offsets.pitchSemis;
        const float keyTrackRatio = static_cast<float>(std::pow(2.0, (baseNote - fltKeyBase) * static_cast<double>(keyTrackAmt) / 12.0));
        const float f2StereoSpreadMult = std::pow(2.0f, ((voiceIndex % 2 == 0) ? -f2Spread : f2Spread) * 0.75f);
        const float f1BaseScaled = f1CutoffBase * offsets.cutoffMult * keyTrackRatio;
        const float f2BaseScaled = f2CutoffBase * offsets.cutoffMult * keyTrackRatio * f2StereoSpreadMult;
        const double invSrSafe = 1.0 / std::max(8000.0, getSampleRate());

        const float gainScale = noteVelocity * 0.28f;
        const float noiseColorBipolar = std::clamp(noiseColor * 2.0f - 1.0f, -1.0f, 1.0f);
        const auto subWave = (subShape == 0) ? Redtails::Synth::SubWaveform::Sine
                           : (subShape == 1) ? Redtails::Synth::SubWaveform::Triangle
                                             : Redtails::Synth::SubWaveform::Square;

        float* outL = outputBuffer.getWritePointer(0);
        float* outR = outputBuffer.getNumChannels() > 1 ? outputBuffer.getWritePointer(1) : outL;

        Redtails::Synth::ModMatrixEngine::SourceValues modSources;
        Redtails::Synth::ModMatrixEngine::DestOffsets modDests;

        float osc2Mix = osc2MixBase;
        float osc3Mix = osc3MixBase;
        float subMix  = subMixBase;
        float f1EnvOctaves = 0.0f;
        float f1Res = f1ResBase;
        float f1Drive = f1DriveBase;
        float semMorph = semMorphBase;
        float voiceGainL = offsets.gainL;
        float voiceGainR = offsets.gainR;

        const bool hasAudioRateFilterFM = (xmod.osc3ToF1Cutoff > 0.001f);
        const bool osc3ForcedByMod = (xmod.osc3ToOsc1Pitch > 0.001f)
                                  || (xmod.osc3ToWavePos > 0.001f)
                                  || hasAudioRateFilterFM
                                  || (oscFmAmtVal > 0.001f && oscFmModeVal >= 3);
        const int effectiveOsc3Mode = (osc3ModeVal != 0) ? osc3ModeVal : (osc3ForcedByMod ? 6 : 0);
        const float lofiBitSteps = (satLoFiModeVal == 1 && satLoFiAmtVal > 0.001f)
            ? std::pow(2.0f, 12.0f - satLoFiAmtVal * 10.0f) : 1.0f;
        const float lofiInvBitSteps = 1.0f / lofiBitSteps;
        float cachedCascadeG = 0.5f;
        int controlCounter = 0;
        const int initialNumSamples = numSamples;
        float lastE1 = 0.0f;
        float lastE2 = 0.0f;
        float lastE3 = 0.0f;
        float lastE4 = 0.0f;

        while (--numSamples >= 0) {
            const float e1 = env1Amp.getNextSample();
            const float e2 = env2Filter.getNextSample();
            const float e3 = env3Mod.getNextSample();
            const float e4 = env4Mod.getNextSample();
            lastE1 = e1;
            lastE2 = e2;
            lastE3 = e3;
            lastE4 = e4;

            if (controlCounter == 0) {
                const int ctrlStepSamples = std::min(8, numSamples + 1);
                lfo1Val = lfo1.advanceBlock(ctrlStepSamples);
                lfo2Val = lfo2.advanceBlock(ctrlStepSamples);
                lfo3Val = lfo3.advanceBlock(ctrlStepSamples);

                modSources.set(Redtails::Synth::ModSource::Env1Amp,    e1);
                modSources.set(Redtails::Synth::ModSource::Env2Filter, e2);
                modSources.set(Redtails::Synth::ModSource::Env3Mod,    e3);
                modSources.set(Redtails::Synth::ModSource::LFO1,       lfo1Val);
                modSources.set(Redtails::Synth::ModSource::LFO2,       lfo2Val);
                modSources.set(Redtails::Synth::ModSource::LFO3,       lfo3Val);
                modSources.set(Redtails::Synth::ModSource::Velocity,   noteVelocity);
                modSources.set(Redtails::Synth::ModSource::ModWheel,   modWheel);
                modSources.set(Redtails::Synth::ModSource::Aftertouch, aftertouch);
                modSources.set(Redtails::Synth::ModSource::KeyTrack,   keyTrackBipolar);
                modSources.set(Redtails::Synth::ModSource::Animate1,   animate1);
                modSources.set(Redtails::Synth::ModSource::Animate2,   animate2);
                modSources.set(Redtails::Synth::ModSource::Env4Mod,    e4);

                Redtails::Synth::ModMatrixEngine::evaluateCompact(compactSlots, modSources, modDests);

                auto getMod = [&](Redtails::Synth::ModDest d) noexcept {
                    return modDests.get(d) + arpEngine.getParamLaneOffsetForDest(static_cast<int>(d));
                };

                cachedLfo1RateMod = getMod(Redtails::Synth::ModDest::LFO1Rate) * 3.0f;
                cachedLfo2RateMod = getMod(Redtails::Synth::ModDest::LFO2Rate) * 3.0f;

                osc2Mix = std::clamp(osc2MixBase + getMod(Redtails::Synth::ModDest::Osc2Mix), 0.0f, 1.0f);
                osc3Mix = std::clamp(osc3MixBase + getMod(Redtails::Synth::ModDest::Osc3Mix), 0.0f, 1.0f);
                subMix  = std::clamp(subMixBase  + getMod(Redtails::Synth::ModDest::SubMix),  0.0f, 1.0f);

                if (glideTimeAmt > 0.001f) {
                    const double tauSec = 0.005 + static_cast<double>(glideTimeAmt * glideTimeAmt) * 1.5;
                    const double alpha  = 1.0 - std::exp(-static_cast<double>(ctrlStepSamples) * invSrSafe / tauSec);
                    currentGlideNote += (static_cast<double>(baseMidiNote) - currentGlideNote) * alpha;
                }
                const double activeBaseNote = currentGlideNote + pitchWheelSemis + offsets.pitchSemis;
                const double osc1ModSemis = static_cast<double>(getMod(Redtails::Synth::ModDest::Osc1Pitch)) * 24.0;
                const double freq1 = 440.0 * std::pow(2.0, (activeBaseNote + static_cast<double>(osc1SemiOff + osc1FineOff * 0.01f) + osc1ModSemis - 69.0) / 12.0);
                cachedFreq1Hz = static_cast<float>(freq1);

                const float effWavePos = std::clamp(wavePosBase + getMod(Redtails::Synth::ModDest::Osc1WavePos), 0.0f, 1.0f);
                const float effDetune  = std::clamp(unisonDetuneBase + getMod(Redtails::Synth::ModDest::UnisonDetune), 0.0f, 1.0f);

                osc1.setFrequency(freq1);
                osc1.setMorphPosition(effWavePos);
                osc1.setUnison(unisonCount, effDetune, unisonSpreadBase, unisonMixBase);

                if (osc2Mix > 0.001f || ringModMixVal > 0.001f || (oscFmAmtVal > 0.001f && oscFmModeVal <= 1)) {
                    const double osc2ModSemis = static_cast<double>(getMod(Redtails::Synth::ModDest::Osc2Pitch)) * 24.0;
                    const double freq2 = 440.0 * std::pow(2.0, (activeBaseNote + static_cast<double>(osc2SemiBase + osc2FineBase * 0.01f) + osc2ModSemis - 69.0) / 12.0);
                    osc2.setFrequency(freq2);
                    osc2.setMorphPosition(effWavePos);
                    osc2.setUnison(1, 0.0f, 0.0f);
                }

                const bool needOsc3Ctrl = (osc3Mix > 0.001f) || (xmod.osc3ToOsc1Pitch > 0.001f)
                                       || (xmod.osc3ToWavePos > 0.001f) || hasAudioRateFilterFM
                                       || (oscFmAmtVal > 0.001f && oscFmModeVal >= 3);
                if (needOsc3Ctrl && effectiveOsc3Mode != 0) {
                    const double osc3ModSemis = static_cast<double>(getMod(Redtails::Synth::ModDest::Osc3Pitch)) * 24.0;
                    const double freq3 = (effectiveOsc3Mode == 1)
                        ? freq1
                        : 440.0 * std::pow(2.0, (activeBaseNote + static_cast<double>(osc3SemiBase + osc3FineBase * 0.01f) + osc3ModSemis - 69.0) / 12.0);
                    cachedOsc3Inc = std::min(0.48, freq3 * invSrSafe);
                    if (effectiveOsc3Mode == 1 || effectiveOsc3Mode == 6) {
                        osc3.setFrequency(freq3);
                        osc3.setMorphPosition(1.0f - effWavePos);
                        osc3.setUnison(1, 0.0f, 0.0f);
                    }
                }

                f1EnvOctaves = (e2 * f1EnvAmt * 5.5f) + (getMod(Redtails::Synth::ModDest::Filter1Cutoff) * 5.0f);
                if (fltCascadePoles > 0) {
                    const float cCut = std::clamp(f1BaseScaled * std::pow(2.0f, f1EnvOctaves), 40.0f, 18000.0f);
                    cachedCascadeG = std::clamp(1.0f - std::exp(-6.2831853f * cCut * static_cast<float>(invSrSafe)), 0.001f, 0.99f);
                }
                f1Res        = std::clamp(f1ResBase + getMod(Redtails::Synth::ModDest::Filter1Res), 0.0f, 1.0f);
                f1Drive      = std::clamp(f1DriveBase + getMod(Redtails::Synth::ModDest::Filter1Drive), 0.0f, 1.0f);
                semMorph     = std::clamp(semMorphBase + getMod(Redtails::Synth::ModDest::SEMMorph), 0.0f, 1.0f);

                const float f2Octaves = (e2 * f2EnvAmt * 5.0f) + (getMod(Redtails::Synth::ModDest::Filter2Cutoff) * 5.0f);
                const float f2Cut = std::clamp(f2BaseScaled * std::pow(2.0f, f2Octaves), 20.0f, 19500.0f);
                const float f2Res = std::clamp(f2ResBase + getMod(Redtails::Synth::ModDest::Filter2Res), 0.0f, 1.0f);
                Redtails::Synth::configureFilter2Mode(f2Mode, f2Cut, f2Res, filter2Ladder, filter2SVF);

                const float spreadMod = getMod(Redtails::Synth::ModDest::VoiceSpread);
                if (std::abs(spreadMod) > 1.0e-5f) {
                    const float effSpread = std::clamp(spreadBase + spreadMod, 0.0f, 1.0f);
                    const float pan = std::clamp(voicePanPos * effSpread, -1.0f, 1.0f);
                    const float angle = (pan + 1.0f) * 0.78539816f;
                    voiceGainL = std::cos(angle);
                    voiceGainR = std::sin(angle);
                } else {
                    voiceGainL = offsets.gainL;
                    voiceGainR = offsets.gainR;
                }
            }

            if (controlCounter == 0 || hasAudioRateFilterFM) {
                const float audioRateOct = lastOsc3Mono * xmod.osc3ToF1Cutoff * 3.5f;
                const float f1Cut = std::clamp(
                    f1BaseScaled * std::pow(2.0f, f1EnvOctaves + audioRateOct),
                    20.0f, 19500.0f);

                Redtails::Synth::configureFilter1Model(
                    filter1Model, f1Cut, f1Res, f1Drive, filter1Ladder, filter1SEM);
            }
            controlCounter = (controlCounter + 1) & 7;

            if (oscSyncOn) {
                oscSyncPhase += static_cast<double>(cachedFreq1Hz) * invSrSafe;
                if (oscSyncPhase >= 1.0) {
                    oscSyncPhase -= std::floor(oscSyncPhase);
                    osc2.resetPhases(0.0);
                }
            }

            float s3L = 0.0f, s3R = 0.0f;
            const bool needOsc3 = (osc3Mix > 0.001f) || (xmod.osc3ToOsc1Pitch > 0.001f)
                               || (xmod.osc3ToWavePos > 0.001f) || hasAudioRateFilterFM
                               || (oscFmAmtVal > 0.001f && oscFmModeVal >= 3);
            if (needOsc3 && effectiveOsc3Mode != 0) {
                if (effectiveOsc3Mode >= 2 && effectiveOsc3Mode <= 5) {
                    // Built-in TI2 Osc 3 analog waveforms: 2=Saw, 3=Pulse, 4=Triangle, 5=Sine (6=Wavetable falls through to table3)
                    float s3 = 0.0f;
                    if (effectiveOsc3Mode == 2)      s3 = static_cast<float>(2.0 * osc3BuiltinPhase - 1.0);
                    else if (effectiveOsc3Mode == 3) s3 = (osc3BuiltinPhase < 0.5) ? 0.9f : -0.9f;
                    else if (effectiveOsc3Mode == 4) s3 = static_cast<float>((osc3BuiltinPhase < 0.5) ? (4.0 * osc3BuiltinPhase - 1.0) : (3.0 - 4.0 * osc3BuiltinPhase));
                    else                       s3 = static_cast<float>(std::sin(osc3BuiltinPhase * juce::MathConstants<double>::twoPi));
                    osc3BuiltinPhase += cachedOsc3Inc;
                    if (osc3BuiltinPhase >= 1.0) osc3BuiltinPhase -= 1.0;
                    s3L = s3R = s3;
                    lastOsc3Mono = s3;
                } else if (table3 != nullptr) {
                    osc3.processSample(*table3, s3L, s3R);
                    lastOsc3Mono = 0.5f * (s3L + s3R);
                } else {
                    lastOsc3Mono = 0.0f;
                }
            } else {
                lastOsc3Mono = 0.0f;
            }

            float noiseSample = 0.0f;
            float rawNoise = 0.0f;
            if (noiseLevel > 0.001f || (oscFmAmtVal > 0.001f && oscFmModeVal == 2)) {
                rawNoise = subNoiseRingMod.processNoise(noiseColorBipolar);
                noiseSample = rawNoise * noiseLevel * 0.45f;
            }

            float fmModSignal = 0.0f;
            if (oscFmAmtVal > 0.001f) {
                if (oscFmModeVal == 0)      fmModSignal = std::abs(lastOsc2Mono); // Pos-Tri
                else if (oscFmModeVal == 1) fmModSignal = lastOsc2Mono;           // Wave
                else if (oscFmModeVal == 2) fmModSignal = rawNoise;               // Noise
                else                        fmModSignal = lastOsc3Mono;           // In L/R / Osc3
            }

            const float osc3PitchTaper = xmod.osc3ToOsc1Pitch * xmod.osc3ToOsc1Pitch;
            const float env2PitchTaper = xmod.env2ToOsc1Pitch * std::abs(xmod.env2ToOsc1Pitch);
            const float fmAmtTaper     = oscFmAmtVal * oscFmAmtVal;
            const double xmodSemis = static_cast<double>(lastOsc3Mono * osc3PitchTaper * 24.0f)
                                   + static_cast<double>(e2 * env2PitchTaper * 24.0f)
                                   + static_cast<double>(fmModSignal * fmAmtTaper * 24.0f);
            const double osc1FreqMult = (std::abs(xmodSemis) > 1.0e-4) ? std::pow(2.0, xmodSemis / 12.0) : 1.0;
            const float  osc1MorphOff = lastOsc3Mono * xmod.osc3ToWavePos * 0.5f;

            float s1L = 0.0f, s1R = 0.0f;
            osc1.processSampleModulated(*table1, osc1FreqMult, osc1MorphOff, s1L, s1R);

            float s2L = 0.0f, s2R = 0.0f;
            if ((osc2Mix > 0.001f || ringModMixVal > 0.001f || (oscFmAmtVal > 0.001f && oscFmModeVal <= 1)) && table2 != nullptr) {
                osc2.processSample(*table2, s2L, s2R);
                lastOsc2Mono = 0.5f * (s2L + s2R);
            } else {
                lastOsc2Mono = 0.0f;
            }

            float subSample = 0.0f;
            if (subMix > 0.001f) {
                subSample = subNoiseRingMod.processSub(cachedFreq1Hz, 1, subWave) * subMix;
            }

            const float osc1L = s1L * osc1BalGain;
            const float osc1R = s1R * osc1BalGain;
            const float osc2L = (osc2Mix * osc2BalGain) * s2L;
            const float osc2R = (osc2Mix * osc2BalGain) * s2R;

            float busAL = (ringModMixVal > 0.001f)
                ? Redtails::Synth::SubNoiseRingMod::mixWithRingMod(osc1L, osc2L, ringModMixVal) + noiseSample
                : (osc1L + osc2L + noiseSample);
            float busAR = (ringModMixVal > 0.001f)
                ? Redtails::Synth::SubNoiseRingMod::mixWithRingMod(osc1R, osc2R, ringModMixVal) + noiseSample
                : (osc1R + osc2R + noiseSample);
            const float busBL = osc3Mix * s3L + subSample;
            const float busBR = osc3Mix * s3R + subSample;

            // Phase 4 Analog Cascade Overload (pre-filter warm saturation)
            if (fltCascadeDrive > 0.001f) {
                const float cDrive = 1.0f + fltCascadeDrive * 3.5f;
                busAL = Redtails::Synth::fastTanh(busAL * cDrive);
                busAR = Redtails::Synth::fastTanh(busAR * cDrive);
            }

            auto runFilter1 = [&](float inL, float inR, float& oL, float& oR) noexcept {
                Redtails::Synth::processFilter1ModelStereo(
                    filter1Model, inL, inR, semMorph, filter1Ladder, filter1SEM, oL, oR);
            };
            auto runFilter2 = [&](float inL, float inR, float& oL, float& oR) noexcept {
                Redtails::Synth::processFilter2ModeStereo(
                    f2Mode, inL, inR, semMorph, filter2Ladder, filter2SVF, oL, oR);
            };

            float filtL = 0.0f, filtR = 0.0f;
            if (filterRouting == Redtails::Synth::DualFilterRouting::Serial) {
                float midL = 0.0f, midR = 0.0f;
                runFilter1(busAL + busBL, busAR + busBR, midL, midR);
                runFilter2(midL, midR, filtL, filtR);
            } else if (filterRouting == Redtails::Synth::DualFilterRouting::Parallel) {
                float f1L = 0.0f, f1R = 0.0f, f2L = 0.0f, f2R = 0.0f;
                const float inL = busAL + busBL;
                const float inR = busAR + busBR;
                runFilter1(inL, inR, f1L, f1R);
                runFilter2(inL, inR, f2L, f2R);
                filtL = 0.65f * (f1L + f2L);
                filtR = 0.65f * (f1R + f2R);
            } else {
                float f1L = 0.0f, f1R = 0.0f, f2L = 0.0f, f2R = 0.0f;
                runFilter1(busAL, busAR, f1L, f1R);
                runFilter2(busBL, busBR, f2L, f2R);
                filtL = f1L + f2L;
                filtR = f1R + f2R;
            }

            // Phase 4 Analog Cascade extra 1..4-pole ladder warmth
            if (fltCascadePoles > 0) {
                const float g = cachedCascadeG;
                float cL = filtL;
                float cR = filtR;
                for (int p = 0; p < fltCascadePoles; ++p) {
                    const auto up = static_cast<size_t>(p);
                    cascadeStateL[up] += g * (cL - cascadeStateL[up]);
                    cascadeStateR[up] += g * (cR - cascadeStateR[up]);
                    cL = cascadeStateL[up];
                    cR = cascadeStateR[up];
                }
                filtL = cL;
                filtR = cR;
            }

            // Phase 4 Digital Lo-Fi Saturation (1=BitRed, 2=RateRed, 3=Rectifier, 4=WaveShaper, 5=LP Sat, 6=HP Sat)
            if (satLoFiModeVal > 0 && satLoFiAmtVal > 0.001f) {
                float wetL = filtL;
                float wetR = filtR;
                switch (satLoFiModeVal) {
                    case 1: { // Bit Reducer
                        wetL = std::round(wetL * lofiBitSteps) * lofiInvBitSteps;
                        wetR = std::round(wetR * lofiBitSteps) * lofiInvBitSteps;
                        break;
                    }
                    case 2: { // Rate Reducer
                        const int decimate = 1 + static_cast<int>(satLoFiAmtVal * 24.0f);
                        if (lofiRateCounter <= 0) {
                            lofiHoldL = wetL;
                            lofiHoldR = wetR;
                            lofiRateCounter = decimate;
                        }
                        --lofiRateCounter;
                        wetL = lofiHoldL;
                        wetR = lofiHoldR;
                        break;
                    }
                    case 3: { // Full-wave Rectifier (DC-blocked)
                        wetL = satDcL.process(std::abs(wetL) * 2.0f);
                        wetR = satDcR.process(std::abs(wetR) * 2.0f);
                        break;
                    }
                    case 4: { // WaveShaper
                        const float drv = 1.0f + satLoFiAmtVal * 6.0f;
                        wetL = std::sin(std::clamp(wetL * drv, -3.14159f, 3.14159f));
                        wetR = std::sin(std::clamp(wetR * drv, -3.14159f, 3.14159f));
                        break;
                    }
                    case 5: { // LP Saturation
                        const float a = std::clamp(0.35f - satLoFiAmtVal * 0.30f, 0.03f, 0.5f);
                        const float drv = 1.0f + satLoFiAmtVal * 3.0f;
                        lofiFilterL += a * (Redtails::Synth::fastTanh(wetL * drv) - lofiFilterL);
                        lofiFilterR += a * (Redtails::Synth::fastTanh(wetR * drv) - lofiFilterR);
                        wetL = lofiFilterL;
                        wetR = lofiFilterR;
                        break;
                    }
                    case 6: { // HP Saturation
                        const float a = std::clamp(0.05f + satLoFiAmtVal * 0.25f, 0.03f, 0.5f);
                        const float drv = 1.0f + satLoFiAmtVal * 3.5f;
                        lofiFilterL += a * (wetL - lofiFilterL);
                        lofiFilterR += a * (wetR - lofiFilterR);
                        wetL = Redtails::Synth::fastTanh((wetL - lofiFilterL) * drv);
                        wetR = Redtails::Synth::fastTanh((wetR - lofiFilterR) * drv);
                        break;
                    }
                    default: break;
                }
                filtL += (wetL - filtL) * satLoFiAmtVal;
                filtR += (wetR - filtR) * satLoFiAmtVal;
            }

            const float envGain = gainScale * e1;
            outL[startSample] += filtL * envGain * voiceGainL;
            if (outR != outL)
                outR[startSample] += filtR * envGain * voiceGainR;

            ++startSample;

            if (!env1Amp.isActive()) {
                clearCurrentNote();
                break;
            }
        }

        if (initialNumSamples > 0) {
            processor.publishVoiceModTelemetry(partIndex, lastE1, lastE2, lastE3, lastE4,
                                               lfo1Val, lfo2Val, lfo3Val);
        }
    }

private:
    void updateEnvelopeParameters() noexcept {
        env1Amp.setParameters(
            params.env1A.load(std::memory_order_relaxed),
            params.env1D.load(std::memory_order_relaxed),
            params.env1S.load(std::memory_order_relaxed),
            params.env1R.load(std::memory_order_relaxed),
            voiceEnvScale,
            params.ampSustainSlope.load(std::memory_order_relaxed));

        env2Filter.setParameters(
            params.env2A.load(std::memory_order_relaxed),
            params.env2D.load(std::memory_order_relaxed),
            params.env2S.load(std::memory_order_relaxed),
            params.env2R.load(std::memory_order_relaxed),
            voiceEnvScale,
            params.fltSustainSlope.load(std::memory_order_relaxed));

        env3Mod.setParameters(
            params.env3A.load(std::memory_order_relaxed),
            params.env3D.load(std::memory_order_relaxed),
            params.env3S.load(std::memory_order_relaxed),
            params.env3R.load(std::memory_order_relaxed),
            voiceEnvScale);

        env4Mod.setParameters(
            params.env4A.load(std::memory_order_relaxed),
            params.env4D.load(std::memory_order_relaxed),
            params.env4S.load(std::memory_order_relaxed),
            params.env4R.load(std::memory_order_relaxed),
            voiceEnvScale);
    }

    int partIndex = 0;
    int voiceIndex = 0;
    const HyperION16AudioProcessor& processor;
    const Redtails::Synth::WavetableBank& bank;
    Redtails::Synth::AnalogDriftEngine& driftEngine;
    const HyperION16AudioProcessor::PartParamValues& params;
    const Redtails::Synth::ArpeggiatorEngine& arpEngine;

    double preparedSampleRate = 0.0;

    Redtails::Synth::WavetableOscillator osc1;
    Redtails::Synth::WavetableOscillator osc2;
    Redtails::Synth::WavetableOscillator osc3;
    Redtails::Synth::SubNoiseRingMod subNoiseRingMod;
    float cachedFreq1Hz = 440.0f;
    double osc3BuiltinPhase = 0.0;
    double cachedOsc3Inc = 0.0;
    float lastOsc3Mono = 0.0f;
    float lastOsc2Mono = 0.0f;
    float lofiHoldL = 0.0f, lofiHoldR = 0.0f;
    int lofiRateCounter = 0;
    float lofiFilterL = 0.0f, lofiFilterR = 0.0f;
    HyperION16AudioProcessor::DCBlocker satDcL, satDcR;
    std::array<float, 4> cascadeStateL { 0.0f, 0.0f, 0.0f, 0.0f };
    std::array<float, 4> cascadeStateR { 0.0f, 0.0f, 0.0f, 0.0f };


    Redtails::Synth::ZDFCascadeLadderFilter filter1Ladder;
    Redtails::Synth::ZDFStateVariableFilter filter1SEM;
    Redtails::Synth::ZDFCascadeLadderFilter filter2Ladder;
    Redtails::Synth::ZDFStateVariableFilter filter2SVF;

    Redtails::Synth::AnalogEnvelope env1Amp;
    Redtails::Synth::AnalogEnvelope env2Filter;
    Redtails::Synth::AnalogEnvelope env3Mod;
    Redtails::Synth::AnalogEnvelope env4Mod;
    double currentGlideNote = 60.0;
    bool   hasPlayedNote    = false;
    double oscSyncPhase     = 0.0;

    Redtails::Synth::TempoSyncLFO lfo1;
    Redtails::Synth::TempoSyncLFO lfo2;
    Redtails::Synth::TempoSyncLFO lfo3;
    float cachedLfo1RateMod = 0.0f;
    float cachedLfo2RateMod = 0.0f;

    int baseMidiNote = 60;
    float noteVelocity = 0.8f;
    double pitchWheelSemis = 0.0;
    float voiceEnvScale = 1.0f;
};
} // namespace

HyperION16AudioProcessor::HyperION16AudioProcessor()
    : AudioProcessor(Redtails::Synth::MultiTimbralEngine::populateMultiOutBuses(BusesProperties())),
      apvts(*this, nullptr, "PARAMETERS", createParameterLayout())
{
    cacheParameterPointers();
    apvts.state.setProperty("stateFormatVersion", 3, nullptr);

    // Seed all 16 parts with the initial APVTS state, patch metadata & lock-free voice params
    const auto initialTree = apvts.copyState();
    constexpr int voicesPerPart = 8; // 16 parts x 8 voices = 128 total voices
    for (int i = 0; i < Redtails::Synth::MultiTimbralEngine::kNumParts; ++i) {
        auto& part = multiEngine.getPart(i);
        part.patchState = initialTree.createCopy();
        part.patchId    = activePresetId;
        part.patchName  = activePresetName;
        part.patchBank  = activeBankName;
        part.patchState.setProperty("partPatchId",   part.patchId,   nullptr);
        part.patchState.setProperty("partPatchName", part.patchName, nullptr);
        part.patchState.setProperty("partPatchBank", part.patchBank, nullptr);

        syncPartParamValuesFromTree(i, part.patchState);

        auto& ps = partSynths[static_cast<size_t>(i)];
        for (int v = 0; v < voicesPerPart; ++v)
            ps.addVoice(new HyperION16Voice(i, v, *this, wavetableBank, driftEngines[static_cast<size_t>(i)], partParamValues[static_cast<size_t>(i)], part.getArpeggiatorEngine()));
        ps.addSound(new HyperION16Sound());
    }
    multiEngine.getPart(0).routing.midiChannel = 0; // Omni by default for Part 1
    multiEngine.getPart(0).syncRoutingToAudio();
    loadFactoryPreset(0);
}

void HyperION16AudioProcessor::syncPartParamValuesFromTree(int partIndex, const juce::ValueTree& stateTree) {
    const int clamped = std::clamp(partIndex, 0, Redtails::Synth::MultiTimbralEngine::kNumParts - 1);
    auto& dst = partParamValues[static_cast<size_t>(clamped)];
    if (!stateTree.isValid())
        return;

    std::unordered_map<std::string, float> values;
    values.reserve(static_cast<size_t>(stateTree.getNumChildren()));
    static constexpr std::array<std::pair<const char*, const char*>, 6> aliases {{
        { "osc3Mode", "osc3_mode" },
        { "oscFmMode", "osc_fm_mode" },
        { "oscFmAmount", "osc_fm_amount" },
        { "oscPunch", "osc_punch" },
        { "oscPhaseInit", "osc_phase_init" },
        { "wtFormantShift", "wt_formant_shift" }
    }};
    for (int i = 0; i < stateTree.getNumChildren(); ++i) {
        const auto child = stateTree.getChild(i);
        if (!child.hasType("PARAM"))
            continue;

        auto id = child.getProperty("id").toString();
        bool isLegacyAlias = false;
        for (const auto& alias : aliases) {
            if (id == alias.first) {
                id = alias.second;
                isLegacyAlias = true;
                break;
            }
        }
        const auto key = id.toStdString();
        if (isLegacyAlias && values.find(key) != values.end())
            continue;
        values[key] = static_cast<float>(child.getProperty("value", 0.0f));
    }

    auto readParam = [&](const std::string& id, float fallback) -> float {
        const auto it = values.find(id);
        if (it != values.end())
            return it->second;
        return fallback;
    };

    auto store = [&](std::atomic<float>& target, const char* id, float fallback) {
        target.store(readParam(id, fallback), std::memory_order_relaxed);
    };

    store(dst.osc1Bank,      "osc1Bank",      0.0f);
    store(dst.osc1Wave,      "osc1Wave",      0.0f);
    store(dst.wavePos,       "wavePos",       0.25f);
    store(dst.unisonVoices,  "unisonVoices",  3.0f);
    store(dst.unisonDetune,  "unisonDetune",  0.26f);
    store(dst.unisonSpread,  "unisonSpread",  0.85f);
    store(dst.unisonMix,     "unisonMix",     0.75f);

    store(dst.osc2Wave,      "osc2Wave",      0.0f);
    store(dst.osc2Mix,       "osc2Mix",       0.35f);
    store(dst.osc2Semi,      "osc2Semi",      -12.0f);
    store(dst.osc2Fine,      "osc2Fine",      14.0f);
    store(dst.osc3Wave,      "osc3Wave",      2.0f);
    store(dst.osc3Mix,       "osc3Mix",       0.20f);
    store(dst.osc3Semi,      "osc3Semi",      7.0f);
    store(dst.osc3Fine,      "osc3Fine",      -8.0f);

    store(dst.subMix,        "subMix",        0.25f);
    store(dst.subShape,      "subShape",      0.0f);
    store(dst.noiseLevel,    "noiseLevel",    0.05f);
    store(dst.noiseColor,    "noiseColor",    0.55f);
    store(dst.ringModMix,    "ringModMix",    0.0f);

    store(dst.filter1Model,  "filter1Model",  0.0f);
    store(dst.filterRouting, "filterRouting", 0.0f);
    store(dst.filter1Cutoff, "filter1Cutoff", 3200.0f);
    store(dst.filter1Res,    "filter1Res",    0.22f);
    store(dst.filter1EnvAmt, "filter1EnvAmt", 0.35f);
    store(dst.filter1Drive,  "filter1Drive",  0.20f);
    store(dst.semMorph,      "semMorph",      0.0f);
    store(dst.keyTrack,      "keyTrack",      0.50f);

    store(dst.filter2Mode,   "filter2Mode",   0.0f);
    store(dst.filter2Cutoff, "filter2Cutoff", 14000.0f);
    store(dst.filter2Res,    "filter2Res",    0.12f);
    store(dst.f2EnvAmt,      "f2EnvAmt",      0.15f);
    store(dst.f2Spread,      "f2Spread",      0.30f);

    store(dst.vintageDrift,  "vintageDrift",  0.30f);
    store(dst.voiceSpread,   "voiceSpread",   0.45f);

    store(dst.env1A, "env1A", 0.008f); store(dst.env1D, "env1D", 0.320f);
    store(dst.env1S, "env1S", 0.78f);  store(dst.env1R, "env1R", 0.400f);
    store(dst.env2A, "env2A", 0.012f); store(dst.env2D, "env2D", 0.450f);
    store(dst.env2S, "env2S", 0.35f);  store(dst.env2R, "env2R", 0.420f);
    store(dst.env3A, "env3A", 0.160f); store(dst.env3D, "env3D", 0.600f);
    store(dst.env3S, "env3S", 0.50f);  store(dst.env3R, "env3R", 0.500f);

    store(dst.lfo1Wave, "lfo1Wave", 1.0f); store(dst.lfo1Sync, "lfo1Sync", 0.0f);
    store(dst.lfo1Rate, "lfo1Rate", 1.80f); store(dst.lfo1Div, "lfo1Div", 7.0f);
    store(dst.lfo1Retrig, "lfo1Retrig", 1.0f);

    store(dst.lfo2Wave, "lfo2Wave", 0.0f); store(dst.lfo2Sync, "lfo2Sync", 1.0f);
    store(dst.lfo2Rate, "lfo2Rate", 0.50f); store(dst.lfo2Div, "lfo2Div", 4.0f);
    store(dst.lfo2Retrig, "lfo2Retrig", 0.0f);

    store(dst.lfo3Wave, "lfo3Wave", 6.0f); store(dst.lfo3Sync, "lfo3Sync", 0.0f);
    store(dst.lfo3Rate, "lfo3Rate", 0.35f); store(dst.lfo3Div, "lfo3Div", 2.0f);
    store(dst.lfo3Retrig, "lfo3Retrig", 0.0f);

    store(dst.xmodOsc3Pitch, "xmodOsc3Pitch", 0.0f);
    store(dst.xmodOsc3Wave,  "xmodOsc3Wave",  0.0f);
    store(dst.xmodOsc3Filt,  "xmodOsc3Filt",  0.0f);
    store(dst.xmodEnv2Pitch, "xmodEnv2Pitch", 0.0f);

    store(dst.animate1, "animate1", 0.0f);
    store(dst.animate2, "animate2", 0.0f);

    for (int s = 0; s < Redtails::Synth::ModMatrixEngine::kNumSlots; ++s) {
        const auto us = static_cast<size_t>(s);
        const std::string prefix = "mod" + std::to_string(s + 1);
        dst.modSlots[us].src.store(readParam(prefix + "Src", 0.0f), std::memory_order_relaxed);
        dst.modSlots[us].dst.store(readParam(prefix + "Dst", 0.0f), std::memory_order_relaxed);
        dst.modSlots[us].amt.store(readParam(prefix + "Amt", 0.0f), std::memory_order_relaxed);
    }

    store(dst.osc3Mode,           Redtails::Synth::ParamIDs::osc3Mode,           0.0f);
    store(dst.oscBalance,         Redtails::Synth::ParamIDs::oscBalance,         0.0f);
    store(dst.oscFmMode,          Redtails::Synth::ParamIDs::oscFmMode,          0.0f);
    store(dst.oscFmAmount,        Redtails::Synth::ParamIDs::oscFmAmount,        0.0f);
    store(dst.oscPhaseInit,       Redtails::Synth::ParamIDs::oscPhaseInit,       0.0f);
    store(dst.oscPunch,           Redtails::Synth::ParamIDs::oscPunch,           0.0f);
    store(dst.wtInterpolation,    Redtails::Synth::ParamIDs::wtInterpolation,    1.0f);
    store(dst.wtFormantShift,     Redtails::Synth::ParamIDs::wtFormantShift,     0.0f);
    store(dst.hypersawEnable,     Redtails::Synth::ParamIDs::hypersawEnable,     0.0f);
    store(dst.hypersawDensity,    Redtails::Synth::ParamIDs::hypersawDensity,    5.0f);
    store(dst.hypersawDetune,     Redtails::Synth::ParamIDs::hypersawDetune,     0.35f);
    store(dst.hypersawSubMix,     Redtails::Synth::ParamIDs::hypersawSubMix,     0.0f);
    store(dst.hypersawSync,       Redtails::Synth::ParamIDs::hypersawSync,       0.0f);
    store(dst.ampSustainSlope,    Redtails::Synth::ParamIDs::ampSustainSlope,    0.0f);
    store(dst.fltSustainSlope,    Redtails::Synth::ParamIDs::fltSustainSlope,    0.0f);
    store(dst.lfo1Mode,           Redtails::Synth::ParamIDs::lfo1Mode,           0.0f);
    store(dst.lfo1Contour,        Redtails::Synth::ParamIDs::lfo1Contour,        0.0f);
    store(dst.lfo1Keyfollow,      Redtails::Synth::ParamIDs::lfo1Keyfollow,      0.0f);
    store(dst.lfo2Mode,           Redtails::Synth::ParamIDs::lfo2Mode,           0.0f);
    store(dst.lfo2Contour,        Redtails::Synth::ParamIDs::lfo2Contour,        0.0f);
    store(dst.lfo2Keyfollow,      Redtails::Synth::ParamIDs::lfo2Keyfollow,      0.0f);
    store(dst.fltKeyBaseNote,     Redtails::Synth::ParamIDs::fltKeyBaseNote,     60.0f);
    store(dst.fltCascadeMode,     Redtails::Synth::ParamIDs::fltCascadeMode,     0.0f);
    store(dst.fltCascadeOverload, Redtails::Synth::ParamIDs::fltCascadeOverload, 0.0f);
    store(dst.satLoFiMode,        Redtails::Synth::ParamIDs::satLoFiMode,        0.0f);
    store(dst.satLoFiAmount,      Redtails::Synth::ParamIDs::satLoFiAmount,      0.0f);
    dst.portamentoTime.store(readParam(Redtails::Synth::ParamIDs::portamentoTime, 0.0f), std::memory_order_relaxed);
    dst.monoMode.store(readParam(Redtails::Synth::ParamIDs::monoMode, 0.0f), std::memory_order_relaxed);
    dst.oscSync.store(readParam(Redtails::Synth::ParamIDs::oscSync, 0.0f), std::memory_order_relaxed);
    dst.osc1Semi.store(readParam(Redtails::Synth::ParamIDs::osc1Semi, 0.0f), std::memory_order_relaxed);
    dst.osc1Fine.store(readParam(Redtails::Synth::ParamIDs::osc1Fine, 0.0f), std::memory_order_relaxed);
    dst.pitchBendUp.store(readParam(Redtails::Synth::ParamIDs::pitchBendUp, 2.0f), std::memory_order_relaxed);
    dst.pitchBendDown.store(readParam(Redtails::Synth::ParamIDs::pitchBendDown, 2.0f), std::memory_order_relaxed);
    dst.env4A.store(readParam(Redtails::Synth::ParamIDs::env4A, 0.010f), std::memory_order_relaxed);
    dst.env4D.store(readParam(Redtails::Synth::ParamIDs::env4D, 0.400f), std::memory_order_relaxed);
    dst.env4S.store(readParam(Redtails::Synth::ParamIDs::env4S, 0.50f), std::memory_order_relaxed);
    dst.env4R.store(readParam(Redtails::Synth::ParamIDs::env4R, 0.400f), std::memory_order_relaxed);

    const int pArpMode = static_cast<int>(readParam(Redtails::Synth::ParamIDs::arpMode, 0.0f));
    const int pArpModeExtended = static_cast<int>(
        readParam(Redtails::Synth::ParamIDs::arpModeExtended, 0.0f));
    const int pEngineArpMode = static_cast<int>(
        Redtails::Synth::arpModeFromParameters(pArpMode, pArpModeExtended));
    const int pArpRate = static_cast<int>(readParam(Redtails::Synth::ParamIDs::arpRate, 4.0f));
    const int pArpOct  = static_cast<int>(readParam(Redtails::Synth::ParamIDs::arpOctaves, 1.0f));
    const float pArpSw = readParam(Redtails::Synth::ParamIDs::arpSwing, 0.0f);
    const float pArpGt = readParam(Redtails::Synth::ParamIDs::arpNoteLength, 0.50f);
    const bool pArpHld = readParam(Redtails::Synth::ParamIDs::arpHold, 0.0f) > 0.5f;
    dst.arpMode.store(static_cast<float>(pArpMode), std::memory_order_relaxed);
    dst.arpModeExtended.store(static_cast<float>(pArpModeExtended), std::memory_order_relaxed);
    dst.arpRate.store(static_cast<float>(pArpRate), std::memory_order_relaxed);
    dst.arpOctaves.store(static_cast<float>(pArpOct), std::memory_order_relaxed);
    dst.arpSwing.store(pArpSw, std::memory_order_relaxed);
    dst.arpNoteLength.store(pArpGt, std::memory_order_relaxed);
    dst.arpHold.store(pArpHld ? 1.0f : 0.0f, std::memory_order_relaxed);

    {
        auto& part = multiEngine.getPart(clamped);
        part.updateArpeggiatorState([&](auto& ac, auto&) {
        ac.mode         = static_cast<Redtails::Synth::ArpMode>(pEngineArpMode);
        ac.rate         = static_cast<Redtails::Synth::ArpRateDivision>(std::clamp(pArpRate, 0, 7));
        ac.octaveRange  = std::clamp(pArpOct, 1, 4);
        ac.swing01      = std::clamp(pArpSw, 0.0f, 1.0f);
        ac.globalGate01 = std::clamp(pArpGt, 0.05f, 1.0f);
        ac.holdLatch    = pArpHld;
        });
        auto& applied = lastAppliedArpParameters[static_cast<size_t>(clamped)];
        applied.mode.store(pEngineArpMode, std::memory_order_relaxed);
        applied.rate.store(pArpRate, std::memory_order_relaxed);
        applied.octaveRange.store(pArpOct, std::memory_order_relaxed);
        applied.swing.store(pArpSw, std::memory_order_relaxed);
        applied.gate.store(pArpGt, std::memory_order_relaxed);
        applied.hold.store(pArpHld ? 1.0f : 0.0f, std::memory_order_relaxed);
    }
}

void HyperION16AudioProcessor::syncActivePartParamValuesFromLiveAPVTS(int activePartIdx,
                                                                      bool forceArp) noexcept {
    auto& dst = partParamValues[static_cast<size_t>(std::clamp(activePartIdx, 0, Redtails::Synth::MultiTimbralEngine::kNumParts - 1))];
    auto copy = [](std::atomic<float>& target, const std::atomic<float>* src) noexcept {
        if (src != nullptr)
            target.store(src->load(std::memory_order_relaxed), std::memory_order_relaxed);
    };

    copy(dst.osc1Bank,      cachedParams.osc1Bank);
    copy(dst.osc1Wave,      cachedParams.osc1Wave);
    copy(dst.wavePos,       cachedParams.wavePos);
    copy(dst.unisonVoices,  cachedParams.unisonVoices);
    copy(dst.unisonDetune,  cachedParams.unisonDetune);
    copy(dst.unisonSpread,  cachedParams.unisonSpread);
    copy(dst.unisonMix,     cachedParams.unisonMix);

    copy(dst.osc2Wave,      cachedParams.osc2Wave);
    copy(dst.osc2Mix,       cachedParams.osc2Mix);
    copy(dst.osc2Semi,      cachedParams.osc2Semi);
    copy(dst.osc2Fine,      cachedParams.osc2Fine);
    copy(dst.osc3Wave,      cachedParams.osc3Wave);
    copy(dst.osc3Mix,       cachedParams.osc3Mix);
    copy(dst.osc3Semi,      cachedParams.osc3Semi);
    copy(dst.osc3Fine,      cachedParams.osc3Fine);

    copy(dst.subMix,        cachedParams.subMix);
    copy(dst.subShape,      cachedParams.subShape);
    copy(dst.noiseLevel,    cachedParams.noiseLevel);
    copy(dst.noiseColor,    cachedParams.noiseColor);
    copy(dst.ringModMix,    cachedParams.ringModMix);

    copy(dst.filter1Model,  cachedParams.filter1Model);
    copy(dst.filterRouting, cachedParams.filterRouting);
    copy(dst.filter1Cutoff, cachedParams.filter1Cutoff);
    copy(dst.filter1Res,    cachedParams.filter1Res);
    copy(dst.filter1EnvAmt, cachedParams.filter1EnvAmt);
    copy(dst.filter1Drive,  cachedParams.filter1Drive);
    copy(dst.semMorph,      cachedParams.semMorph);
    copy(dst.keyTrack,      cachedParams.keyTrack);

    copy(dst.filter2Mode,   cachedParams.filter2Mode);
    copy(dst.filter2Cutoff, cachedParams.filter2Cutoff);
    copy(dst.filter2Res,    cachedParams.filter2Res);
    copy(dst.f2EnvAmt,      cachedParams.f2EnvAmt);
    copy(dst.f2Spread,      cachedParams.f2Spread);

    copy(dst.vintageDrift,  cachedParams.vintageDrift);
    copy(dst.voiceSpread,   cachedParams.voiceSpread);

    copy(dst.env1A, cachedParams.env1A); copy(dst.env1D, cachedParams.env1D);
    copy(dst.env1S, cachedParams.env1S); copy(dst.env1R, cachedParams.env1R);
    copy(dst.env2A, cachedParams.env2A); copy(dst.env2D, cachedParams.env2D);
    copy(dst.env2S, cachedParams.env2S); copy(dst.env2R, cachedParams.env2R);
    copy(dst.env3A, cachedParams.env3A); copy(dst.env3D, cachedParams.env3D);
    copy(dst.env3S, cachedParams.env3S); copy(dst.env3R, cachedParams.env3R);

    copy(dst.lfo1Wave, cachedParams.lfo1Wave); copy(dst.lfo1Sync, cachedParams.lfo1Sync);
    copy(dst.lfo1Rate, cachedParams.lfo1Rate); copy(dst.lfo1Div,  cachedParams.lfo1Div);
    copy(dst.lfo1Retrig, cachedParams.lfo1Retrig);

    copy(dst.lfo2Wave, cachedParams.lfo2Wave); copy(dst.lfo2Sync, cachedParams.lfo2Sync);
    copy(dst.lfo2Rate, cachedParams.lfo2Rate); copy(dst.lfo2Div,  cachedParams.lfo2Div);
    copy(dst.lfo2Retrig, cachedParams.lfo2Retrig);

    copy(dst.lfo3Wave, cachedParams.lfo3Wave); copy(dst.lfo3Sync, cachedParams.lfo3Sync);
    copy(dst.lfo3Rate, cachedParams.lfo3Rate); copy(dst.lfo3Div,  cachedParams.lfo3Div);
    copy(dst.lfo3Retrig, cachedParams.lfo3Retrig);

    copy(dst.xmodOsc3Pitch, cachedParams.xmodOsc3Pitch);
    copy(dst.xmodOsc3Wave,  cachedParams.xmodOsc3Wave);
    copy(dst.xmodOsc3Filt,  cachedParams.xmodOsc3Filt);
    copy(dst.xmodEnv2Pitch, cachedParams.xmodEnv2Pitch);

    copy(dst.animate1, cachedParams.animate1);
    copy(dst.animate2, cachedParams.animate2);

    for (int s = 0; s < Redtails::Synth::ModMatrixEngine::kNumSlots; ++s) {
        const auto us = static_cast<size_t>(s);
        copy(dst.modSlots[us].src, cachedParams.modSlots[us].src);
        copy(dst.modSlots[us].dst, cachedParams.modSlots[us].dst);
        copy(dst.modSlots[us].amt, cachedParams.modSlots[us].amt);
    }

    copy(dst.osc3Mode,           cachedParams.osc3Mode);
    copy(dst.oscBalance,         cachedParams.oscBalance);
    copy(dst.oscFmMode,          cachedParams.oscFmMode);
    copy(dst.oscFmAmount,        cachedParams.oscFmAmount);
    copy(dst.oscPhaseInit,       cachedParams.oscPhaseInit);
    copy(dst.oscPunch,           cachedParams.oscPunch);
    copy(dst.wtInterpolation,    cachedParams.wtInterpolation);
    copy(dst.wtFormantShift,     cachedParams.wtFormantShift);
    copy(dst.hypersawEnable,     cachedParams.hypersawEnable);
    copy(dst.hypersawDensity,    cachedParams.hypersawDensity);
    copy(dst.hypersawDetune,     cachedParams.hypersawDetune);
    copy(dst.hypersawSubMix,     cachedParams.hypersawSubMix);
    copy(dst.hypersawSync,       cachedParams.hypersawSync);
    copy(dst.ampSustainSlope,    cachedParams.ampSustainSlope);
    copy(dst.fltSustainSlope,    cachedParams.fltSustainSlope);
    copy(dst.lfo1Mode,           cachedParams.lfo1Mode);
    copy(dst.lfo1Contour,        cachedParams.lfo1Contour);
    copy(dst.lfo1Keyfollow,      cachedParams.lfo1Keyfollow);
    copy(dst.lfo2Mode,           cachedParams.lfo2Mode);
    copy(dst.lfo2Contour,        cachedParams.lfo2Contour);
    copy(dst.lfo2Keyfollow,      cachedParams.lfo2Keyfollow);
    copy(dst.fltKeyBaseNote,     cachedParams.fltKeyBaseNote);
    copy(dst.fltCascadeMode,     cachedParams.fltCascadeMode);
    copy(dst.fltCascadeOverload, cachedParams.fltCascadeOverload);
    copy(dst.satLoFiMode,        cachedParams.satLoFiMode);
    copy(dst.satLoFiAmount,      cachedParams.satLoFiAmount);
    if (cachedParams.portamentoTime) dst.portamentoTime.store(cachedParams.portamentoTime->load(std::memory_order_relaxed), std::memory_order_relaxed);
    if (cachedParams.monoMode)       dst.monoMode.store(cachedParams.monoMode->load(std::memory_order_relaxed), std::memory_order_relaxed);
    if (cachedParams.oscSync)        dst.oscSync.store(cachedParams.oscSync->load(std::memory_order_relaxed), std::memory_order_relaxed);
    if (cachedParams.osc1Semi)       dst.osc1Semi.store(cachedParams.osc1Semi->load(std::memory_order_relaxed), std::memory_order_relaxed);
    if (cachedParams.osc1Fine)       dst.osc1Fine.store(cachedParams.osc1Fine->load(std::memory_order_relaxed), std::memory_order_relaxed);
    if (cachedParams.pitchBendUp)    dst.pitchBendUp.store(cachedParams.pitchBendUp->load(std::memory_order_relaxed), std::memory_order_relaxed);
    if (cachedParams.pitchBendDown)  dst.pitchBendDown.store(cachedParams.pitchBendDown->load(std::memory_order_relaxed), std::memory_order_relaxed);
    if (cachedParams.env4A)          dst.env4A.store(cachedParams.env4A->load(std::memory_order_relaxed), std::memory_order_relaxed);
    if (cachedParams.env4D)          dst.env4D.store(cachedParams.env4D->load(std::memory_order_relaxed), std::memory_order_relaxed);
    if (cachedParams.env4S)          dst.env4S.store(cachedParams.env4S->load(std::memory_order_relaxed), std::memory_order_relaxed);
    if (cachedParams.env4R)          dst.env4R.store(cachedParams.env4R->load(std::memory_order_relaxed), std::memory_order_relaxed);

    if (cachedParams.arpMode) {
        const int clampedPart = std::clamp(activePartIdx, 0, Redtails::Synth::MultiTimbralEngine::kNumParts - 1);
        const int arpModeParameter = static_cast<int>(cachedParams.arpMode->load(std::memory_order_relaxed));
        const int arpModeExtension = cachedParams.arpModeExtended
            ? static_cast<int>(cachedParams.arpModeExtended->load(std::memory_order_relaxed)) : 0;
        const int aMode = static_cast<int>(
            Redtails::Synth::arpModeFromParameters(arpModeParameter, arpModeExtension));
        const int aRate = cachedParams.arpRate
            ? static_cast<int>(cachedParams.arpRate->load(std::memory_order_relaxed)) : 4;
        const int aOctaves = cachedParams.arpOctaves
            ? static_cast<int>(cachedParams.arpOctaves->load(std::memory_order_relaxed)) : 1;
        const float aSwing = cachedParams.arpSwing
            ? cachedParams.arpSwing->load(std::memory_order_relaxed) : 0.0f;
        const float aGate = cachedParams.arpNoteLength
            ? cachedParams.arpNoteLength->load(std::memory_order_relaxed) : 0.50f;
        const float aHold = cachedParams.arpHold
            ? cachedParams.arpHold->load(std::memory_order_relaxed) : 0.0f;
        dst.arpMode.store(static_cast<float>(arpModeParameter), std::memory_order_relaxed);
        dst.arpModeExtended.store(static_cast<float>(arpModeExtension), std::memory_order_relaxed);
        auto& applied = lastAppliedArpParameters[static_cast<size_t>(clampedPart)];
        if (forceArp) {
            applied.mode.store(-1, std::memory_order_relaxed);
            applied.rate.store(-1, std::memory_order_relaxed);
            applied.octaveRange.store(-1, std::memory_order_relaxed);
            applied.swing.store(-1.0f, std::memory_order_relaxed);
            applied.gate.store(-1.0f, std::memory_order_relaxed);
            applied.hold.store(-1.0f, std::memory_order_relaxed);
        }
        const bool changed =
            forceArp
            || aMode != applied.mode.load(std::memory_order_relaxed)
            || aRate != applied.rate.load(std::memory_order_relaxed)
            || aOctaves != applied.octaveRange.load(std::memory_order_relaxed)
            || std::abs(aSwing - applied.swing.load(std::memory_order_relaxed)) > 1.0e-6f
            || std::abs(aGate - applied.gate.load(std::memory_order_relaxed)) > 1.0e-6f
            || std::abs(aHold - applied.hold.load(std::memory_order_relaxed)) > 1.0e-6f;
        if (changed) {
            auto& part = multiEngine.getPart(clampedPart);
            if (part.tryUpdateArpeggiatorConfig([&](auto& ac) {
                    if (forceArp || aMode != applied.mode.load(std::memory_order_relaxed))
                        ac.mode = static_cast<Redtails::Synth::ArpMode>(std::clamp(aMode, 0, 9));
                    if (forceArp || aRate != applied.rate.load(std::memory_order_relaxed))
                        ac.rate = static_cast<Redtails::Synth::ArpRateDivision>(std::clamp(aRate, 0, 7));
                    if (forceArp || aOctaves != applied.octaveRange.load(std::memory_order_relaxed))
                        ac.octaveRange = std::clamp(aOctaves, 1, 4);
                    if (forceArp || std::abs(aSwing - applied.swing.load(std::memory_order_relaxed)) > 1.0e-6f)
                        ac.swing01 = std::clamp(aSwing, 0.0f, 1.0f);
                    if (forceArp || std::abs(aGate - applied.gate.load(std::memory_order_relaxed)) > 1.0e-6f)
                        ac.globalGate01 = std::clamp(aGate, 0.05f, 1.0f);
                    if (forceArp || std::abs(aHold - applied.hold.load(std::memory_order_relaxed)) > 1.0e-6f)
                        ac.holdLatch = aHold > 0.5f;
                })) {
                applied.mode.store(aMode, std::memory_order_relaxed);
                applied.rate.store(aRate, std::memory_order_relaxed);
                applied.octaveRange.store(aOctaves, std::memory_order_relaxed);
                applied.swing.store(aSwing, std::memory_order_relaxed);
                applied.gate.store(aGate, std::memory_order_relaxed);
                applied.hold.store(aHold, std::memory_order_relaxed);
            }
        }
    }
}

void HyperION16AudioProcessor::syncActivePartFromProcessorState(bool forceArp) {
    auto& activePart = multiEngine.getPart(multiEngine.getActiveEditPart());
    activePart.patchState = apvts.copyState();
    {
        const juce::SpinLock::ScopedLockType lock(stateStringLock);
        activePart.patchId   = activePresetId;
        activePart.patchName = activePresetName;
        activePart.patchBank = activeBankName;
    }
    activePart.patchState.setProperty("partPatchId",   activePart.patchId,   nullptr);
    activePart.patchState.setProperty("partPatchName", activePart.patchName, nullptr);
    activePart.patchState.setProperty("partPatchBank", activePart.patchBank, nullptr);
    syncActivePartParamValuesFromLiveAPVTS(multiEngine.getActiveEditPart(), forceArp);
}

void HyperION16AudioProcessor::selectActiveEditPart(int newPartIndex) {
    const int clamped = std::clamp(newPartIndex, 0, Redtails::Synth::MultiTimbralEngine::kNumParts - 1);
    const int oldPart = multiEngine.getActiveEditPart();
    if (clamped == oldPart)
        return;

    syncActivePartFromProcessorState();
    multiEngine.setActiveEditPart(clamped);

    auto& incoming = multiEngine.getPart(clamped);
    if (incoming.patchState.isValid() && incoming.patchState.getNumChildren() > 0) {
        auto incomingState = incoming.patchState.createCopy();
        const auto currentState = apvts.copyState();
        static constexpr std::array<const char*, 23> globalParameterIds {
            "phaserMix", "phaserRate", "phaserDepth", "phaserFeedback",
            "chorusMix", "chorusRate", "chorusDepth",
            "delayMix", "delayTime", "delayFeedback",
            Redtails::Synth::ParamIDs::delayTapeMode,
            Redtails::Synth::ParamIDs::delayFeedback200,
            "reverbMix", "reverbDecay", "reverbSize", "reverbDamp",
            "masterGain", "glueThresh", "glueRatio", "glueMakeup", "limiterCeiling",
            Redtails::Synth::ParamIDs::knobQuantizeMode,
            Redtails::Synth::ParamIDs::delayClockDiv
        };
        for (int i = 0; i < currentState.getNumChildren(); ++i) {
            const auto source = currentState.getChild(i);
            const auto id = source.getProperty("id").toString();
            const bool isGlobal = std::any_of(globalParameterIds.begin(), globalParameterIds.end(),
                [&id](const char* globalId) { return id == globalId; });
            if (!isGlobal)
                continue;

            bool replaced = false;
            for (int j = 0; j < incomingState.getNumChildren(); ++j) {
                auto target = incomingState.getChild(j);
                if (target.getProperty("id").toString() == id) {
                    target.setProperty("value", source.getProperty("value"), nullptr);
                    replaced = true;
                    break;
                }
            }
            if (!replaced)
                incomingState.appendChild(source.createCopy(), nullptr);
        }

        apvts.replaceState(incomingState);
        syncActivePartParamValuesFromLiveAPVTS(clamped, true);
    }

    {
        const juce::SpinLock::ScopedLockType lock(stateStringLock);
        activePresetId   = incoming.patchId;
        activePresetName = incoming.patchName;
        activeBankName   = incoming.patchBank;
    }
}

bool HyperION16AudioProcessor::loadPresetForPart(int partIndex, const juce::String& presetId) {
    const int clamped = std::clamp(partIndex, 0, Redtails::Synth::MultiTimbralEngine::kNumParts - 1);
    const int activeIdx = multiEngine.getActiveEditPart();

    if (clamped == activeIdx)
        return loadPresetById(presetId);

    auto& targetPart = multiEngine.getPart(clamped);

    if constexpr (HasLoadPresetByIdToTree<Redtails::Synth::PresetManager>::value) {
        juce::ValueTree stagedTree = targetPart.patchState.isValid()
            ? targetPart.patchState.createCopy()
            : apvts.copyState();
        const bool loaded = presetManager.loadPresetByIdToTree(presetId, stagedTree);
        if (loaded) {
            Redtails::Synth::PatchTranslator::migrateStateTree(stagedTree);
            sanitizePatchTree(stagedTree);
            targetPart.patchState = stagedTree;
            targetPart.patchId    = presetManager.getCurrentPresetId();
            targetPart.patchName  = presetManager.getCurrentPresetName();
            targetPart.patchBank  = presetManager.getCurrentBankName();
            targetPart.patchState.setProperty("partPatchId",   targetPart.patchId,   nullptr);
            targetPart.patchState.setProperty("partPatchName", targetPart.patchName, nullptr);
            targetPart.patchState.setProperty("partPatchBank", targetPart.patchBank, nullptr);
            syncPartParamValuesFromTree(clamped, targetPart.patchState);
        }
        return loaded;
    } else {
        // Fallback when PresetManager does not expose loadPresetByIdToTree:
        // snapshot current active part and suppress live audio-thread APVTS sync
        // so loading an inactive part never glitches active audio playback.
        syncActivePartFromProcessorState();
        struct ScopedSyncSuppress {
            std::atomic<bool>& flag;
            explicit ScopedSyncSuppress(std::atomic<bool>& f) noexcept : flag(f) {
                flag.store(true, std::memory_order_release);
            }
            ~ScopedSyncSuppress() noexcept {
                flag.store(false, std::memory_order_release);
            }
        } syncGuard(suppressLiveApvtsSync);

        auto& activePart = multiEngine.getPart(activeIdx);
        const bool loaded = presetManager.loadPresetById(presetId, apvts);
        if (loaded) {
            sanitizeLoadedPresetState();
            targetPart.patchState = apvts.copyState();
            targetPart.patchId    = presetManager.getCurrentPresetId();
            targetPart.patchName  = presetManager.getCurrentPresetName();
            targetPart.patchBank  = presetManager.getCurrentBankName();
            targetPart.patchState.setProperty("partPatchId",   targetPart.patchId,   nullptr);
            targetPart.patchState.setProperty("partPatchName", targetPart.patchName, nullptr);
            targetPart.patchState.setProperty("partPatchBank", targetPart.patchBank, nullptr);
            syncPartParamValuesFromTree(clamped, targetPart.patchState);
        }

        // Restore the currently edited part's APVTS state
        if (activePart.patchState.isValid() && activePart.patchState.getNumChildren() > 0)
            apvts.replaceState(activePart.patchState.createCopy());

        return loaded;
    }
}

void HyperION16AudioProcessor::cacheParameterPointers() {
    auto get = [this](const char* id) -> std::atomic<float>* {
        return apvts.getRawParameterValue(id);
    };

    cachedParams.osc1Bank      = get("osc1Bank");
    cachedParams.osc1Wave      = get("osc1Wave");
    cachedParams.wavePos       = get("wavePos");
    cachedParams.unisonVoices  = get("unisonVoices");
    cachedParams.unisonDetune  = get("unisonDetune");
    cachedParams.unisonSpread  = get("unisonSpread");
    cachedParams.unisonMix     = get("unisonMix");

    cachedParams.osc2Wave      = get("osc2Wave");
    cachedParams.osc2Mix       = get("osc2Mix");
    cachedParams.osc2Semi      = get("osc2Semi");
    cachedParams.osc2Fine      = get("osc2Fine");
    cachedParams.osc3Wave      = get("osc3Wave");
    cachedParams.osc3Mix       = get("osc3Mix");
    cachedParams.osc3Semi      = get("osc3Semi");
    cachedParams.osc3Fine      = get("osc3Fine");

    cachedParams.subMix        = get("subMix");
    cachedParams.subShape      = get("subShape");
    cachedParams.noiseLevel    = get("noiseLevel");
    cachedParams.noiseColor    = get("noiseColor");
    cachedParams.ringModMix    = get("ringModMix");

    cachedParams.filter1Model  = get("filter1Model");
    cachedParams.filterRouting = get("filterRouting");
    cachedParams.filter1Cutoff = get("filter1Cutoff");
    cachedParams.filter1Res    = get("filter1Res");
    cachedParams.filter1EnvAmt = get("filter1EnvAmt");
    cachedParams.filter1Drive  = get("filter1Drive");
    cachedParams.semMorph      = get("semMorph");
    cachedParams.keyTrack      = get("keyTrack");

    cachedParams.filter2Mode   = get("filter2Mode");
    cachedParams.filter2Cutoff = get("filter2Cutoff");
    cachedParams.filter2Res    = get("filter2Res");
    cachedParams.f2EnvAmt      = get("f2EnvAmt");
    cachedParams.f2Spread      = get("f2Spread");

    cachedParams.vintageDrift  = get("vintageDrift");
    cachedParams.voiceSpread   = get("voiceSpread");

    cachedParams.env1A = get("env1A"); cachedParams.env1D = get("env1D");
    cachedParams.env1S = get("env1S"); cachedParams.env1R = get("env1R");
    cachedParams.env2A = get("env2A"); cachedParams.env2D = get("env2D");
    cachedParams.env2S = get("env2S"); cachedParams.env2R = get("env2R");
    cachedParams.env3A = get("env3A"); cachedParams.env3D = get("env3D");
    cachedParams.env3S = get("env3S"); cachedParams.env3R = get("env3R");

    cachedParams.lfo1Wave   = get("lfo1Wave");
    cachedParams.lfo1Sync   = get("lfo1Sync");
    cachedParams.lfo1Rate   = get("lfo1Rate");
    cachedParams.lfo1Div    = get("lfo1Div");
    cachedParams.lfo1Retrig = get("lfo1Retrig");

    cachedParams.lfo2Wave   = get("lfo2Wave");
    cachedParams.lfo2Sync   = get("lfo2Sync");
    cachedParams.lfo2Rate   = get("lfo2Rate");
    cachedParams.lfo2Div    = get("lfo2Div");
    cachedParams.lfo2Retrig = get("lfo2Retrig");

    cachedParams.lfo3Wave   = get("lfo3Wave");
    cachedParams.lfo3Sync   = get("lfo3Sync");
    cachedParams.lfo3Rate   = get("lfo3Rate");
    cachedParams.lfo3Div    = get("lfo3Div");
    cachedParams.lfo3Retrig = get("lfo3Retrig");

    cachedParams.xmodOsc3Pitch = get("xmodOsc3Pitch");
    cachedParams.xmodOsc3Wave  = get("xmodOsc3Wave");
    cachedParams.xmodOsc3Filt  = get("xmodOsc3Filt");
    cachedParams.xmodEnv2Pitch = get("xmodEnv2Pitch");

    cachedParams.animate1 = get("animate1");
    cachedParams.animate2 = get("animate2");

    for (int s = 0; s < Redtails::Synth::ModMatrixEngine::kNumSlots; ++s) {
        const auto us = static_cast<size_t>(s);
        const juce::String prefix = "mod" + juce::String(s + 1);
        cachedParams.modSlots[us].src = apvts.getRawParameterValue(prefix + "Src");
        cachedParams.modSlots[us].dst = apvts.getRawParameterValue(prefix + "Dst");
        cachedParams.modSlots[us].amt = apvts.getRawParameterValue(prefix + "Amt");
    }

    cachedParams.phaserMix      = get("phaserMix");
    cachedParams.phaserRate     = get("phaserRate");
    cachedParams.phaserDepth    = get("phaserDepth");
    cachedParams.phaserFeedback = get("phaserFeedback");

    cachedParams.chorusMix   = get("chorusMix");
    cachedParams.chorusRate  = get("chorusRate");
    cachedParams.chorusDepth = get("chorusDepth");

    cachedParams.delayMix           = get("delayMix");
    cachedParams.delayTime          = get("delayTime");
    cachedParams.delayFeedback      = get("delayFeedback");
    cachedParams.delayTapeMode      = get(Redtails::Synth::ParamIDs::delayTapeMode);
    cachedParams.delayFeedback200   = get(Redtails::Synth::ParamIDs::delayFeedback200);
    cachedParams.knobQuantizeMode   = get(Redtails::Synth::ParamIDs::knobQuantizeMode);

    cachedParams.osc3Mode           = get(Redtails::Synth::ParamIDs::osc3Mode);
    cachedParams.oscBalance         = get(Redtails::Synth::ParamIDs::oscBalance);
    cachedParams.oscFmMode          = get(Redtails::Synth::ParamIDs::oscFmMode);
    cachedParams.oscFmAmount        = get(Redtails::Synth::ParamIDs::oscFmAmount);
    cachedParams.oscPhaseInit       = get(Redtails::Synth::ParamIDs::oscPhaseInit);
    cachedParams.oscPunch           = get(Redtails::Synth::ParamIDs::oscPunch);
    cachedParams.wtInterpolation    = get(Redtails::Synth::ParamIDs::wtInterpolation);
    cachedParams.wtFormantShift     = get(Redtails::Synth::ParamIDs::wtFormantShift);
    cachedParams.hypersawEnable     = get(Redtails::Synth::ParamIDs::hypersawEnable);
    cachedParams.hypersawDensity    = get(Redtails::Synth::ParamIDs::hypersawDensity);
    cachedParams.hypersawDetune     = get(Redtails::Synth::ParamIDs::hypersawDetune);
    cachedParams.hypersawSubMix     = get(Redtails::Synth::ParamIDs::hypersawSubMix);
    cachedParams.hypersawSync       = get(Redtails::Synth::ParamIDs::hypersawSync);
    cachedParams.ampSustainSlope    = get(Redtails::Synth::ParamIDs::ampSustainSlope);
    cachedParams.fltSustainSlope    = get(Redtails::Synth::ParamIDs::fltSustainSlope);
    cachedParams.lfo1Mode           = get(Redtails::Synth::ParamIDs::lfo1Mode);
    cachedParams.lfo1Contour        = get(Redtails::Synth::ParamIDs::lfo1Contour);
    cachedParams.lfo1Keyfollow      = get(Redtails::Synth::ParamIDs::lfo1Keyfollow);
    cachedParams.lfo2Mode           = get(Redtails::Synth::ParamIDs::lfo2Mode);
    cachedParams.lfo2Contour        = get(Redtails::Synth::ParamIDs::lfo2Contour);
    cachedParams.lfo2Keyfollow      = get(Redtails::Synth::ParamIDs::lfo2Keyfollow);
    cachedParams.fltKeyBaseNote     = get(Redtails::Synth::ParamIDs::fltKeyBaseNote);
    cachedParams.fltCascadeMode     = get(Redtails::Synth::ParamIDs::fltCascadeMode);
    cachedParams.fltCascadeOverload = get(Redtails::Synth::ParamIDs::fltCascadeOverload);
    cachedParams.satLoFiMode        = get(Redtails::Synth::ParamIDs::satLoFiMode);
    cachedParams.satLoFiAmount      = get(Redtails::Synth::ParamIDs::satLoFiAmount);

    cachedParams.reverbMix   = get("reverbMix");
    cachedParams.reverbDecay = get("reverbDecay");
    cachedParams.reverbSize  = get("reverbSize");
    cachedParams.reverbDamp  = get("reverbDamp");

    cachedParams.masterGain     = get("masterGain");
    cachedParams.glueThresh     = get("glueThresh");
    cachedParams.glueRatio      = get("glueRatio");
    cachedParams.glueMakeup     = get("glueMakeup");
    cachedParams.limiterCeiling = get("limiterCeiling");
    // Virus TI2 Full Import Parity (DSP-wired)
    cachedParams.eqLowGain           = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::eqLowGain);
    cachedParams.eqLowFreq           = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::eqLowFreq);
    cachedParams.eqMidGain           = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::eqMidGain);
    cachedParams.eqMidFreq           = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::eqMidFreq);
    cachedParams.eqMidQ              = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::eqMidQ);
    cachedParams.eqHighGain          = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::eqHighGain);
    cachedParams.eqHighFreq          = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::eqHighFreq);
    cachedParams.analogBoost         = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::analogBoost);
    cachedParams.analogBoostTune     = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::analogBoostTune);
    cachedParams.characterMode       = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::characterMode);
    cachedParams.distortionType      = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::distortionType);
    cachedParams.distortionIntensity = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::distortionIntensity);
    cachedParams.delayClockDiv       = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::delayClockDiv);
    cachedParams.portamentoTime      = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::portamentoTime);
    cachedParams.monoMode            = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::monoMode);
    cachedParams.oscSync             = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::oscSync);
    cachedParams.osc1Semi            = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::osc1Semi);
    cachedParams.osc1Fine            = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::osc1Fine);
    cachedParams.pitchBendUp         = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::pitchBendUp);
    cachedParams.pitchBendDown       = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::pitchBendDown);
    cachedParams.env4A               = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::env4A);
    cachedParams.env4D               = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::env4D);
    cachedParams.env4S               = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::env4S);
    cachedParams.env4R               = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::env4R);
    cachedParams.arpMode             = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::arpMode);
    cachedParams.arpModeExtended     = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::arpModeExtended);
    cachedParams.arpRate             = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::arpRate);
    cachedParams.arpOctaves          = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::arpOctaves);
    cachedParams.arpSwing            = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::arpSwing);
    cachedParams.arpNoteLength       = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::arpNoteLength);
    cachedParams.arpHold             = apvts.getRawParameterValue(Redtails::Synth::ParamIDs::arpHold);
}

juce::AudioProcessorValueTreeState::ParameterLayout HyperION16AudioProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "uiTheme", "UI Color Theme",
        juce::StringArray{ "TI Polar", "Virus Indigo", "Solar Flare", "Acid Matrix", "Chroma Flow" },
        0));
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        "autoTheme", "Auto Theme Sync", true));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "osc1Bank", "Synth Bank",
        juce::StringArray{ "Virus TI", "Jupiter-8", "Sequential / OB", "Novation Peak", "Diva Circuit", "User Custom WAV" },
        0));
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "osc1Wave", "Waveform",
        juce::StringArray{
            "Wave 1",  "Wave 2",  "Wave 3",  "Wave 4",
            "Wave 5",  "Wave 6",  "Wave 7",  "Wave 8",
            "Wave 9",  "Wave 10", "Wave 11", "Wave 12",
            "Wave 13", "Wave 14", "Wave 15", "Wave 16"
        },
        0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "wavePos", "Wave Position", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.25f));
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "unisonVoices", "Unison Voices",
        juce::StringArray{ "1 Voice", "3 Voices", "5 Voices", "7 SuperSaw", "9 HyperSaw" },
        3));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "unisonDetune", "Unison Detune", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.26f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "unisonSpread", "Unison Spread", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.85f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "unisonMix", "Unison Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.75f));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "osc2Wave", "Osc 2 Waveform",
        juce::StringArray{
            "Wave 1",  "Wave 2",  "Wave 3",  "Wave 4",
            "Wave 5",  "Wave 6",  "Wave 7",  "Wave 8",
            "Wave 9",  "Wave 10", "Wave 11", "Wave 12",
            "Wave 13", "Wave 14", "Wave 15", "Wave 16"
        },
        0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc2Mix", "Osc 2 Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc2Semi", "Osc 2 Semitones", juce::NormalisableRange<float>(-48.0f, 48.0f, 1.0f), -12.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc2Fine", "Osc 2 Fine", juce::NormalisableRange<float>(-100.0f, 100.0f, 1.0f), 14.0f));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "osc3Wave", "Osc 3 Waveform",
        juce::StringArray{
            "Wave 1",  "Wave 2",  "Wave 3",  "Wave 4",
            "Wave 5",  "Wave 6",  "Wave 7",  "Wave 8",
            "Wave 9",  "Wave 10", "Wave 11", "Wave 12",
            "Wave 13", "Wave 14", "Wave 15", "Wave 16"
        },
        2));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc3Mix", "Osc 3 Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.20f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc3Semi", "Osc 3 Semitones", juce::NormalisableRange<float>(-48.0f, 48.0f, 1.0f), 7.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc3Fine", "Osc 3 Fine", juce::NormalisableRange<float>(-100.0f, 100.0f, 1.0f), -8.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "subMix", "Sub Osc Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.25f));
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "subShape", "Sub Shape",
        juce::StringArray{ "Sine", "Triangle", "Pulse" },
        0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "noiseLevel", "Noise Level", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.05f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "noiseColor", "Noise Color", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.55f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "ringModMix", "Ring Mod Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f));

    // Dual ZDF Filter Section - All 17 Filter 1 models & 12 Filter 2 modes available for every synth bank
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "filter1Model", "Filter 1 Model",
        juce::StringArray{
            "Jupiter-8: LP 24dB",
            "Jupiter-8: LP 12dB",
            "Sequential/OB: SEM Morph",
            "Sequential/OB: LP 24dB",
            "Sequential/OB: LP 12dB",
            "Sequential/OB: BP/Notch",
            "Virus TI: Cascade 24dB",
            "Virus TI: Cascade 12dB",
            "Virus TI: Band-Reject",
            "Novation Peak: LP 24dB",
            "Novation Peak: LP 12dB",
            "Novation Peak: BP 12dB",
            "Novation Peak: HP 12dB",
            "Diva Circuit: Ladder 24dB",
            "Diva Circuit: Ladder 12dB",
            "Diva Circuit: Bite 24dB",
            "Diva Circuit: Multimode"
        },
        0));
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "filterRouting", "Filter Routing",
        juce::StringArray{ "Serial (F1->F2)", "Parallel (F1+F2)", "Split (1+2 | 3+Sub)" },
        0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "filter1Cutoff", "Filter 1 Cutoff",
        juce::NormalisableRange<float>(15.0f, 22000.0f, 1.0f, 0.28f), 3200.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "filter1Res", "Filter 1 Resonance", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.22f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "filter1EnvAmt", "Filter 1 Env Amt", juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f), 0.35f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "filter1Drive", "Filter 1 Drive", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.20f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "semMorph", "SEM LP-Notch-HP", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "keyTrack", "Key Track", juce::NormalisableRange<float>(-1.0f, 2.0f, 0.001f), 0.50f));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "filter2Mode", "Filter 2 Mode",
        juce::StringArray{
            "LP 12dB (Core)",
            "BP 12dB (Core)",
            "HP 12dB (Core)",
            "Notch 12dB (Core)",
            "Jupiter/Diva: LP 24dB",
            "Peak/Virus: BP 24dB",
            "HP 24dB Sculptor",
            "Virus/OB: Band-Reject",
            "Vowel / Formant Notch",
            "Diva: Bite LP 24dB",
            "Peak: Overdrive BP",
            "Tilt Morph (LP <-> HP)"
        },
        0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "filter2Cutoff", "Filter 2 Cutoff",
        juce::NormalisableRange<float>(15.0f, 22000.0f, 1.0f, 0.28f), 14000.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "filter2Res", "Filter 2 Resonance", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.12f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "f2EnvAmt", "Filter 2 Env Amt", juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f), 0.15f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "f2Spread", "Filter 2 Spread", juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f), 0.30f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "vintageDrift", "Vintage Drift", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.30f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "voiceSpread", "Voice Pan Spread", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.45f));

    auto timeRange = juce::NormalisableRange<float>(0.0005f, 20.0f, 0.0005f, 0.26f);
    params.push_back(std::make_unique<juce::AudioParameterFloat>("env1A", "Env 1 Attack",  timeRange, 0.008f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("env1D", "Env 1 Decay",   timeRange, 0.320f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("env1S", "Env 1 Sustain", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.78f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("env1R", "Env 1 Release", timeRange, 0.400f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>("env2A", "Env 2 Attack",  timeRange, 0.012f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("env2D", "Env 2 Decay",   timeRange, 0.450f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("env2S", "Env 2 Sustain", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("env2R", "Env 2 Release", timeRange, 0.420f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>("env3A", "Env 3 Attack",  timeRange, 0.160f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("env3D", "Env 3 Decay",   timeRange, 0.600f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("env3S", "Env 3 Sustain", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.50f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("env3R", "Env 3 Release", timeRange, 0.500f));

    const juce::StringArray lfoWaves { "Sine", "Triangle", "Saw Up", "Ramp Down", "Square", "S&H Random", "Smooth Rand" };
    const juce::StringArray lfoDivs  { "4/1", "2/1", "1/1", "1/2D", "1/2", "1/2T", "1/4D", "1/4", "1/4T", "1/8D", "1/8", "1/8T", "1/16", "1/32" };
    auto lfoRateRange = juce::NormalisableRange<float>(0.01f, 100.0f, 0.01f, 0.26f);

    params.push_back(std::make_unique<juce::AudioParameterChoice>("lfo1Wave",   "LFO 1 Wave", lfoWaves, 1));
    params.push_back(std::make_unique<juce::AudioParameterBool>  ("lfo1Sync",   "LFO 1 Sync", false));
    params.push_back(std::make_unique<juce::AudioParameterFloat> ("lfo1Rate",   "LFO 1 Rate", lfoRateRange, 1.80f));
    params.push_back(std::make_unique<juce::AudioParameterChoice>("lfo1Div",    "LFO 1 Div",  lfoDivs, 7));
    params.push_back(std::make_unique<juce::AudioParameterBool>  ("lfo1Retrig", "LFO 1 Retrig", true));

    params.push_back(std::make_unique<juce::AudioParameterChoice>("lfo2Wave",   "LFO 2 Wave", lfoWaves, 0));
    params.push_back(std::make_unique<juce::AudioParameterBool>  ("lfo2Sync",   "LFO 2 Sync", true));
    params.push_back(std::make_unique<juce::AudioParameterFloat> ("lfo2Rate",   "LFO 2 Rate", lfoRateRange, 0.50f));
    params.push_back(std::make_unique<juce::AudioParameterChoice>("lfo2Div",    "LFO 2 Div",  lfoDivs, 4));
    params.push_back(std::make_unique<juce::AudioParameterBool>  ("lfo2Retrig", "LFO 2 Retrig", false));

    params.push_back(std::make_unique<juce::AudioParameterChoice>("lfo3Wave",   "LFO 3 Wave", lfoWaves, 6));
    params.push_back(std::make_unique<juce::AudioParameterBool>  ("lfo3Sync",   "LFO 3 Sync", false));
    params.push_back(std::make_unique<juce::AudioParameterFloat> ("lfo3Rate",   "LFO 3 Rate", lfoRateRange, 0.35f));
    params.push_back(std::make_unique<juce::AudioParameterChoice>("lfo3Div",    "LFO 3 Div",  lfoDivs, 2));
    params.push_back(std::make_unique<juce::AudioParameterBool>  ("lfo3Retrig", "LFO 3 Retrig", false));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "xmodOsc3Pitch", "X-Mod Osc3->Osc1 Pitch", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "xmodOsc3Wave", "X-Mod Osc3->WavePos", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "xmodOsc3Filt", "X-Mod Osc3->F1 Cutoff", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "xmodEnv2Pitch", "PolyMod Env2->Osc1 Pitch", juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f), 0.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "animate1", "Animate 1", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "animate2", "Animate 2", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f));

    const juce::StringArray modSrcNames {
        "Off", "Env 1 (Amp)", "Env 2 (Filter)", "Env 3 (Mod)",
        "LFO 1", "LFO 2", "LFO 3",
        "Velocity", "Mod Wheel", "Aftertouch", "Key Track",
        "Animate 1", "Animate 2", "Env 4 (Mod)"
    };
    const juce::StringArray modDstNames {
        "Off",
        "Osc 1 Pitch", "Osc 1 Wave Pos", "Osc 2 Pitch", "Osc 3 Pitch",
        "Unison Detune", "Osc 2 Mix", "Osc 3 Mix", "Sub Mix",
        "Filter 1 Cutoff", "Filter 1 Res", "Filter 1 Drive", "SEM Morph",
        "Filter 2 Cutoff", "Filter 2 Res", "Voice Spread",
        "LFO 1 Rate", "LFO 2 Rate", "Chorus Mix", "Delay Mix",
        "Phaser Mix", "Reverb Mix", "Master Gain"
    };

    struct DefaultSlot { int src; int dst; float amt; };
    static constexpr int kNumModSlots = Redtails::Synth::ModMatrixEngine::kNumSlots;
    static constexpr DefaultSlot kDefaultSlots[kNumModSlots] = {
        { 11,  9,  0.42f },
        { 11,  5,  0.30f },
        { 12,  2,  0.55f },
        { 12, 18,  0.35f },
        {  4,  9,  0.00f },
        {  5,  2,  0.00f },
        {  8,  1,  0.00f },
        {  9, 10,  0.00f }
        // Remaining slots (M09-M32) zero-initialize to { 0, 0, 0.0f } (Off)
    };

    for (int s = 0; s < kNumModSlots; ++s) {
        const juce::String prefix = "mod" + juce::String(s + 1);
        const juce::String label  = "Mod " + juce::String(s + 1);
        params.push_back(std::make_unique<juce::AudioParameterChoice>(
            prefix + "Src", label + " Source", modSrcNames, kDefaultSlots[s].src));
        params.push_back(std::make_unique<juce::AudioParameterChoice>(
            prefix + "Dst", label + " Dest",   modDstNames, kDefaultSlots[s].dst));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            prefix + "Amt", label + " Depth",
            juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f), kDefaultSlots[s].amt));
    }

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "phaserMix", "Phaser Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "phaserRate", "Phaser Rate", juce::NormalisableRange<float>(0.01f, 20.0f, 0.01f, 0.35f), 0.45f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "phaserDepth", "Phaser Depth", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.65f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "phaserFeedback", "Phaser Feedback", juce::NormalisableRange<float>(-0.95f, 0.95f, 0.001f), 0.40f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "chorusMix", "Chorus Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.50f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "chorusRate", "Chorus Rate", juce::NormalisableRange<float>(0.01f, 20.0f, 0.01f, 0.35f), 0.65f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "chorusDepth", "Chorus Depth", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.55f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "delayMix", "Delay Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "delayTime", "Delay Time", juce::NormalisableRange<float>(1.0f, 2500.0f, 1.0f, 0.40f), 380.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "delayFeedback", "Delay Feedback", juce::NormalisableRange<float>(0.0f, 1.10f, 0.001f), 0.38f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "reverbMix", "Reverb Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.42f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "reverbDecay", "Reverb Decay", juce::NormalisableRange<float>(0.1f, 30.0f, 0.01f, 0.38f), 2.4f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "reverbSize", "Reverb Size", juce::NormalisableRange<float>(0.2f, 2.5f, 0.001f), 1.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "reverbDamp", "Reverb Damping", juce::NormalisableRange<float>(250.0f, 20000.0f, 1.0f, 0.40f), 6500.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "masterGain", "Master Gain", juce::NormalisableRange<float>(0.0f, 1.5f, 0.001f), 0.80f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "glueThresh", "Glue Threshold", juce::NormalisableRange<float>(-40.0f, 0.0f, 0.1f), -6.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "glueRatio", "Glue Ratio", juce::NormalisableRange<float>(1.0f, 20.0f, 0.1f), 2.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "glueMakeup", "Glue Makeup", juce::NormalisableRange<float>(0.0f, 24.0f, 0.1f), 1.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "limiterCeiling", "Limiter Ceiling", juce::NormalisableRange<float>(-12.0f, 0.0f, 0.05f), -0.3f));

    juce::AudioProcessorValueTreeState::ParameterLayout layout { params.begin(), params.end() };
    Redtails::Synth::ParamIDs::addPhase4Parameters(layout);
    return layout;
}

bool HyperION16AudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    return Redtails::Synth::MultiTimbralEngine::isMultiOutLayoutSupported(layouts);
}

void HyperION16AudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    preparedBlockSize = std::max(1, samplesPerBlock);
    chunkAudioScratch.setSize(getTotalNumOutputChannels(), preparedBlockSize, false, false, true);
    for (auto& ps : partSynths)
        ps.setCurrentPlaybackSampleRate(sampleRate);
    for (auto& de : driftEngines)
        de.prepare(sampleRate);
    masterFxLfo1.prepare(sampleRate);
    masterFxLfo2.prepare(sampleRate);
    masterFxLfo3.prepare(sampleRate);
    multiEngine.prepare(sampleRate, samplesPerBlock);

    SingleSuite::FX::PhaserEngine::Parameters pInit;
    pInit.mix      = cachedParams.phaserMix->load(std::memory_order_relaxed);
    pInit.rateHz   = cachedParams.phaserRate->load(std::memory_order_relaxed);
    pInit.sweep    = cachedParams.phaserDepth->load(std::memory_order_relaxed);
    pInit.feedback = cachedParams.phaserFeedback->load(std::memory_order_relaxed);
    phaserEngine.setParameters(pInit);
    phaserEngine.prepare(sampleRate);
    phaserWasActive = (pInit.mix > 0.0001f);

    chorusEngine.prepare(sampleRate);
    chorusWasActive = (cachedParams.chorusMix->load(std::memory_order_relaxed) > 0.0001f);

    SingleSuite::FX::DelayEngine::Parameters dInit;
    dInit.timeMs   = cachedParams.delayTime->load(std::memory_order_relaxed);
    dInit.feedback = cachedParams.delayFeedback->load(std::memory_order_relaxed);
    dInit.mix      = cachedParams.delayMix->load(std::memory_order_relaxed);
    dInit.pingPong = true;
    delayEngine.setParameters(dInit);
    delayEngine.prepare(sampleRate);
    delayWasActive = (dInit.mix > 0.0001f);

    reverbEngine.prepare(sampleRate);
    ReverbParams rInit;
    const float rawInitDecay = cachedParams.reverbDecay->load(std::memory_order_relaxed);
    const float rawInitSize  = cachedParams.reverbSize->load(std::memory_order_relaxed);
    const float rawInitDamp  = cachedParams.reverbDamp->load(std::memory_order_relaxed);
    rInit.decay   = std::clamp(rawInitDecay, 0.1f, 30.0f);
    rInit.size    = std::clamp(rawInitSize, 0.2f, 2.5f);
    rInit.damping = (rawInitDamp <= 1.0f)
        ? (250.0f * std::pow(80.0f, std::clamp(rawInitDamp, 0.0f, 1.0f)))
        : std::clamp(rawInitDamp, 250.0f, 20000.0f);
    reverbEngine.updateBlock(rInit);
    reverbWasActive = (cachedParams.reverbMix->load(std::memory_order_relaxed) > 0.0001f);
    reverbSendTailSamples = 0;

    masterDynamics.prepare(sampleRate, samplesPerBlock);
    setLatencySamples(masterDynamics.getLatencySamples());
    currentSampleRate = (sampleRate > 1000.0) ? sampleRate : 44100.0;
    masterEqCharacter.prepare(currentSampleRate);
    monoMidiScratch.ensureSize(16384);
    midiChunkScratch.ensureSize(static_cast<size_t>(preparedBlockSize) * 64u + 2048u);
    for (auto& stack : monoNoteStacks)
        stack.clear();
    monoActiveNote.fill(0);
    distHoldL = distHoldR = 0.0f;
    distHoldCounter = 0;
    distDcL.prepare(currentSampleRate);
    distDcR.prepare(currentSampleRate);
}

void HyperION16AudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {
    const int totalSamples = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();
    if (numChannels > chunkAudioScratch.getNumChannels()) {
        buffer.clear();
        return;
    }

    for (int blockStart = 0; blockStart < totalSamples; blockStart += preparedBlockSize) {
        const int blockLength = std::min(preparedBlockSize, totalSamples - blockStart);
        chunkAudioScratch.clear();
        midiChunkScratch.clear();
        if (blockStart + blockLength == totalSamples) {
            for (const auto metadata : midiMessages) {
                if (metadata.samplePosition >= blockStart)
                    midiChunkScratch.addEvent(metadata.getMessage(), metadata.samplePosition - blockStart);
            }
        } else {
            midiChunkScratch.addEvents(midiMessages, blockStart, blockLength, -blockStart);
        }
        processBlockChunk(chunkAudioScratch, midiChunkScratch);
        for (int channel = 0; channel < numChannels; ++channel)
            buffer.copyFrom(channel, blockStart, chunkAudioScratch, channel, 0, blockLength);
    }
}

void HyperION16AudioProcessor::processBlockChunk(juce::AudioBuffer<float>& buffer,
                                                  juce::MidiBuffer& midiMessages) {
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    const int numSamples = buffer.getNumSamples();
    if (buffer.getNumChannels() < 2 || numSamples == 0)
        return;

    bool hostIsPlaying = false;
    if (auto* activePlayHead = getPlayHead()) {
        if (const auto pos = activePlayHead->getPosition()) {
            if (const auto bpm = pos->getBpm()) {
                if (*bpm > 10.0)
                    hostBpm.store(*bpm, std::memory_order_relaxed);
            }
            hostIsPlaying = pos->getIsPlaying();
        }
    }

    for (const auto metadata : midiMessages) {
        const auto msg = metadata.getMessage();
        if (msg.isController() && msg.getControllerNumber() == 1) {
            modWheelValue.store(static_cast<float>(msg.getControllerValue()) / 127.0f, std::memory_order_relaxed);
        } else if (msg.isChannelPressure()) {
            aftertouchValue.store(static_cast<float>(msg.getChannelPressureValue()) / 127.0f, std::memory_order_relaxed);
        } else if (msg.isAftertouch()) {
            aftertouchValue.store(static_cast<float>(msg.getAfterTouchValue()) / 127.0f, std::memory_order_relaxed);
        }
    }

    // Sync live APVTS parameters for the currently edited part (lock-free),
    // skipped while background part loads or batch conversions temporarily stage APVTS.
    if (!suppressLiveApvtsSync.load(std::memory_order_acquire))
        syncActivePartParamValuesFromLiveAPVTS(multiEngine.getActiveEditPart());

    // Step 1: Route MIDI to all 16 parts (Channel, Key/Vel Splits, Transpose, 32-Step Arp)
    multiEngine.routeMidiToParts(midiMessages, numSamples,
                                 hostBpm.load(std::memory_order_relaxed), hostIsPlaying);

    // Step 2: Render active parts simultaneously into their own stereo scratch buffers
    std::array<int, Redtails::Synth::MultiTimbralEngine::kNumParts> activeVoiceCounts {};
    for (int p = 0; p < Redtails::Synth::MultiTimbralEngine::kNumParts; ++p) {
        auto& part = multiEngine.getPart(p);
        auto& ps   = partSynths[static_cast<size_t>(p)];

        int activeVoices = 0;
        for (int v = 0; v < ps.getNumVoices(); ++v) {
            if (auto* voice = ps.getVoice(v); voice != nullptr && voice->isVoiceActive())
                ++activeVoices;
        }

        if (!part.getAudioRouting().enabled.load(std::memory_order_acquire)) {
            if (activeVoices > 0)
                ps.allNotesOff(0, false);
            continue;
        }

        if (activeVoices > 0 || !part.getMidiBuffer().isEmpty()) {
            const int monoModeVal = static_cast<int>(partParamValues[static_cast<size_t>(p)].monoMode.load(std::memory_order_relaxed));
            if (monoModeVal > 0 && !part.getMidiBuffer().isEmpty()) {
                monoMidiScratch.clear();
                auto& stack = monoNoteStacks[static_cast<size_t>(p)];
                auto& curNote = monoActiveNote[static_cast<size_t>(p)];
                for (const auto meta : part.getMidiBuffer()) {
                    const auto msg = meta.getMessage();
                    const int pos  = meta.samplePosition;
                    if (msg.isNoteOn()) {
                        const int nn = msg.getNoteNumber();
                        if (curNote > 0 && curNote != nn)
                            monoMidiScratch.addEvent(juce::MidiMessage::noteOff(msg.getChannel(), curNote, 0.0f), pos);
                        stack.push(nn);
                        curNote = nn;
                        monoMidiScratch.addEvent(msg, pos);
                    } else if (msg.isNoteOff()) {
                        const int nn = msg.getNoteNumber();
                        stack.erase(nn);
                        if (curNote == nn) {
                            monoMidiScratch.addEvent(msg, pos);
                            if (!stack.empty()) {
                                curNote = stack.back();
                                monoMidiScratch.addEvent(juce::MidiMessage::noteOn(msg.getChannel(), curNote, 0.8f), pos);
                            } else {
                                curNote = 0;
                            }
                        }
                    } else {
                        monoMidiScratch.addEvent(msg, pos);
                    }
                }
                ps.renderNextBlock(part.getAudioBuffer(), monoMidiScratch, 0, numSamples);
            } else {
                ps.renderNextBlock(part.getAudioBuffer(), part.getMidiBuffer(), 0, numSamples);
            }

            activeVoices = 0;
            for (int v = 0; v < ps.getNumVoices(); ++v) {
                if (auto* voice = ps.getVoice(v); voice != nullptr && voice->isVoiceActive())
                    ++activeVoices;
            }
        }
        activeVoiceCounts[static_cast<size_t>(p)] = activeVoices;
    }

    // Step 3: Run per-part FX (EQ, FreqShifter, FilterDelay) & sum to assigned DAW output buses
    multiEngine.processFXAndSumToBuses(*this, buffer, numSamples, activeVoiceCounts);

    // Step 4: Run Master FX & Mastering Dynamics on Main Out 1/2 bus
    auto mainBus = getBusBuffer(buffer, false, 0);
    if (mainBus.getNumChannels() < 2)
        return;

    float chorusModOffset     = 0.0f;
    float delayModOffset      = 0.0f;
    float phaserModOffset     = 0.0f;
    float reverbModOffset     = 0.0f;
    float masterGainModOffset = 0.0f;
    const int activePartIdx = multiEngine.getActiveEditPart();
    const bool activePartHasVoices = activeVoiceCounts[static_cast<size_t>(activePartIdx)] > 0;
    const auto& activeParams = partParamValues[static_cast<size_t>(activePartIdx)];
    const double curBpm = hostBpm.load(std::memory_order_relaxed);

    float idleLfo1 = 0.0f, idleLfo2 = 0.0f, idleLfo3 = 0.0f;
    if (!activePartHasVoices) {
        masterFxLfo1.setParameters(
            static_cast<Redtails::Synth::LFOWaveform>(static_cast<int>(activeParams.lfo1Wave.load(std::memory_order_relaxed))),
            activeParams.lfo1Sync.load(std::memory_order_relaxed) > 0.5f,
            activeParams.lfo1Rate.load(std::memory_order_relaxed),
            static_cast<Redtails::Synth::LFOSyncDivision>(static_cast<int>(activeParams.lfo1Div.load(std::memory_order_relaxed))),
            curBpm, 0.0f, 0.0f);
        masterFxLfo2.setParameters(
            static_cast<Redtails::Synth::LFOWaveform>(static_cast<int>(activeParams.lfo2Wave.load(std::memory_order_relaxed))),
            activeParams.lfo2Sync.load(std::memory_order_relaxed) > 0.5f,
            activeParams.lfo2Rate.load(std::memory_order_relaxed),
            static_cast<Redtails::Synth::LFOSyncDivision>(static_cast<int>(activeParams.lfo2Div.load(std::memory_order_relaxed))),
            curBpm, 0.0f, 0.0f);
        masterFxLfo3.setParameters(
            static_cast<Redtails::Synth::LFOWaveform>(static_cast<int>(activeParams.lfo3Wave.load(std::memory_order_relaxed))),
            activeParams.lfo3Sync.load(std::memory_order_relaxed) > 0.5f,
            activeParams.lfo3Rate.load(std::memory_order_relaxed),
            static_cast<Redtails::Synth::LFOSyncDivision>(static_cast<int>(activeParams.lfo3Div.load(std::memory_order_relaxed))),
            curBpm, 0.0f, 0.0f);
        idleLfo1 = masterFxLfo1.advanceBlock(numSamples);
        idleLfo2 = masterFxLfo2.advanceBlock(numSamples);
        idleLfo3 = masterFxLfo3.advanceBlock(numSamples);
    }

    const float env1Val = activePartHasVoices ? lastVoiceEnv1.load(std::memory_order_relaxed) : 0.0f;
    const float env2Val = activePartHasVoices ? lastVoiceEnv2.load(std::memory_order_relaxed) : 0.0f;
    const float env3Val = activePartHasVoices ? lastVoiceEnv3.load(std::memory_order_relaxed) : 0.0f;
    const float env4Val = activePartHasVoices ? lastVoiceEnv4.load(std::memory_order_relaxed) : 0.0f;
    const float lfo1Val = activePartHasVoices ? lastVoiceLfo1.load(std::memory_order_relaxed) : idleLfo1;
    const float lfo2Val = activePartHasVoices ? lastVoiceLfo2.load(std::memory_order_relaxed) : idleLfo2;
    const float lfo3Val = activePartHasVoices ? lastVoiceLfo3.load(std::memory_order_relaxed) : idleLfo3;

    const float anim1 = cachedParams.animate1->load(std::memory_order_relaxed);
    const float anim2 = cachedParams.animate2->load(std::memory_order_relaxed);
    const float mw    = modWheelValue.load(std::memory_order_relaxed);
    const float at    = aftertouchValue.load(std::memory_order_relaxed);

    for (int s = 0; s < Redtails::Synth::ModMatrixEngine::kNumSlots; ++s) {
        const auto us = static_cast<size_t>(s);
        const int dst = static_cast<int>(cachedParams.modSlots[us].dst->load(std::memory_order_relaxed));
        if (dst < 18 || dst > 22)
            continue;

        const float amt = cachedParams.modSlots[us].amt->load(std::memory_order_relaxed);
        if (std::abs(amt) < 1.0e-5f)
            continue;

        const int src = static_cast<int>(cachedParams.modSlots[us].src->load(std::memory_order_relaxed));
        float srcVal = 0.0f;
        switch (src) {
            case 1:  srcVal = env1Val; break;
            case 2:  srcVal = env2Val; break;
            case 3:  srcVal = env3Val; break;
            case 4:  srcVal = lfo1Val; break;
            case 5:  srcVal = lfo2Val; break;
            case 6:  srcVal = lfo3Val; break;
            case 8:  srcVal = mw;      break;
            case 9:  srcVal = at;      break;
            case 11: srcVal = anim1;   break;
            case 12: srcVal = anim2;   break;
            case 13: srcVal = env4Val; break;
            default: continue;
        }

        if (dst == 18)      chorusModOffset     += srcVal * amt;
        else if (dst == 19) delayModOffset      += srcVal * amt;
        else if (dst == 20) phaserModOffset     += srcVal * amt;
        else if (dst == 21) reverbModOffset     += srcVal * amt;
        else if (dst == 22) masterGainModOffset += srcVal * amt;
    }

    const auto& activeArp = multiEngine.getPart(multiEngine.getActiveEditPart()).getArpeggiatorEngine();
    chorusModOffset     += activeArp.getParamLaneOffsetForDest(18);
    delayModOffset      += activeArp.getParamLaneOffsetForDest(19);
    phaserModOffset     += activeArp.getParamLaneOffsetForDest(20);
    reverbModOffset     += activeArp.getParamLaneOffsetForDest(21);
    masterGainModOffset += activeArp.getParamLaneOffsetForDest(22);

    const float effPhaserMix = std::clamp(
        cachedParams.phaserMix->load(std::memory_order_relaxed) + phaserModOffset, 0.0f, 1.0f);
    if (effPhaserMix > 0.0001f) {
        SingleSuite::FX::PhaserEngine::Parameters phaserParams;
        phaserParams.mix      = effPhaserMix;
        phaserParams.rateHz   = cachedParams.phaserRate->load(std::memory_order_relaxed);
        phaserParams.sweep    = cachedParams.phaserDepth->load(std::memory_order_relaxed);
        phaserParams.feedback = cachedParams.phaserFeedback->load(std::memory_order_relaxed);
        phaserEngine.setParameters(phaserParams);
        phaserEngine.process(mainBus, 2);
        phaserWasActive = true;
    } else if (phaserWasActive) {
        phaserEngine.reset();
        phaserWasActive = false;
    }

    const float effChorusMix = std::clamp(
        cachedParams.chorusMix->load(std::memory_order_relaxed) + chorusModOffset, 0.0f, 1.0f);
    if (effChorusMix > 0.0001f) {
        SingleSuite::FX::ChorusEngine::Parameters chorusParams;
        chorusParams.mix        = effChorusMix;
        chorusParams.rateHz     = cachedParams.chorusRate->load(std::memory_order_relaxed);
        chorusParams.depth      = cachedParams.chorusDepth->load(std::memory_order_relaxed);
        chorusParams.fourVoices = true;
        chorusEngine.setParameters(chorusParams);
        chorusEngine.process(mainBus, 2);
        chorusWasActive = true;
    } else if (chorusWasActive) {
        chorusEngine.reset();
        chorusWasActive = false;
    }

    const float effDelayMix = std::clamp(
        cachedParams.delayMix->load(std::memory_order_relaxed) + delayModOffset, 0.0f, 1.0f);
    if (effDelayMix > 0.0001f) {
        SingleSuite::FX::DelayEngine::Parameters delayParams;
        const int tapeMode   = cachedParams.delayTapeMode
            ? static_cast<int>(cachedParams.delayTapeMode->load(std::memory_order_relaxed)) : 0;
        const float coreFb   = cachedParams.delayFeedback->load(std::memory_order_relaxed);
        const float tapeFb   = cachedParams.delayFeedback200
            ? cachedParams.delayFeedback200->load(std::memory_order_relaxed) : coreFb;
        float dlyMs = cachedParams.delayTime->load(std::memory_order_relaxed);
        const int dlyClk = cachedParams.delayClockDiv
            ? static_cast<int>(cachedParams.delayClockDiv->load(std::memory_order_relaxed)) : 0;
        if (dlyClk > 0) {
            const double bpm = std::max(20.0, hostBpm.load(std::memory_order_relaxed));
            const double beatMs = 60000.0 / bpm;
            static constexpr double kDivMults[9] = { 1.0, 0.25, 0.5, 1.0, 2.0, 0.75, 1.5, 1.0 / 3.0, 2.0 / 3.0 };
            dlyMs = static_cast<float>(std::clamp(beatMs * kDivMults[std::clamp(dlyClk, 0, 8)], 1.0, 2500.0));
        }
        delayParams.timeMs      = dlyMs;
        delayParams.feedback    = (tapeMode > 0) ? tapeFb : coreFb;
        delayParams.mix         = effDelayMix;
        delayParams.pingPong    = true;
        delayParams.tapeMode    = tapeMode;
        delayParams.feedback200 = (tapeMode > 0);
        delayEngine.setParameters(delayParams);
        delayEngine.process(mainBus, 2);
        delayWasActive = true;
    } else if (delayWasActive) {
        delayEngine.reset();
        delayWasActive = false;
    }

    constexpr float kReverbWetBoost = 2.0f;
    const float revMix = std::clamp(
        cachedParams.reverbMix->load(std::memory_order_relaxed) + reverbModOffset, 0.0f, 1.0f);
    const auto& revSendBuf = multiEngine.getGlobalReverbSendBuffer();
    const bool hasRevSendBuf = (revSendBuf.getNumChannels() >= 2 && revSendBuf.getNumSamples() >= numSamples);
    const bool hasRevSendSignal = hasRevSendBuf
        && (revSendBuf.getMagnitude(0, 0, numSamples) > 1.0e-5f
            || revSendBuf.getMagnitude(1, 0, numSamples) > 1.0e-5f);

    if (revMix > 0.0001f || hasRevSendSignal || reverbSendTailSamples > 0) {
        ReverbParams revParams;
        const float rawDecay = cachedParams.reverbDecay->load(std::memory_order_relaxed);
        const float rawSize  = cachedParams.reverbSize->load(std::memory_order_relaxed);
        const float rawDamp  = cachedParams.reverbDamp->load(std::memory_order_relaxed);
        revParams.decay   = std::clamp(rawDecay, 0.1f, 30.0f);
        revParams.size    = std::clamp(rawSize, 0.2f, 2.5f);
        revParams.damping = (rawDamp <= 1.0f)
            ? (250.0f * std::pow(80.0f, std::clamp(rawDamp, 0.0f, 1.0f)))
            : std::clamp(rawDamp, 250.0f, 20000.0f);
        reverbEngine.updateBlock(revParams);

        if (hasRevSendSignal) {
            reverbSendTailSamples = static_cast<int>(currentSampleRate * std::clamp(revParams.decay, 0.5f, 10.0f));
        } else if (revMix <= 0.0001f) {
            reverbSendTailSamples = std::max(0, reverbSendTailSamples - numSamples);
        }

        float* chL = mainBus.getWritePointer(0);
        float* chR = mainBus.getWritePointer(1);
        const float* sendL = hasRevSendBuf ? revSendBuf.getReadPointer(0) : nullptr;
        const float* sendR = hasRevSendBuf ? revSendBuf.getReadPointer(1) : nullptr;
        const float dryScale = 1.0f - revMix;
        for (int i = 0; i < numSamples; ++i) {
            const float dryL = chL[i];
            const float dryR = chR[i];
            const float inL  = dryL * revMix + (sendL != nullptr ? sendL[i] : 0.0f);
            const float inR  = dryR * revMix + (sendR != nullptr ? sendR[i] : 0.0f);
            float wetL = 0.0f;
            float wetR = 0.0f;
            reverbEngine.processSample(inL, inR, wetL, wetR);
            chL[i] = dryL * dryScale + wetL * kReverbWetBoost;
            chR[i] = dryR * dryScale + wetR * kReverbWetBoost;
        }
        reverbWasActive = true;
    } else if (reverbWasActive) {
        reverbEngine.reset();
        reverbWasActive = false;
        reverbSendTailSamples = 0;
    }

    // --- Virus TI2 Distortion Stage (10 curves: Light..RateReducer) ---
    const int distType = cachedParams.distortionType
        ? static_cast<int>(cachedParams.distortionType->load(std::memory_order_relaxed)) : 0;
    const float distAmt = cachedParams.distortionIntensity
        ? cachedParams.distortionIntensity->load(std::memory_order_relaxed) : 0.0f;
    if (distType > 0 && distAmt > 0.001f) {
        float* chL = mainBus.getWritePointer(0);
        float* chR = mainBus.getWritePointer(1);
        const float drive = 1.0f + distAmt * 14.0f;
        const int srStep  = std::max(1, 1 + static_cast<int>(distAmt * 24.0f));
        const float qSteps = std::max(2.0f, 32.0f - distAmt * 28.0f);

        auto shapeDist = [&](float x) noexcept -> float {
            switch (distType) {
                case 1: return std::tanh(x * (1.0f + distAmt * 2.5f));                 // Light
                case 2: return std::tanh(x * (1.0f + distAmt * 5.0f));                 // Soft
                case 3: return std::atan(x * drive) * (2.0f / juce::MathConstants<float>::pi); // Middle
                case 4: return std::clamp(x * drive, -0.85f, 0.85f);                   // Hard
                case 5: return std::clamp(x * (drive * 1.5f), -1.0f, 1.0f);            // Digital
                case 6: return std::sin(std::clamp(x * drive, -3.14159f, 3.14159f));   // Shaper
                case 8: return std::round(x * qSteps) / qSteps;                        // BitReducer
                default: return x;
            }
        };

        for (int i = 0; i < numSamples; ++i) {
            if (distType == 9) { // RateReducer
                if (++distHoldCounter >= srStep) {
                    distHoldCounter = 0;
                    distHoldL = chL[i];
                    distHoldR = chR[i];
                }
                chL[i] = chL[i] + (distHoldL - chL[i]) * distAmt;
                chR[i] = chR[i] + (distHoldR - chR[i]) * distAmt;
            } else if (distType == 7) { // Rectifier (DC-blocked)
                const float rectL = distDcL.process(std::abs(std::tanh(chL[i] * drive)) * 2.0f);
                const float rectR = distDcR.process(std::abs(std::tanh(chR[i] * drive)) * 2.0f);
                chL[i] = chL[i] + (rectL - chL[i]) * distAmt;
                chR[i] = chR[i] + (rectR - chR[i]) * distAmt;
            } else {
                chL[i] = chL[i] + (shapeDist(chL[i]) - chL[i]) * distAmt;
                chR[i] = chR[i] + (shapeDist(chR[i]) - chR[i]) * distAmt;
            }
        }
    }

    // --- Virus TI2 3-Band Parametric EQ + Analog Boost + Character Mode (zero heap allocations) ---
    const float eqLG     = cachedParams.eqLowGain       ? cachedParams.eqLowGain->load(std::memory_order_relaxed)       : 0.0f;
    const float eqLFNorm = cachedParams.eqLowFreq       ? cachedParams.eqLowFreq->load(std::memory_order_relaxed)       : 0.25f;
    const float eqMG     = cachedParams.eqMidGain       ? cachedParams.eqMidGain->load(std::memory_order_relaxed)       : 0.0f;
    const float eqMFNorm = cachedParams.eqMidFreq       ? cachedParams.eqMidFreq->load(std::memory_order_relaxed)       : 0.50f;
    const float eqMQNorm = cachedParams.eqMidQ          ? cachedParams.eqMidQ->load(std::memory_order_relaxed)          : 0.40f;
    const float eqHG     = cachedParams.eqHighGain      ? cachedParams.eqHighGain->load(std::memory_order_relaxed)      : 0.0f;
    const float eqHFNorm = cachedParams.eqHighFreq      ? cachedParams.eqHighFreq->load(std::memory_order_relaxed)      : 0.75f;
    const float aBoost   = cachedParams.analogBoost     ? cachedParams.analogBoost->load(std::memory_order_relaxed)     : 0.0f;
    const float aTune    = cachedParams.analogBoostTune ? cachedParams.analogBoostTune->load(std::memory_order_relaxed) : 0.35f;
    const int   charMode = cachedParams.characterMode   ? static_cast<int>(cachedParams.characterMode->load(std::memory_order_relaxed)) : 0;

    masterEqCharacter.processBlock(mainBus,
                                   eqLG, eqLFNorm,
                                   eqMG, eqMFNorm, eqMQNorm,
                                   eqHG, eqHFNorm,
                                   aBoost, aTune, charMode);

    const float effMasterGain = std::clamp(
        cachedParams.masterGain->load(std::memory_order_relaxed) + masterGainModOffset, 0.0f, 1.5f);
    mainBus.applyGain(effMasterGain);

    Redtails::Synth::MasterDynamicsStage::Parameters dynParams;
    dynParams.glueThresholdDb  = cachedParams.glueThresh->load(std::memory_order_relaxed);
    dynParams.glueRatio        = cachedParams.glueRatio->load(std::memory_order_relaxed);
    dynParams.glueMakeupDb     = cachedParams.glueMakeup->load(std::memory_order_relaxed);
    dynParams.limiterCeilingDb = cachedParams.limiterCeiling->load(std::memory_order_relaxed);
    masterDynamics.setParameters(dynParams);
    masterDynamics.process(mainBus);

    peakLeft.store(mainBus.getMagnitude(0, 0, numSamples), std::memory_order_relaxed);
    peakRight.store(mainBus.getMagnitude(1, 0, numSamples), std::memory_order_relaxed);
    gainReductionDb.store(masterDynamics.getLastGainReductionDb(), std::memory_order_relaxed);
}

void HyperION16AudioProcessor::setCurrentProgram(int index) {
    loadFactoryPreset(index);
}

const juce::String HyperION16AudioProcessor::getProgramName(int index) {
    return presetManager.getFactoryBank().getPresetName(index);
}

void HyperION16AudioProcessor::sanitizePatchTree(juce::ValueTree& stateTree) {
    if (!stateTree.isValid())
        return;

    int routing = 0;
    int f2Mode  = 0;
    float f2Cut = 0.0f;
    juce::ValueTree f2CutNode;
    bool hasRouting = false, hasF2Mode = false, hasF2Cut = false;

    for (int i = 0; i < stateTree.getNumChildren(); ++i) {
        auto child = stateTree.getChild(i);
        const auto id = child.getProperty("id").toString();
        if (id == "filterRouting") {
            routing = static_cast<int>(child.getProperty("value", 0));
            hasRouting = true;
        } else if (id == "filter2Mode") {
            f2Mode = static_cast<int>(child.getProperty("value", 0));
            hasF2Mode = true;
        } else if (id == "filter2Cutoff") {
            f2Cut = static_cast<float>(child.getProperty("value", 0.0f));
            f2CutNode = child;
            hasF2Cut = true;
        }
    }

    const bool f2IsHighPass = (f2Mode == 2 || f2Mode == 6);
    if (hasRouting && hasF2Mode && hasF2Cut && routing == 0 && f2IsHighPass && f2Cut >= 13500.0f) {
        f2CutNode.setProperty("value", 120.0f, nullptr);
    }
}

void HyperION16AudioProcessor::sanitizeLoadedPresetState() {
    auto* routingRaw = apvts.getRawParameterValue("filterRouting");
    auto* f2ModeRaw  = apvts.getRawParameterValue("filter2Mode");
    auto* f2CutRaw   = apvts.getRawParameterValue("filter2Cutoff");
    if (routingRaw != nullptr && f2ModeRaw != nullptr && f2CutRaw != nullptr) {
        const int routing = static_cast<int>(routingRaw->load(std::memory_order_relaxed));
        const int f2Mode  = static_cast<int>(f2ModeRaw->load(std::memory_order_relaxed));
        const float f2Cut = f2CutRaw->load(std::memory_order_relaxed);
        const bool f2IsHighPass = (f2Mode == 2 || f2Mode == 6);
        if (routing == 0 && f2IsHighPass && f2Cut >= 13500.0f) {
            if (auto* p = apvts.getParameter("filter2Cutoff"))
                p->setValueNotifyingHost(p->convertTo0to1(120.0f));
        }
    }
}

void HyperION16AudioProcessor::loadFactoryPreset(int index) {
    const int numPresets = presetManager.getFactoryBank().getNumPresets();
    if (numPresets <= 0)
        return;

    const int clamped = std::clamp(index, 0, numPresets - 1);
    if (presetManager.loadFactoryPreset(clamped, apvts)) {
        sanitizeLoadedPresetState();
        currentProgramIndex.store(clamped, std::memory_order_relaxed);
        {
            const juce::SpinLock::ScopedLockType lock(stateStringLock);
            activePresetId   = presetManager.getCurrentPresetId();
            activePresetName = presetManager.getCurrentPresetName();
            activeBankName   = presetManager.getCurrentBankName();
        }
        syncActivePartFromProcessorState(true);
    }
}

bool HyperION16AudioProcessor::loadPresetById(const juce::String& id) {
    if (!presetManager.loadPresetById(id, apvts))
        return false;

    sanitizeLoadedPresetState();

    Redtails::Synth::PresetManager::PresetEntry entry;
    if (presetManager.getCurrentPresetEntry(entry) && entry.isFactory)
        currentProgramIndex.store(entry.factoryIndex, std::memory_order_relaxed);

    {
        const juce::SpinLock::ScopedLockType lock(stateStringLock);
        activePresetId   = presetManager.getCurrentPresetId();
        activePresetName = presetManager.getCurrentPresetName();
        activeBankName   = presetManager.getCurrentBankName();
    }
    syncActivePartFromProcessorState(true);
    return true;
}

bool HyperION16AudioProcessor::stepActivePreset(
    int delta,
    const Redtails::Synth::PresetManager::FilterQuery& filter)
{
    auto effectiveFilter = filter;
    if (effectiveFilter.bankFilter.isEmpty() && !effectiveFilter.favoritesOnly)
        effectiveFilter.bankFilter = presetManager.getCurrentBankName();

    if (!presetManager.stepPreset(delta, effectiveFilter, apvts))
        return false;

    sanitizeLoadedPresetState();

    Redtails::Synth::PresetManager::PresetEntry entry;
    if (presetManager.getCurrentPresetEntry(entry) && entry.isFactory)
        currentProgramIndex.store(entry.factoryIndex, std::memory_order_relaxed);

    {
        const juce::SpinLock::ScopedLockType lock(stateStringLock);
        activePresetId   = presetManager.getCurrentPresetId();
        activePresetName = presetManager.getCurrentPresetName();
        activeBankName   = presetManager.getCurrentBankName();
    }
    syncActivePartFromProcessorState(true);
    return true;
}

Redtails::Synth::PresetManager::ImportReport HyperION16AudioProcessor::importPatchFileToBank(
    const juce::File& file,
    const juce::String& targetBankOverride)
{
    auto report = presetManager.importFileToBank(file, targetBankOverride, apvts);
    if (report.success) {
        {
            const juce::SpinLock::ScopedLockType lock(stateStringLock);
            activePresetId   = presetManager.getCurrentPresetId();
            activePresetName = presetManager.getCurrentPresetName();
            activeBankName   = presetManager.getCurrentBankName();
        }
        syncActivePartFromProcessorState(true);
    }
    return report;
}

Redtails::Synth::PresetManager::ImportReport HyperION16AudioProcessor::batchImportPatchFilesToBank(
    const juce::Array<juce::File>& files,
    const juce::String& targetBankName)
{
    suppressLiveApvtsSync.store(true, std::memory_order_release);
    auto report = presetManager.batchImportFilesToBank(files, targetBankName, apvts);
    suppressLiveApvtsSync.store(false, std::memory_order_release);
    if (report.success) {
        {
            const juce::SpinLock::ScopedLockType lock(stateStringLock);
            activePresetId   = presetManager.getCurrentPresetId();
            activePresetName = presetManager.getCurrentPresetName();
            activeBankName   = presetManager.getCurrentBankName();
        }
        syncActivePartFromProcessorState(true);
    }
    return report;
}

Redtails::Synth::PatchTranslator::TranslationResult HyperION16AudioProcessor::importExternalPatchFile(const juce::File& file) {
    auto report = importPatchFileToBank(file, {});
    Redtails::Synth::PatchTranslator::TranslationResult res;
    res.success        = report.success;
    res.presetName     = report.firstLoadedPresetName;
    res.sourceFormat   = report.targetBank;
    res.message        = report.message;
    res.extractedCount = report.importedPatches;
    return res;
}

bool HyperION16AudioProcessor::saveNativePresetFile(const juce::File& file, const juce::String& presetName) {
    const juce::String effectiveName = presetName.trim().isNotEmpty()
        ? presetName.trim()
        : file.getFileNameWithoutExtension();

    if (Redtails::Synth::PatchTranslator::exportNativeH16(file, effectiveName, apvts)) {
        presetManager.rescanAllBanks();
        {
            const juce::SpinLock::ScopedLockType lock(stateStringLock);
            activePresetName = effectiveName;
            if (file.isAChildOf(presetManager.getPresetsRootDirectory())) {
                activePresetId = file.getFullPathName();
                activeBankName = file.getParentDirectory().getFileName();
            }
        }
        syncActivePartFromProcessorState();
        return true;
    }
    return false;
}

Redtails::Synth::PatchTranslator::BatchResult HyperION16AudioProcessor::batchConvertPatchFiles(
    const juce::Array<juce::File>& files,
    const juce::File& outputDir)
{
    suppressLiveApvtsSync.store(true, std::memory_order_release);
    auto res = Redtails::Synth::PatchTranslator::batchConvertToH16(files, outputDir, apvts);
    suppressLiveApvtsSync.store(false, std::memory_order_release);
    if (outputDir.isAChildOf(presetManager.getPresetsRootDirectory())
        || outputDir == presetManager.getPresetsRootDirectory())
    {
        presetManager.rescanAllBanks();
    }
    return res;
}

Redtails::Synth::RawWavLoader::LoadResult HyperION16AudioProcessor::loadCustomWavFile(const juce::File& file) {
    auto res = Redtails::Synth::RawWavLoader::loadFromFile(file);
    if (res.success && res.wavetable != nullptr) {
        wavetableBank.setUserCustomWavetable(res.wavetable);
        {
            const juce::SpinLock::ScopedLockType lock(stateStringLock);
            lastCustomWavPath = file.getFullPathName();
        }
        if (auto* bankParam = apvts.getParameter("osc1Bank")) {
            const float normVal = bankParam->convertTo0to1(static_cast<float>(Redtails::Synth::SynthBankId::UserCustom));
            bankParam->setValueNotifyingHost(normVal);
        }
    }
    return res;
}

juce::File HyperION16AudioProcessor::getMultiPerformancesDirectory() const {
    auto dir = presetManager.getPresetsRootDirectory().getChildFile("MultiPerformances");
    if (!dir.exists())
        dir.createDirectory();
    return dir;
}

bool HyperION16AudioProcessor::saveMultiPerformanceFile(const juce::File& file, const juce::String& multiName) {
    if (file == juce::File{})
        return false;

    const juce::File targetFile = file.hasFileExtension(".h16m")
        ? file
        : file.withFileExtension(".h16m");

    targetFile.getParentDirectory().createDirectory();

    const juce::String effectiveName = multiName.trim().isNotEmpty()
        ? multiName.trim()
        : targetFile.getFileNameWithoutExtension();

    syncActivePartFromProcessorState();

    auto multiTree = Redtails::Synth::MultiPerformanceSerializer::serializeMultiPerformance(multiEngine, effectiveName);
    multiTree.setProperty("multiName", effectiveName, nullptr);
    multiTree.setProperty("formatVersion", 1, nullptr);
    multiTree.setProperty("activeEditPart", multiEngine.getActiveEditPart(), nullptr);

    // Store global Master FX & Mastering Dynamics parameters alongside the 16 parts
    juce::ValueTree masterFxTree("MasterFXState");
    static constexpr const char* kMasterFxIds[] = {
        "phaserMix", "phaserRate", "phaserDepth", "phaserFeedback",
        "chorusMix", "chorusRate", "chorusDepth",
        "delayMix", "delayTime", "delayFeedback",
        Redtails::Synth::ParamIDs::delayTapeMode,
        Redtails::Synth::ParamIDs::delayFeedback200,
        "reverbMix", "reverbDecay", "reverbSize", "reverbDamp",
        "masterGain", "glueThresh", "glueRatio", "glueMakeup", "limiterCeiling",
        Redtails::Synth::ParamIDs::knobQuantizeMode,
        Redtails::Synth::ParamIDs::delayClockDiv
    };
    for (const char* paramId : kMasterFxIds) {
        if (auto* raw = apvts.getRawParameterValue(paramId))
            masterFxTree.setProperty(paramId, raw->load(std::memory_order_relaxed), nullptr);
    }
    multiTree.appendChild(masterFxTree, nullptr);

    std::unique_ptr<juce::XmlElement> xml(multiTree.createXml());
    if (xml == nullptr)
        return false;

    if (!xml->writeTo(targetFile))
        return false;

    {
        const juce::SpinLock::ScopedLockType lock(stateStringLock);
        activeMultiName = effectiveName;
    }
    return true;
}

bool HyperION16AudioProcessor::loadMultiPerformanceFile(const juce::File& file) {
    if (!file.existsAsFile())
        return false;

    std::unique_ptr<juce::XmlElement> xml(juce::XmlDocument::parse(file));
    if (xml == nullptr)
        return false;

    auto rootTree = juce::ValueTree::fromXml(*xml);
    if (!rootTree.isValid())
        return false;

    juce::ValueTree multiTree = rootTree.hasType("HyperION16MultiPerformance")
        ? rootTree
        : rootTree.getChildWithName("HyperION16MultiPerformance");

    if (!multiTree.isValid())
        return false;

    // Silence any active voices and clear mono note stacks before swapping all 16 parts
    for (auto& ps : partSynths)
        ps.allNotesOff(0, false);
    for (auto& stack : monoNoteStacks)
        stack.clear();
    monoActiveNote.fill(0);

    Redtails::Synth::MultiPerformanceSerializer::deserializeMultiOrMigrateLegacy(multiTree, multiEngine);
    multiEngine.syncAllRoutingToAudio();

    for (int i = 0; i < Redtails::Synth::MultiTimbralEngine::kNumParts; ++i) {
        auto& part = multiEngine.getPart(i);
        if (part.patchState.isValid()) {
            Redtails::Synth::PatchTranslator::migrateStateTree(part.patchState);
            const auto pid   = part.patchState.getProperty("partPatchId").toString();
            const auto pname = part.patchState.getProperty("partPatchName").toString();
            const auto pbank = part.patchState.getProperty("partPatchBank").toString();
            if (pid.isNotEmpty())   part.patchId   = pid;
            if (pname.isNotEmpty()) part.patchName = pname;
            if (pbank.isNotEmpty()) part.patchBank = pbank;
            syncPartParamValuesFromTree(i, part.patchState);
        }
    }

    const int savedEditPart = std::clamp(
        static_cast<int>(multiTree.getProperty("activeEditPart", 0)),
        0, Redtails::Synth::MultiTimbralEngine::kNumParts - 1);
    multiEngine.setActiveEditPart(savedEditPart);

    auto& activePart = multiEngine.getPart(savedEditPart);
    if (activePart.patchState.isValid() && activePart.patchState.getNumChildren() > 0)
        apvts.replaceState(activePart.patchState.createCopy());

    // Restore global Master FX & Mastering Dynamics parameters if stored
    auto masterFxTree = multiTree.getChildWithName("MasterFXState");
    if (masterFxTree.isValid()) {
        for (int i = 0; i < masterFxTree.getNumProperties(); ++i) {
            const auto propName = masterFxTree.getPropertyName(i);
            if (auto* param = apvts.getParameter(propName.toString())) {
                const float val = static_cast<float>(masterFxTree.getProperty(propName));
                param->setValueNotifyingHost(param->convertTo0to1(val));
            }
        }
    }

    syncActivePartParamValuesFromLiveAPVTS(savedEditPart, true);

    const juce::String loadedMultiName = multiTree.getProperty("multiName").toString().trim().isNotEmpty()
        ? multiTree.getProperty("multiName").toString().trim()
        : file.getFileNameWithoutExtension();

    {
        const juce::SpinLock::ScopedLockType lock(stateStringLock);
        activeMultiName  = loadedMultiName;
        activePresetId   = activePart.patchId;
        activePresetName = activePart.patchName;
        activeBankName   = activePart.patchBank;
    }

    return true;
}

void HyperION16AudioProcessor::getStateInformation(juce::MemoryBlock& destData) {
    auto state = apvts.copyState();
    state.setProperty("stateFormatVersion", 3, nullptr);
    {
        const juce::SpinLock::ScopedLockType lock(stateStringLock);
        state.setProperty("customWavPath", lastCustomWavPath, nullptr);
        state.setProperty("activePresetName", activePresetName, nullptr);
        state.setProperty("activePresetId", activePresetId, nullptr);
        state.setProperty("activeBankName", activeBankName, nullptr);
        state.setProperty("activeMultiName", activeMultiName, nullptr);
    }
    state.setProperty("currentProgramIndex", currentProgramIndex.load(std::memory_order_relaxed), nullptr);
    syncActivePartFromProcessorState();
    state.appendChild(Redtails::Synth::MultiPerformanceSerializer::serializeMultiPerformance(multiEngine, activePresetName), nullptr);
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void HyperION16AudioProcessor::setStateInformation(const void* data, int sizeInBytes) {
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(apvts.state.getType())) {
        auto tree = juce::ValueTree::fromXml(*xml);
        Redtails::Synth::PatchTranslator::migrateStateTree(tree);
        const auto savedPath = tree.getProperty("customWavPath").toString();
        if (savedPath.isNotEmpty()) {
            const juce::File f(savedPath);
            if (f.existsAsFile())
                loadCustomWavFile(f);
        }
        const auto savedPreset = tree.getProperty("activePresetName").toString();
        const auto savedId     = tree.getProperty("activePresetId").toString();
        const auto savedBank   = tree.getProperty("activeBankName").toString();
        const auto savedMulti  = tree.getProperty("activeMultiName").toString();
        {
            const juce::SpinLock::ScopedLockType lock(stateStringLock);
            if (savedPreset.isNotEmpty()) activePresetName = savedPreset;
            if (savedId.isNotEmpty())     activePresetId   = savedId;
            if (savedBank.isNotEmpty())   activeBankName   = savedBank;
            if (savedMulti.isNotEmpty())  activeMultiName  = savedMulti;
        }
        currentProgramIndex.store(static_cast<int>(tree.getProperty("currentProgramIndex", 0)), std::memory_order_relaxed);
        auto multiTree = tree.getChildWithName("HyperION16MultiPerformance");
        if (multiTree.isValid()) {
            Redtails::Synth::MultiPerformanceSerializer::deserializeMultiOrMigrateLegacy(multiTree, multiEngine);
            multiEngine.syncAllRoutingToAudio();
            for (int i = 0; i < Redtails::Synth::MultiTimbralEngine::kNumParts; ++i) {
                auto& part = multiEngine.getPart(i);
                if (part.patchState.isValid()) {
                    Redtails::Synth::PatchTranslator::migrateStateTree(part.patchState);
                    const auto pid   = part.patchState.getProperty("partPatchId").toString();
                    const auto pname = part.patchState.getProperty("partPatchName").toString();
                    const auto pbank = part.patchState.getProperty("partPatchBank").toString();
                    if (pid.isNotEmpty())   part.patchId   = pid;
                    if (pname.isNotEmpty()) part.patchName = pname;
                    if (pbank.isNotEmpty()) part.patchBank = pbank;
                    syncPartParamValuesFromTree(i, part.patchState);
                }
            }
            tree.removeChild(multiTree, nullptr);
        }
        apvts.replaceState(tree);
        sanitizeLoadedPresetState();
        syncActivePartParamValuesFromLiveAPVTS(multiEngine.getActiveEditPart(), true);
    }
}

juce::AudioProcessorEditor* HyperION16AudioProcessor::createEditor() {
    return new HyperION16AudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new HyperION16AudioProcessor();
}
