#pragma once
#include <JuceHeader.h>
#include "DSP/FX/ChorusEngine.h"
#include "DSP/FX/DelayEngine.h"
#include "Synth/WavetableBank.h"
#include "Synth/WavetableOscillator.h"
#include "Synth/RawWavLoader.h"
#include "Synth/ZDFFilter.h"
#include "Synth/AnalogDriftEngine.h"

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

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return "Init"; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Raw WAV ingestion API called by the UI file chooser / drag-and-drop
    Redtails::Synth::RawWavLoader::LoadResult loadCustomWavFile(const juce::File& file);
    const Redtails::Synth::WavetableBank& getWavetableBank() const noexcept { return wavetableBank; }
    juce::String getLastLoadedWavPath() const { return lastCustomWavPath; }

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    juce::AudioProcessorValueTreeState apvts;

private:
    Redtails::Synth::WavetableBank wavetableBank;
    Redtails::Synth::AnalogDriftEngine driftEngine;
    juce::Synthesiser synth;
    SingleSuite::FX::ChorusEngine chorusEngine;
    SingleSuite::FX::DelayEngine delayEngine;
    juce::String lastCustomWavPath;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HyperION16AudioProcessor)
};
