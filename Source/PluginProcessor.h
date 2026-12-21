#pragma once
#include <JuceHeader.h>
#include <array>
#include <atomic>
#include "DSP/FX/PhaserEngine.h"
#include "DSP/FX/ChorusEngine.h"
#include "DSP/FX/DelayEngine.h"
#include "DSP/FX/ReverbEngines.h"
#include "Synth/WavetableBank.h"
#include "Synth/WavetableOscillator.h"
#include "Synth/RawWavLoader.h"
#include "Synth/ZDFFilter.h"
#include "Synth/AnalogDriftEngine.h"
#include "Synth/ModEnvelope.h"
#include "Synth/TempoSyncLFO.h"
#include "Synth/PolyModMatrix.h"
#include "Synth/MasterDynamicsStage.h"
#include "Synth/PatchTranslator.h"
#include "Synth/FactoryPresetBank.h"
#include "Synth/PresetManager.h"
#include "Synth/MultiTimbralEngine.h"
#include "Synth/MultiPerformanceSerializer.h"

class HyperION16AudioProcessor : public juce::AudioProcessor {
public:
    // Sample-rate-aware one-pole DC blocker (~20 Hz HPF) to prevent DC offset pops in rectifier modes
    struct DCBlocker {
        float x1 = 0.0f;
        float y1 = 0.0f;
        float r  = 0.9971f;

        void prepare(double sampleRate) noexcept {
            const double sr = std::max(8000.0, sampleRate);
            r = static_cast<float>(std::clamp(1.0 - (6.28318530718 * 20.0 / sr), 0.90, 0.9995));
            reset();
        }

        void reset() noexcept { x1 = y1 = 0.0f; }

        inline float process(float x) noexcept {
            const float y = x - x1 + r * y1;
            x1 = x;
            y1 = y;
            return y;
        }
    };

    // Lock-free cached atomic parameter pointers (zero string/map lookups on the audio thread)
    struct ParamPointers {
        struct ModSlotPtrs {
            std::atomic<float>* src = nullptr;
            std::atomic<float>* dst = nullptr;
            std::atomic<float>* amt = nullptr;
        };

        std::atomic<float>* osc1Bank      = nullptr;
        std::atomic<float>* osc1Wave      = nullptr;
        std::atomic<float>* wavePos       = nullptr;
        std::atomic<float>* unisonVoices  = nullptr;
        std::atomic<float>* unisonDetune  = nullptr;
        std::atomic<float>* unisonSpread  = nullptr;
        std::atomic<float>* unisonMix     = nullptr;

        std::atomic<float>* osc2Wave      = nullptr;
        std::atomic<float>* osc2Mix       = nullptr;
        std::atomic<float>* osc2Semi      = nullptr;
        std::atomic<float>* osc2Fine      = nullptr;
        std::atomic<float>* osc3Wave      = nullptr;
        std::atomic<float>* osc3Mix       = nullptr;
        std::atomic<float>* osc3Semi      = nullptr;
        std::atomic<float>* osc3Fine      = nullptr;

        std::atomic<float>* subMix        = nullptr;
        std::atomic<float>* subShape      = nullptr;
        std::atomic<float>* noiseLevel    = nullptr;
        std::atomic<float>* noiseColor    = nullptr;
        std::atomic<float>* ringModMix    = nullptr;

        std::atomic<float>* filter1Model  = nullptr;
        std::atomic<float>* filterRouting = nullptr;
        std::atomic<float>* filter1Cutoff = nullptr;
        std::atomic<float>* filter1Res    = nullptr;
        std::atomic<float>* filter1EnvAmt = nullptr;
        std::atomic<float>* filter1Drive  = nullptr;
        std::atomic<float>* semMorph      = nullptr;
        std::atomic<float>* keyTrack      = nullptr;

        std::atomic<float>* filter2Mode   = nullptr;
        std::atomic<float>* filter2Cutoff = nullptr;
        std::atomic<float>* filter2Res    = nullptr;
        std::atomic<float>* f2EnvAmt      = nullptr;
        std::atomic<float>* f2Spread      = nullptr;

        std::atomic<float>* vintageDrift  = nullptr;
        std::atomic<float>* voiceSpread   = nullptr;

        std::atomic<float>* env1A = nullptr; std::atomic<float>* env1D = nullptr;
        std::atomic<float>* env1S = nullptr; std::atomic<float>* env1R = nullptr;
        std::atomic<float>* env2A = nullptr; std::atomic<float>* env2D = nullptr;
        std::atomic<float>* env2S = nullptr; std::atomic<float>* env2R = nullptr;
        std::atomic<float>* env3A = nullptr; std::atomic<float>* env3D = nullptr;
        std::atomic<float>* env3S = nullptr; std::atomic<float>* env3R = nullptr;

        std::atomic<float>* lfo1Wave = nullptr; std::atomic<float>* lfo1Sync = nullptr;
        std::atomic<float>* lfo1Rate = nullptr; std::atomic<float>* lfo1Div  = nullptr;
        std::atomic<float>* lfo1Retrig = nullptr;

        std::atomic<float>* lfo2Wave = nullptr; std::atomic<float>* lfo2Sync = nullptr;
        std::atomic<float>* lfo2Rate = nullptr; std::atomic<float>* lfo2Div  = nullptr;
        std::atomic<float>* lfo2Retrig = nullptr;

        std::atomic<float>* lfo3Wave = nullptr; std::atomic<float>* lfo3Sync = nullptr;
        std::atomic<float>* lfo3Rate = nullptr; std::atomic<float>* lfo3Div  = nullptr;
        std::atomic<float>* lfo3Retrig = nullptr;

        std::atomic<float>* xmodOsc3Pitch = nullptr;
        std::atomic<float>* xmodOsc3Wave  = nullptr;
        std::atomic<float>* xmodOsc3Filt  = nullptr;
        std::atomic<float>* xmodEnv2Pitch = nullptr;

        std::atomic<float>* animate1 = nullptr;
        std::atomic<float>* animate2 = nullptr;

        std::array<ModSlotPtrs, Redtails::Synth::ModMatrixEngine::kNumSlots> modSlots{};

        std::atomic<float>* phaserMix      = nullptr;
        std::atomic<float>* phaserRate     = nullptr;
        std::atomic<float>* phaserDepth    = nullptr;
        std::atomic<float>* phaserFeedback = nullptr;

        std::atomic<float>* chorusMix   = nullptr;
        std::atomic<float>* chorusRate  = nullptr;
        std::atomic<float>* chorusDepth = nullptr;

        std::atomic<float>* delayMix           = nullptr;
        std::atomic<float>* delayTime          = nullptr;
        std::atomic<float>* delayFeedback      = nullptr;
        std::atomic<float>* delayTapeMode      = nullptr;
        std::atomic<float>* delayFeedback200   = nullptr;
        std::atomic<float>* knobQuantizeMode   = nullptr;

        // Virus TI2 Full Import Parity (DSP-wired)
        std::atomic<float>* eqLowGain           = nullptr;
        std::atomic<float>* eqLowFreq           = nullptr;
        std::atomic<float>* eqMidGain           = nullptr;
        std::atomic<float>* eqMidFreq           = nullptr;
        std::atomic<float>* eqMidQ              = nullptr;
        std::atomic<float>* eqHighGain          = nullptr;
        std::atomic<float>* eqHighFreq          = nullptr;
        std::atomic<float>* analogBoost         = nullptr;
        std::atomic<float>* analogBoostTune     = nullptr;
        std::atomic<float>* characterMode       = nullptr;
        std::atomic<float>* distortionType      = nullptr;
        std::atomic<float>* distortionIntensity = nullptr;
        std::atomic<float>* delayClockDiv       = nullptr;
        std::atomic<float>* portamentoTime      = nullptr;
        std::atomic<float>* monoMode            = nullptr;
        std::atomic<float>* oscSync             = nullptr;
        std::atomic<float>* osc1Semi            = nullptr;
        std::atomic<float>* osc1Fine            = nullptr;
        std::atomic<float>* pitchBendUp         = nullptr;
        std::atomic<float>* pitchBendDown       = nullptr;
        std::atomic<float>* env4A               = nullptr;
        std::atomic<float>* env4D               = nullptr;
        std::atomic<float>* env4S               = nullptr;
        std::atomic<float>* env4R               = nullptr;
        std::atomic<float>* arpMode             = nullptr;
        std::atomic<float>* arpModeExtended     = nullptr;
        std::atomic<float>* arpRate             = nullptr;
        std::atomic<float>* arpOctaves          = nullptr;
        std::atomic<float>* arpSwing            = nullptr;
        std::atomic<float>* arpNoteLength       = nullptr;
        std::atomic<float>* arpHold             = nullptr;

        // Phase 4 TI2 Parity Cached Pointers
        std::atomic<float>* osc3Mode           = nullptr;
        std::atomic<float>* oscBalance         = nullptr;
        std::atomic<float>* oscFmMode          = nullptr;
        std::atomic<float>* oscFmAmount        = nullptr;
        std::atomic<float>* oscPhaseInit       = nullptr;
        std::atomic<float>* oscPunch           = nullptr;
        std::atomic<float>* wtInterpolation    = nullptr;
        std::atomic<float>* wtFormantShift     = nullptr;
        std::atomic<float>* hypersawEnable     = nullptr;
        std::atomic<float>* hypersawDensity    = nullptr;
        std::atomic<float>* hypersawDetune     = nullptr;
        std::atomic<float>* hypersawSubMix     = nullptr;
        std::atomic<float>* hypersawSync       = nullptr;
        std::atomic<float>* ampSustainSlope    = nullptr;
        std::atomic<float>* fltSustainSlope    = nullptr;
        std::atomic<float>* lfo1Mode           = nullptr;
        std::atomic<float>* lfo1Contour        = nullptr;
        std::atomic<float>* lfo1Keyfollow      = nullptr;
        std::atomic<float>* lfo2Mode           = nullptr;
        std::atomic<float>* lfo2Contour        = nullptr;
        std::atomic<float>* lfo2Keyfollow      = nullptr;
        std::atomic<float>* fltKeyBaseNote     = nullptr;
        std::atomic<float>* fltCascadeMode     = nullptr;
        std::atomic<float>* fltCascadeOverload = nullptr;
        std::atomic<float>* satLoFiMode        = nullptr;
        std::atomic<float>* satLoFiAmount      = nullptr;

        std::atomic<float>* reverbMix   = nullptr;
        std::atomic<float>* reverbDecay = nullptr;
        std::atomic<float>* reverbSize  = nullptr;
        std::atomic<float>* reverbDamp  = nullptr;

        std::atomic<float>* masterGain     = nullptr;
        std::atomic<float>* glueThresh     = nullptr;
        std::atomic<float>* glueRatio      = nullptr;
        std::atomic<float>* glueMakeup     = nullptr;
        std::atomic<float>* limiterCeiling = nullptr;
    };

    // Lock-free per-part voice parameter snapshot (enables simultaneous 16-part rendering)
    struct PartParamValues {
        struct ModSlotVals {
            std::atomic<float> src { 0.0f };
            std::atomic<float> dst { 0.0f };
            std::atomic<float> amt { 0.0f };
        };

        std::atomic<float> osc1Bank      { 0.0f };
        std::atomic<float> osc1Wave      { 0.0f };
        std::atomic<float> wavePos       { 0.25f };
        std::atomic<float> unisonVoices  { 3.0f };
        std::atomic<float> unisonDetune  { 0.26f };
        std::atomic<float> unisonSpread  { 0.85f };
        std::atomic<float> unisonMix     { 0.75f };

        std::atomic<float> osc2Wave      { 0.0f };
        std::atomic<float> osc2Mix       { 0.35f };
        std::atomic<float> osc2Semi      { -12.0f };
        std::atomic<float> osc2Fine      { 14.0f };
        std::atomic<float> osc3Wave      { 2.0f };
        std::atomic<float> osc3Mix       { 0.20f };
        std::atomic<float> osc3Semi      { 7.0f };
        std::atomic<float> osc3Fine      { -8.0f };

        std::atomic<float> subMix        { 0.25f };
        std::atomic<float> subShape      { 0.0f };
        std::atomic<float> noiseLevel    { 0.05f };
        std::atomic<float> noiseColor    { 0.55f };
        std::atomic<float> ringModMix    { 0.0f };

        std::atomic<float> filter1Model  { 0.0f };
        std::atomic<float> filterRouting { 0.0f };
        std::atomic<float> filter1Cutoff { 3200.0f };
        std::atomic<float> filter1Res    { 0.22f };
        std::atomic<float> filter1EnvAmt { 0.35f };
        std::atomic<float> filter1Drive  { 0.20f };
        std::atomic<float> semMorph      { 0.0f };
        std::atomic<float> keyTrack      { 0.50f };

        std::atomic<float> filter2Mode   { 0.0f };
        std::atomic<float> filter2Cutoff { 14000.0f };
        std::atomic<float> filter2Res    { 0.12f };
        std::atomic<float> f2EnvAmt      { 0.15f };
        std::atomic<float> f2Spread      { 0.30f };

        std::atomic<float> vintageDrift  { 0.30f };
        std::atomic<float> voiceSpread   { 0.45f };

        std::atomic<float> env1A { 0.008f }, env1D { 0.320f }, env1S { 0.78f }, env1R { 0.400f };
        std::atomic<float> env2A { 0.012f }, env2D { 0.450f }, env2S { 0.35f }, env2R { 0.420f };
        std::atomic<float> env3A { 0.160f }, env3D { 0.600f }, env3S { 0.50f }, env3R { 0.500f };
        std::atomic<float> env4A { 0.010f }, env4D { 0.400f }, env4S { 0.50f }, env4R { 0.400f };
        std::atomic<float> portamentoTime { 0.0f };
        std::atomic<float> monoMode       { 0.0f };
        std::atomic<float> oscSync        { 0.0f };
        std::atomic<float> osc1Semi       { 0.0f };
        std::atomic<float> osc1Fine       { 0.0f };
        std::atomic<float> pitchBendUp    { 2.0f };
        std::atomic<float> pitchBendDown  { 2.0f };
        std::atomic<float> arpMode        { 0.0f };
        std::atomic<float> arpModeExtended{ 0.0f };
        std::atomic<float> arpRate        { 4.0f };
        std::atomic<float> arpOctaves     { 1.0f };
        std::atomic<float> arpSwing       { 0.0f };
        std::atomic<float> arpNoteLength  { 0.50f };
        std::atomic<float> arpHold        { 0.0f };

        std::atomic<float> lfo1Wave { 1.0f }, lfo1Sync { 0.0f }, lfo1Rate { 1.80f }, lfo1Div { 7.0f }, lfo1Retrig { 1.0f };
        std::atomic<float> lfo2Wave { 0.0f }, lfo2Sync { 1.0f }, lfo2Rate { 0.50f }, lfo2Div { 4.0f }, lfo2Retrig { 0.0f };
        std::atomic<float> lfo3Wave { 6.0f }, lfo3Sync { 0.0f }, lfo3Rate { 0.35f }, lfo3Div { 2.0f }, lfo3Retrig { 0.0f };

        std::atomic<float> xmodOsc3Pitch { 0.0f };
        std::atomic<float> xmodOsc3Wave  { 0.0f };
        std::atomic<float> xmodOsc3Filt  { 0.0f };
        std::atomic<float> xmodEnv2Pitch { 0.0f };

        std::atomic<float> animate1 { 0.0f };
        std::atomic<float> animate2 { 0.0f };

        std::array<ModSlotVals, Redtails::Synth::ModMatrixEngine::kNumSlots> modSlots {};

        // Phase 4 TI2 Parity Parameters
        std::atomic<float> osc3Mode           { 0.0f };
        std::atomic<float> oscBalance         { 0.0f };
        std::atomic<float> oscFmMode          { 0.0f };
        std::atomic<float> oscFmAmount        { 0.0f };
        std::atomic<float> oscPhaseInit       { 0.0f };
        std::atomic<float> oscPunch           { 0.0f };
        std::atomic<float> wtInterpolation    { 1.0f };
        std::atomic<float> wtFormantShift     { 0.0f };
        std::atomic<float> hypersawEnable     { 0.0f };
        std::atomic<float> hypersawDensity    { 5.0f };
        std::atomic<float> hypersawDetune     { 0.35f };
        std::atomic<float> hypersawSubMix     { 0.0f };
        std::atomic<float> hypersawSync       { 0.0f };
        std::atomic<float> ampSustainSlope    { 0.0f };
        std::atomic<float> fltSustainSlope    { 0.0f };
        std::atomic<float> lfo1Mode           { 0.0f };
        std::atomic<float> lfo1Contour        { 0.0f };
        std::atomic<float> lfo1Keyfollow      { 0.0f };
        std::atomic<float> lfo2Mode           { 0.0f };
        std::atomic<float> lfo2Contour        { 0.0f };
        std::atomic<float> lfo2Keyfollow      { 0.0f };
        std::atomic<float> fltKeyBaseNote     { 60.0f };
        std::atomic<float> fltCascadeMode     { 0.0f };
        std::atomic<float> fltCascadeOverload { 0.0f };
        std::atomic<float> satLoFiMode        { 0.0f };
        std::atomic<float> satLoFiAmount      { 0.0f };
    };

    HyperION16AudioProcessor();
    ~HyperION16AudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 4.0; }

    // DAW Host Program / Factory Preset Interface
    int getNumPrograms() override { return presetManager.getFactoryBank().getNumPresets(); }
    int getCurrentProgram() override { return currentProgramIndex.load(std::memory_order_relaxed); }
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // 16-Part Multi-Timbral Engine & Part Switching API
    Redtails::Synth::MultiTimbralEngine& getMultiEngine() noexcept { return multiEngine; }
    const Redtails::Synth::MultiTimbralEngine& getMultiEngine() const noexcept { return multiEngine; }
    void selectActiveEditPart(int newPartIndex);
    bool loadPresetForPart(int partIndex, const juce::String& presetId);

    // .h16m Multi Performance Save / Load API
    juce::File getMultiPerformancesDirectory() const;
    bool saveMultiPerformanceFile(const juce::File& file, const juce::String& multiName = {});
    bool loadMultiPerformanceFile(const juce::File& file);
    juce::String getActiveMultiName() const {
        const juce::SpinLock::ScopedLockType lock(stateStringLock);
        return activeMultiName;
    }

    // Raw WAV ingestion API called by the UI file chooser / drag-and-drop
    Redtails::Synth::RawWavLoader::LoadResult loadCustomWavFile(const juce::File& file);
    const Redtails::Synth::WavetableBank& getWavetableBank() const noexcept { return wavetableBank; }
    juce::String getLastLoadedWavPath() const {
        const juce::SpinLock::ScopedLockType lock(stateStringLock);
        return lastCustomWavPath;
    }

    // Preset Manager, Bank & External Patch Translation (.h16 / .h2p / .syx / .mid) API
    Redtails::Synth::PresetManager& getPresetManager() noexcept { return presetManager; }
    const Redtails::Synth::PresetManager& getPresetManager() const noexcept { return presetManager; }
    const Redtails::Synth::FactoryPresetBank& getFactoryPresetBank() const noexcept { return presetManager.getFactoryBank(); }

    juce::String getActivePresetName() const {
        const juce::SpinLock::ScopedLockType lock(stateStringLock);
        return activePresetName;
    }
    juce::String getActivePresetId() const {
        const juce::SpinLock::ScopedLockType lock(stateStringLock);
        return activePresetId;
    }
    juce::String getActiveBankName() const {
        const juce::SpinLock::ScopedLockType lock(stateStringLock);
        return activeBankName;
    }

    void loadFactoryPreset(int index);
    bool loadPresetById(const juce::String& id);
    bool stepActivePreset(int delta, const Redtails::Synth::PresetManager::FilterQuery& filter = {});

    Redtails::Synth::PresetManager::ImportReport importPatchFileToBank(
        const juce::File& file, const juce::String& targetBankOverride = {});
    Redtails::Synth::PresetManager::ImportReport batchImportPatchFilesToBank(
        const juce::Array<juce::File>& files, const juce::String& targetBankName = {});

    // Legacy compatibility wrappers (routed through PresetManager)
    Redtails::Synth::PatchTranslator::TranslationResult importExternalPatchFile(const juce::File& file);
    bool saveNativePresetFile(const juce::File& file, const juce::String& presetName);
    Redtails::Synth::PatchTranslator::BatchResult batchConvertPatchFiles(
        const juce::Array<juce::File>& files, const juce::File& outputDir);

    // Real-time host, MIDI & output metering telemetry
    double getCurrentHostBpm()   const noexcept { return hostBpm.load(std::memory_order_relaxed); }
    float  getModWheelValue()    const noexcept { return modWheelValue.load(std::memory_order_relaxed); }
    float  getAftertouchValue()  const noexcept { return aftertouchValue.load(std::memory_order_relaxed); }
    float  getOutputPeakLeft()   const noexcept { return peakLeft.load(std::memory_order_relaxed); }
    float  getOutputPeakRight()  const noexcept { return peakRight.load(std::memory_order_relaxed); }
    float  getGainReductionDb()  const noexcept { return gainReductionDb.load(std::memory_order_relaxed); }

    // Lock-free voice modulator telemetry for post-bus Master FX modulation (LFO 1-3 & Env 1-4)
    void publishVoiceModTelemetry(int partIdx, float env1, float env2, float env3, float env4,
                                  float lfo1, float lfo2, float lfo3) const noexcept
    {
        if (partIdx == multiEngine.getActiveEditPart()) {
            lastVoiceEnv1.store(env1, std::memory_order_relaxed);
            lastVoiceEnv2.store(env2, std::memory_order_relaxed);
            lastVoiceEnv3.store(env3, std::memory_order_relaxed);
            lastVoiceEnv4.store(env4, std::memory_order_relaxed);
            lastVoiceLfo1.store(lfo1, std::memory_order_relaxed);
            lastVoiceLfo2.store(lfo2, std::memory_order_relaxed);
            lastVoiceLfo3.store(lfo3, std::memory_order_relaxed);
        }
    }

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    juce::AudioProcessorValueTreeState apvts;

private:
    void cacheParameterPointers();
    void processBlockChunk(juce::AudioBuffer<float>&, juce::MidiBuffer&);
    void sanitizeLoadedPresetState();
    void sanitizePatchTree(juce::ValueTree& stateTree);
    void syncActivePartFromProcessorState(bool forceArp = false);
    void syncPartParamValuesFromTree(int partIndex, const juce::ValueTree& stateTree);
    void syncActivePartParamValuesFromLiveAPVTS(int activePartIdx, bool forceArp = false) noexcept;

    ParamPointers cachedParams;
    std::array<PartParamValues, Redtails::Synth::MultiTimbralEngine::kNumParts> partParamValues;

    Redtails::Synth::WavetableBank wavetableBank;
    std::array<Redtails::Synth::AnalogDriftEngine, Redtails::Synth::MultiTimbralEngine::kNumParts> driftEngines;
    Redtails::Synth::PresetManager presetManager;
    Redtails::Synth::MultiTimbralEngine multiEngine;
    std::array<juce::Synthesiser, Redtails::Synth::MultiTimbralEngine::kNumParts> partSynths;

    SingleSuite::FX::PhaserEngine phaserEngine;
    SingleSuite::FX::ChorusEngine chorusEngine;
    SingleSuite::FX::DelayEngine  delayEngine;
    FDN8Engine                    reverbEngine;
    Redtails::Synth::MasterDynamicsStage masterDynamics;

    // Zero-allocation fixed-capacity monophonic / legato held-note stack (audio-thread safe)
    struct FixedNoteStack {
        std::array<int, 128> notes {};
        int count = 0;

        void clear() noexcept { count = 0; }

        void erase(int note) noexcept {
            int write = 0;
            for (int i = 0; i < count; ++i) {
                if (notes[static_cast<size_t>(i)] != note)
                    notes[static_cast<size_t>(write++)] = notes[static_cast<size_t>(i)];
            }
            count = write;
        }

        void push(int note) noexcept {
            erase(note);
            if (count < 128)
                notes[static_cast<size_t>(count++)] = note;
        }

        bool empty() const noexcept { return count == 0; }
        int back() const noexcept { return (count > 0) ? notes[static_cast<size_t>(count - 1)] : 0; }
    };

    // Zero-allocation stereo RBJ 3-Band EQ + Analog Boost + Character stage (no audio-thread heap allocations)
    struct MasterEQCharacterStage {
        struct BiquadStereo {
            float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;
            float z1L = 0.0f, z2L = 0.0f, z1R = 0.0f, z2R = 0.0f;

            void reset() noexcept { z1L = z2L = z1R = z2R = 0.0f; }

            inline void processSample(float& l, float& r) noexcept {
                const float outL = b0 * l + z1L;
                z1L = b1 * l - a1 * outL + z2L;
                z2L = b2 * l - a2 * outL;
                l = outL;

                const float outR = b0 * r + z1R;
                z1R = b1 * r - a1 * outR + z2R;
                z2R = b2 * r - a2 * outR;
                r = outR;
            }

            void setLowShelf(double sr, float freqHz, float q, float gainDb) noexcept {
                const double f  = std::clamp(static_cast<double>(freqHz), 20.0, sr * 0.45);
                const double A  = std::pow(10.0, static_cast<double>(gainDb) / 40.0);
                const double w0 = 6.28318530717958647692 * f / sr;
                const double cw = std::cos(w0);
                const double sw = std::sin(w0);
                const double alpha = sw / (2.0 * std::max(0.1, static_cast<double>(q)));
                const double twoSqrtAAlpha = 2.0 * std::sqrt(A) * alpha;

                const double rawB0 = A * ((A + 1.0) - (A - 1.0) * cw + twoSqrtAAlpha);
                const double rawB1 = 2.0 * A * ((A - 1.0) - (A + 1.0) * cw);
                const double rawB2 = A * ((A + 1.0) - (A - 1.0) * cw - twoSqrtAAlpha);
                const double rawA0 = (A + 1.0) + (A - 1.0) * cw + twoSqrtAAlpha;
                const double rawA1 = -2.0 * ((A - 1.0) + (A + 1.0) * cw);
                const double rawA2 = (A + 1.0) + (A - 1.0) * cw - twoSqrtAAlpha;
                const double invA0 = 1.0 / rawA0;
                b0 = static_cast<float>(rawB0 * invA0);
                b1 = static_cast<float>(rawB1 * invA0);
                b2 = static_cast<float>(rawB2 * invA0);
                a1 = static_cast<float>(rawA1 * invA0);
                a2 = static_cast<float>(rawA2 * invA0);
            }

            void setPeak(double sr, float freqHz, float q, float gainDb) noexcept {
                const double f  = std::clamp(static_cast<double>(freqHz), 20.0, sr * 0.45);
                const double A  = std::pow(10.0, static_cast<double>(gainDb) / 40.0);
                const double w0 = 6.28318530717958647692 * f / sr;
                const double cw = std::cos(w0);
                const double sw = std::sin(w0);
                const double alpha = sw / (2.0 * std::max(0.1, static_cast<double>(q)));

                const double rawB0 = 1.0 + alpha * A;
                const double rawB1 = -2.0 * cw;
                const double rawB2 = 1.0 - alpha * A;
                const double rawA0 = 1.0 + alpha / A;
                const double rawA1 = -2.0 * cw;
                const double rawA2 = 1.0 - alpha / A;
                const double invA0 = 1.0 / rawA0;
                b0 = static_cast<float>(rawB0 * invA0);
                b1 = static_cast<float>(rawB1 * invA0);
                b2 = static_cast<float>(rawB2 * invA0);
                a1 = static_cast<float>(rawA1 * invA0);
                a2 = static_cast<float>(rawA2 * invA0);
            }

            void setHighShelf(double sr, float freqHz, float q, float gainDb) noexcept {
                const double f  = std::clamp(static_cast<double>(freqHz), 20.0, sr * 0.45);
                const double A  = std::pow(10.0, static_cast<double>(gainDb) / 40.0);
                const double w0 = 6.28318530717958647692 * f / sr;
                const double cw = std::cos(w0);
                const double sw = std::sin(w0);
                const double alpha = sw / (2.0 * std::max(0.1, static_cast<double>(q)));
                const double twoSqrtAAlpha = 2.0 * std::sqrt(A) * alpha;

                const double rawB0 = A * ((A + 1.0) + (A - 1.0) * cw + twoSqrtAAlpha);
                const double rawB1 = -2.0 * A * ((A - 1.0) + (A + 1.0) * cw);
                const double rawB2 = A * ((A + 1.0) + (A - 1.0) * cw - twoSqrtAAlpha);
                const double rawA0 = (A + 1.0) - (A - 1.0) * cw + twoSqrtAAlpha;
                const double rawA1 = 2.0 * ((A - 1.0) - (A + 1.0) * cw);
                const double rawA2 = (A + 1.0) - (A - 1.0) * cw - twoSqrtAAlpha;
                const double invA0 = 1.0 / rawA0;
                b0 = static_cast<float>(rawB0 * invA0);
                b1 = static_cast<float>(rawB1 * invA0);
                b2 = static_cast<float>(rawB2 * invA0);
                a1 = static_cast<float>(rawA1 * invA0);
                a2 = static_cast<float>(rawA2 * invA0);
            }
        };

        double sampleRate = 44100.0;
        BiquadStereo eqLow, eqMid, eqHigh, analogBoost, charLow, charHigh;

        float lastLG = -999.0f, lastLF = -999.0f;
        float lastMG = -999.0f, lastMF = -999.0f, lastMQ = -999.0f;
        float lastHG = -999.0f, lastHF = -999.0f;
        float lastBoost = -999.0f, lastBoostTune = -999.0f;
        int   lastCharMode = -1;

        void prepare(double sr) noexcept {
            sampleRate = (sr > 1000.0) ? sr : 44100.0;
            eqLow.reset(); eqMid.reset(); eqHigh.reset();
            analogBoost.reset(); charLow.reset(); charHigh.reset();
            lastLG = lastLF = lastMG = lastMF = lastMQ = lastHG = lastHF = -999.0f;
            lastBoost = lastBoostTune = -999.0f;
            lastCharMode = -1;
        }

        void processBlock(juce::AudioBuffer<float>& bus,
                          float eqLG, float eqLFNorm,
                          float eqMG, float eqMFNorm, float eqMQNorm,
                          float eqHG, float eqHFNorm,
                          float aBoost, float aBoostTune,
                          int charMode) noexcept
        {
            const int numSamples = bus.getNumSamples();
            if (bus.getNumChannels() < 2 || numSamples <= 0)
                return;

            const bool useLow  = std::abs(eqLG) > 0.05f;
            const bool useMid  = std::abs(eqMG) > 0.05f;
            const bool useHigh = std::abs(eqHG) > 0.05f;
            const bool useBoost = (aBoost > 0.005f);
            const bool useChar  = (charMode > 0);

            if (!useLow && !useMid && !useHigh && !useBoost && !useChar)
                return;

            if (useLow) {
                const float lf = 40.0f + eqLFNorm * 360.0f;
                if (std::abs(eqLG - lastLG) > 1.0e-4f || std::abs(lf - lastLF) > 0.1f) {
                    eqLow.setLowShelf(sampleRate, lf, 0.707f, eqLG);
                    lastLG = eqLG;
                    lastLF = lf;
                }
            }
            if (useMid) {
                const float mf = 200.0f + eqMFNorm * 5800.0f;
                const float mq = 0.4f + eqMQNorm * 4.0f;
                if (std::abs(eqMG - lastMG) > 1.0e-4f || std::abs(mf - lastMF) > 0.1f || std::abs(mq - lastMQ) > 1.0e-4f) {
                    eqMid.setPeak(sampleRate, mf, mq, eqMG);
                    lastMG = eqMG;
                    lastMF = mf;
                    lastMQ = mq;
                }
            }
            if (useHigh) {
                const float hf = 2000.0f + eqHFNorm * 12000.0f;
                if (std::abs(eqHG - lastHG) > 1.0e-4f || std::abs(hf - lastHF) > 0.1f) {
                    eqHigh.setHighShelf(sampleRate, hf, 0.707f, eqHG);
                    lastHG = eqHG;
                    lastHF = hf;
                }
            }
            if (useBoost) {
                const float boostFreq = 55.0f + aBoostTune * 240.0f;
                if (std::abs(aBoost - lastBoost) > 1.0e-4f || std::abs(boostFreq - lastBoostTune) > 0.1f) {
                    analogBoost.setLowShelf(sampleRate, boostFreq, 0.85f, aBoost * 9.0f);
                    lastBoost = aBoost;
                    lastBoostTune = boostFreq;
                }
            }

            float charDrive = 1.0f;
            if (useChar) {
                if (charMode != lastCharMode) {
                    switch (charMode) {
                        case 1: // Analog Boost / Warm
                            charLow.setLowShelf(sampleRate, 110.0f, 0.75f, 2.5f);
                            charHigh.setHighShelf(sampleRate, 8000.0f, 0.707f, 0.5f);
                            break;
                        case 2: // Vintage 1
                            charLow.setLowShelf(sampleRate, 140.0f, 0.75f, 2.0f);
                            charHigh.setHighShelf(sampleRate, 6500.0f, 0.707f, -2.0f);
                            break;
                        case 3: // Vintage 2
                            charLow.setLowShelf(sampleRate, 180.0f, 0.80f, 3.0f);
                            charHigh.setHighShelf(sampleRate, 4800.0f, 0.707f, -3.5f);
                            break;
                        case 4: // Vintage 3
                            charLow.setLowShelf(sampleRate, 100.0f, 0.85f, 4.0f);
                            charHigh.setHighShelf(sampleRate, 3500.0f, 0.707f, -5.0f);
                            break;
                        default: // Pad Opener / Air
                            charLow.setLowShelf(sampleRate, 160.0f, 0.707f, -1.5f);
                            charHigh.setHighShelf(sampleRate, 8000.0f, 0.707f, 3.5f);
                            break;
                    }
                    lastCharMode = charMode;
                }
                if (charMode == 1)      charDrive = 1.12f;
                else if (charMode == 2) charDrive = 1.18f;
                else if (charMode == 3) charDrive = 1.28f;
                else if (charMode == 4) charDrive = 1.40f;
            }

            const float boostDrive = 1.0f + aBoost * 0.35f;
            float* chL = bus.getWritePointer(0);
            float* chR = bus.getWritePointer(1);
            for (int i = 0; i < numSamples; ++i) {
                float l = chL[i];
                float r = chR[i];
                if (useLow)  eqLow.processSample(l, r);
                if (useMid)  eqMid.processSample(l, r);
                if (useHigh) eqHigh.processSample(l, r);
                if (useBoost) {
                    analogBoost.processSample(l, r);
                    l = std::tanh(l * boostDrive);
                    r = std::tanh(r * boostDrive);
                }
                if (useChar) {
                    charLow.processSample(l, r);
                    charHigh.processSample(l, r);
                    if (charDrive > 1.01f) {
                        l = std::tanh(l * charDrive);
                        r = std::tanh(r * charDrive);
                    }
                }
                chL[i] = l;
                chR[i] = r;
            }
        }
    };

    MasterEQCharacterStage masterEqCharacter;
    double currentSampleRate = 44100.0;
    float distHoldL = 0.0f, distHoldR = 0.0f;
    int   distHoldCounter = 0;
    DCBlocker distDcL, distDcR;
    int   reverbSendTailSamples = 0;

    // Phase 2: Per-part monophonic / legato held-note stacks (zero audio-thread allocations)
    std::array<FixedNoteStack, Redtails::Synth::MultiTimbralEngine::kNumParts> monoNoteStacks;
    std::array<int, Redtails::Synth::MultiTimbralEngine::kNumParts> monoActiveNote {};
    juce::MidiBuffer monoMidiScratch;
    juce::MidiBuffer midiChunkScratch;
    juce::AudioBuffer<float> chunkAudioScratch;
    int preparedBlockSize = 512;

    struct AppliedArpParameters {
        std::atomic<int> mode { -1 };
        std::atomic<int> rate { -1 };
        std::atomic<int> octaveRange { -1 };
        std::atomic<float> swing { -1.0f };
        std::atomic<float> gate { -1.0f };
        std::atomic<float> hold { -1.0f };
    };
    std::array<AppliedArpParameters, Redtails::Synth::MultiTimbralEngine::kNumParts> lastAppliedArpParameters;

    bool phaserWasActive = false;
    bool chorusWasActive = false;
    bool delayWasActive  = false;
    bool reverbWasActive = false;

    mutable juce::SpinLock stateStringLock;
    juce::String lastCustomWavPath;
    juce::String activePresetName { "TI Cyber HyperSaw" };
    juce::String activePresetId   { "factory::0" };
    juce::String activeBankName   { "Factory" };
    juce::String activeMultiName  { "Init Multi" };
    std::atomic<int> currentProgramIndex { 0 };
    std::atomic<double> lastStateRestoreTimeMs { -10000.0 };

    std::atomic<double> hostBpm         { 120.0 };
    std::atomic<float>  modWheelValue   { 0.0f };
    std::atomic<float>  aftertouchValue { 0.0f };
    std::atomic<float>  peakLeft        { 0.0f };
    std::atomic<float>  peakRight       { 0.0f };
    std::atomic<float>  gainReductionDb { 0.0f };

    // Voice-to-Master-FX modulation telemetry & idle LFO fallback
    mutable std::atomic<float> lastVoiceEnv1 { 0.0f };
    mutable std::atomic<float> lastVoiceEnv2 { 0.0f };
    mutable std::atomic<float> lastVoiceEnv3 { 0.0f };
    mutable std::atomic<float> lastVoiceEnv4 { 0.0f };
    mutable std::atomic<float> lastVoiceLfo1 { 0.0f };
    mutable std::atomic<float> lastVoiceLfo2 { 0.0f };
    mutable std::atomic<float> lastVoiceLfo3 { 0.0f };
    Redtails::Synth::TempoSyncLFO masterFxLfo1;
    Redtails::Synth::TempoSyncLFO masterFxLfo2;
    Redtails::Synth::TempoSyncLFO masterFxLfo3;

    // Prevents audio-thread APVTS sync from reading temporary staging states during background/batch loads
    std::atomic<bool> suppressLiveApvtsSync { false };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HyperION16AudioProcessor)
};
