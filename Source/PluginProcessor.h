#pragma once
#include <JuceHeader.h>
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

class HyperION16AudioProcessor : public juce::AudioProcessor {
public:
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
    int getNumPrograms() override { return factoryPresets.getNumPresets(); }
    int getCurrentProgram() override { return currentProgramIndex; }
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Raw WAV ingestion API called by the UI file chooser / drag-and-drop
    Redtails::Synth::RawWavLoader::LoadResult loadCustomWavFile(const juce::File& file);
    const Redtails::Synth::WavetableBank& getWavetableBank() const noexcept { return wavetableBank; }
    juce::String getLastLoadedWavPath() const { return lastCustomWavPath; }

    // Factory Preset & External Patch Translation (.h16 / .h2p / .syx / .mid) API
    const Redtails::Synth::FactoryPresetBank& getFactoryPresetBank() const noexcept { return factoryPresets; }
    juce::String getActivePresetName() const { return activePresetName; }
    void loadFactoryPreset(int index);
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

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    juce::AudioProcessorValueTreeState apvts;

private:
    Redtails::Synth::WavetableBank wavetableBank;
    Redtails::Synth::AnalogDriftEngine driftEngine;
    Redtails::Synth::FactoryPresetBank factoryPresets;
    juce::Synthesiser synth;

    SingleSuite::FX::PhaserEngine phaserEngine;
    SingleSuite::FX::ChorusEngine chorusEngine;
    SingleSuite::FX::DelayEngine  delayEngine;
    FDN8Engine                    reverbEngine;
    Redtails::Synth::MasterDynamicsStage masterDynamics;

    juce::String lastCustomWavPath;
    juce::String activePresetName { "TI Cyber HyperSaw" };
    int currentProgramIndex = 0;

    std::atomic<double> hostBpm         { 120.0 };
    std::atomic<float>  modWheelValue   { 0.0f };
    std::atomic<float>  aftertouchValue { 0.0f };
    std::atomic<float>  peakLeft        { 0.0f };
    std::atomic<float>  peakRight       { 0.0f };
    std::atomic<float>  gainReductionDb { 0.0f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HyperION16AudioProcessor)
};