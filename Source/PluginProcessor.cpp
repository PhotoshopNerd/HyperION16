#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace {
struct HyperION16Sound : public juce::SynthesiserSound {
    bool appliesToNote(int) override { return true; }
    bool appliesToChannel(int) override { return true; }
};

class HyperION16Voice : public juce::SynthesiserVoice {
public:
    HyperION16Voice(const Redtails::Synth::WavetableBank& bankRef,
                           juce::AudioProcessorValueTreeState& stateRef)
        : bank(bankRef), apvts(stateRef) {}

    bool canPlaySound(juce::SynthesiserSound* s) override {
        return dynamic_cast<HyperION16Sound*>(s) != nullptr;
    }

    void startNote(int midiNoteNumber, float velocity, juce::SynthesiserSound*, int currentPitchWheelPosition) override {
        baseMidiNote = midiNoteNumber;
        noteVelocity = velocity;
        pitchWheelSemis = ((static_cast<double>(currentPitchWheelPosition) - 8192.0) / 8192.0) * 2.0;

        const double sr = getSampleRate();
        osc1.prepare(sr);
        osc2.prepare(sr);

        adsr.setSampleRate(sr);
        adsr.setParameters({ 0.008f, 0.28f, 0.78f, 0.38f });
        adsr.noteOn();
    }

    void stopNote(float, bool allowTailOff) override {
        if (allowTailOff) {
            adsr.noteOff();
        } else {
            clearCurrentNote();
        }
    }

    void pitchWheelMoved(int newPitchWheelValue) override {
        pitchWheelSemis = ((static_cast<double>(newPitchWheelValue) - 8192.0) / 8192.0) * 2.0;
    }

    void controllerMoved(int, int) override {}

    void renderNextBlock(juce::AudioBuffer<float>& outputBuffer, int startSample, int numSamples) override {
        if (!isVoiceActive() || numSamples <= 0)
            return;

        const auto bankId = static_cast<Redtails::Synth::SynthBankId>(
            static_cast<int>(apvts.getRawParameterValue("osc1Bank")->load()));
        const int waveIdx = static_cast<int>(apvts.getRawParameterValue("osc1Wave")->load());
        const float wavePos = apvts.getRawParameterValue("wavePos")->load();

        const int unisonIdx = static_cast<int>(apvts.getRawParameterValue("unisonVoices")->load());
        static constexpr int kUnisonCounts[4] = { 1, 3, 5, 7 };
        const int unisonCount = kUnisonCounts[std::clamp(unisonIdx, 0, 3)];
        const float unisonDetune = apvts.getRawParameterValue("unisonDetune")->load();

        const float osc2Mix = apvts.getRawParameterValue("osc2Mix")->load();
        const float osc2Semi = apvts.getRawParameterValue("osc2Semi")->load();

        auto table1 = bank.getWavetable(bankId, waveIdx);
        // Oscillator 2 uses the complementary classic saw/sub table in the active bank
        auto table2 = bank.getWavetable(bankId, 0);
        if (table1 == nullptr)
            return;

        const double note1 = static_cast<double>(baseMidiNote) + pitchWheelSemis;
        const double freq1 = 440.0 * std::pow(2.0, (note1 - 69.0) / 12.0);
        const double freq2 = 440.0 * std::pow(2.0, (note1 + static_cast<double>(osc2Semi) - 69.0) / 12.0);

        osc1.setFrequency(freq1);
        osc1.setMorphPosition(wavePos);
        osc1.setUnison(unisonCount, unisonDetune, 0.85f);

        osc2.setFrequency(freq2);
        osc2.setMorphPosition(wavePos);
        osc2.setUnison(1, 0.0f, 0.0f);

        const float gainScale = noteVelocity * 0.24f;
        float* outL = outputBuffer.getWritePointer(0);
        float* outR = outputBuffer.getNumChannels() > 1 ? outputBuffer.getWritePointer(1) : outL;

        while (--numSamples >= 0) {
            const float env = adsr.getNextSample();

            float s1L = 0.0f, s1R = 0.0f;
            osc1.processSample(*table1, s1L, s1R);

            float s2L = 0.0f, s2R = 0.0f;
            if (osc2Mix > 0.001f && table2 != nullptr)
                osc2.processSample(*table2, s2L, s2R);

            const float mixL = ((1.0f - 0.5f * osc2Mix) * s1L + osc2Mix * s2L) * gainScale * env;
            const float mixR = ((1.0f - 0.5f * osc2Mix) * s1R + osc2Mix * s2R) * gainScale * env;

            outL[startSample] += mixL;
            if (outR != outL)
                outR[startSample] += mixR;

            ++startSample;

            if (!adsr.isActive()) {
                clearCurrentNote();
                break;
            }
        }
    }

private:
    const Redtails::Synth::WavetableBank& bank;
    juce::AudioProcessorValueTreeState& apvts;

    Redtails::Synth::WavetableOscillator osc1;
    Redtails::Synth::WavetableOscillator osc2;
    juce::ADSR adsr;

    int baseMidiNote = 60;
    float noteVelocity = 0.8f;
    double pitchWheelSemis = 0.0;
};
} // namespace

HyperION16AudioProcessor::HyperION16AudioProcessor()
    : AudioProcessor(BusesProperties()
                     .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMETERS", createParameterLayout())
{
    constexpr int numVoices = 16;
    for (int i = 0; i < numVoices; ++i)
        synth.addVoice(new HyperION16Voice(wavetableBank, apvts));

    synth.addSound(new HyperION16Sound());
}

juce::AudioProcessorValueTreeState::ParameterLayout HyperION16AudioProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "osc1Bank", "Synth Bank",
        juce::StringArray{ "Virus TI", "Jupiter-8", "Sequential / OB", "Novation Peak", "Diva Circuit", "User Custom WAV" },
        0));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "osc1Wave", "Waveform",
        juce::StringArray{ "Wave 1", "Wave 2", "Wave 3", "Wave 4" },
        0));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "wavePos", "Wave Position", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.25f));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "unisonVoices", "Unison Voices",
        juce::StringArray{ "1 Voice", "3 Voices", "5 Voices", "7 HyperSaw" },
        2));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "unisonDetune", "Unison Detune", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.28f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc2Mix", "Osc 2 Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc2Semi", "Osc 2 Semitones", juce::NormalisableRange<float>(-24.0f, 24.0f, 1.0f), -12.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "chorusMix", "Chorus Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.38f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "chorusRate", "Chorus Rate", juce::NormalisableRange<float>(0.05f, 5.0f, 0.01f, 0.45f), 0.65f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "delayMix", "Delay Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.22f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "masterGain", "Master Gain", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.80f));

    return { params.begin(), params.end() };
}

bool HyperION16AudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void HyperION16AudioProcessor::prepareToPlay(double sampleRate, int) {
    synth.setCurrentPlaybackSampleRate(sampleRate);
    chorusEngine.prepare(sampleRate);

    SingleSuite::FX::DelayEngine::Parameters dInit;
    dInit.timeMs = 380.0f;
    dInit.feedback = 0.38f;
    dInit.mix = apvts.getRawParameterValue("delayMix")->load();
    dInit.pingPong = true;
    delayEngine.setParameters(dInit);
    delayEngine.prepare(sampleRate);
}

void HyperION16AudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    if (buffer.getNumChannels() < 2 || buffer.getNumSamples() == 0)
        return;

    synth.renderNextBlock(buffer, midiMessages, 0, buffer.getNumSamples());

    SingleSuite::FX::ChorusEngine::Parameters chorusParams;
    chorusParams.mix = apvts.getRawParameterValue("chorusMix")->load();
    chorusParams.rateHz = apvts.getRawParameterValue("chorusRate")->load();
    chorusParams.depth = 0.55f;
    chorusParams.fourVoices = true;
    chorusEngine.setParameters(chorusParams);
    chorusEngine.process(buffer, 2);

    SingleSuite::FX::DelayEngine::Parameters delayParams;
    delayParams.timeMs = 380.0f;
    delayParams.feedback = 0.38f;
    delayParams.mix = apvts.getRawParameterValue("delayMix")->load();
    delayParams.pingPong = true;
    delayEngine.setParameters(delayParams);
    delayEngine.process(buffer, 2);

    buffer.applyGain(apvts.getRawParameterValue("masterGain")->load());
}

Redtails::Synth::RawWavLoader::LoadResult HyperION16AudioProcessor::loadCustomWavFile(const juce::File& file) {
    auto res = Redtails::Synth::RawWavLoader::loadFromFile(file);
    if (res.success && res.wavetable != nullptr) {
        wavetableBank.setUserCustomWavetable(res.wavetable);
        lastCustomWavPath = file.getFullPathName();
        if (auto* bankParam = apvts.getParameter("osc1Bank")) {
            const float normVal = bankParam->convertTo0to1(static_cast<float>(Redtails::Synth::SynthBankId::UserCustom));
            bankParam->setValueNotifyingHost(normVal);
        }
    }
    return res;
}

void HyperION16AudioProcessor::getStateInformation(juce::MemoryBlock& destData) {
    auto state = apvts.copyState();
    state.setProperty("customWavPath", lastCustomWavPath, nullptr);
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void HyperION16AudioProcessor::setStateInformation(const void* data, int sizeInBytes) {
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(apvts.state.getType())) {
        auto tree = juce::ValueTree::fromXml(*xml);
        const auto savedPath = tree.getProperty("customWavPath").toString();
        if (savedPath.isNotEmpty()) {
            const juce::File f(savedPath);
            if (f.existsAsFile())
                loadCustomWavFile(f);
        }
        apvts.replaceState(tree);
    }
}

juce::AudioProcessorEditor* HyperION16AudioProcessor::createEditor() {
    return new HyperION16AudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new HyperION16AudioProcessor();
}
