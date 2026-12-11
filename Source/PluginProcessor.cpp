#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace {
struct HyperION16Sound : public juce::SynthesiserSound {
    bool appliesToNote(int) override { return true; }
    bool appliesToChannel(int) override { return true; }
};

class HyperION16Voice : public juce::SynthesiserVoice {
public:
    HyperION16Voice(int voiceIdx,
                    const Redtails::Synth::WavetableBank& bankRef,
                    Redtails::Synth::AnalogDriftEngine& driftRef,
                    juce::AudioProcessorValueTreeState& stateRef)
        : voiceIndex(voiceIdx), bank(bankRef), driftEngine(driftRef), apvts(stateRef) {}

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
        osc3.prepare(sr);
        subPhase = 0.0;

        filter1Ladder.prepare(sr);
        filter1SEM.prepare(sr);
        filter2SVF.prepare(sr);

        const float vintageAmt = apvts.getRawParameterValue("vintageDrift")->load();
        const float spreadAmt  = apvts.getRawParameterValue("voiceSpread")->load();
        const auto offsets = driftEngine.computeVoiceOffsets(voiceIndex, 1, vintageAmt, spreadAmt);
        const float envScale = offsets.envMult;

        ampAdsr.setSampleRate(sr);
        ampAdsr.setParameters({
            0.008f * envScale,
            0.32f  * envScale,
            0.78f,
            0.40f  * envScale
        });
        ampAdsr.noteOn();

        filterAdsr.setSampleRate(sr);
        filterAdsr.setParameters({
            0.012f * envScale,
            0.45f  * envScale,
            0.35f,
            0.42f  * envScale
        });
        filterAdsr.noteOn();
    }

    void stopNote(float, bool allowTailOff) override {
        if (allowTailOff) {
            ampAdsr.noteOff();
            filterAdsr.noteOff();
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

        // Read Oscillator & Sub parameters
        const auto bankId = static_cast<Redtails::Synth::SynthBankId>(
            static_cast<int>(apvts.getRawParameterValue("osc1Bank")->load()));
        const int waveIdx = static_cast<int>(apvts.getRawParameterValue("osc1Wave")->load());
        const float wavePos = apvts.getRawParameterValue("wavePos")->load();

        const int unisonIdx = static_cast<int>(apvts.getRawParameterValue("unisonVoices")->load());
        static constexpr int kUnisonCounts[4] = { 1, 3, 5, 7 };
        const int unisonCount = kUnisonCounts[std::clamp(unisonIdx, 0, 3)];
        const float unisonDetune = apvts.getRawParameterValue("unisonDetune")->load();

        const float osc2Mix  = apvts.getRawParameterValue("osc2Mix")->load();
        const float osc2Semi = apvts.getRawParameterValue("osc2Semi")->load();
        const float osc3Mix  = apvts.getRawParameterValue("osc3Mix")->load();
        const float osc3Semi = apvts.getRawParameterValue("osc3Semi")->load();
        const float subMix   = apvts.getRawParameterValue("subMix")->load();

        // Read Dual ZDF Filter & Analog Drift parameters
        const auto filter1Model = static_cast<Redtails::Synth::Filter1Model>(
            static_cast<int>(apvts.getRawParameterValue("filter1Model")->load()));
        const auto filterRouting = static_cast<Redtails::Synth::DualFilterRouting>(
            static_cast<int>(apvts.getRawParameterValue("filterRouting")->load()));

        const float f1CutoffBase = apvts.getRawParameterValue("filter1Cutoff")->load();
        const float f1Res        = apvts.getRawParameterValue("filter1Res")->load();
        const float f1EnvAmt     = apvts.getRawParameterValue("filter1EnvAmt")->load();
        const float f1Drive      = apvts.getRawParameterValue("filter1Drive")->load();
        const float semMorph     = apvts.getRawParameterValue("semMorph")->load();

        const float f2CutoffBase = apvts.getRawParameterValue("filter2Cutoff")->load();
        const float f2Res        = apvts.getRawParameterValue("filter2Res")->load();
        const int   f2Mode       = static_cast<int>(apvts.getRawParameterValue("filter2Mode")->load());

        const float vintageAmt   = apvts.getRawParameterValue("vintageDrift")->load();
        const float spreadAmt    = apvts.getRawParameterValue("voiceSpread")->load();

        auto table1 = bank.getWavetable(bankId, waveIdx);
        auto table2 = bank.getWavetable(bankId, 0);
        auto table3 = bank.getWavetable(bankId, 2);
        if (table1 == nullptr)
            return;

        // Per-voice analog tolerance & thermal wander
        const auto offsets = driftEngine.computeVoiceOffsets(voiceIndex, numSamples, vintageAmt, spreadAmt);

        const double note1 = static_cast<double>(baseMidiNote) + pitchWheelSemis + offsets.pitchSemis;
        const double freq1 = 440.0 * std::pow(2.0, (note1 - 69.0) / 12.0);
        const double freq2 = 440.0 * std::pow(2.0, (note1 + static_cast<double>(osc2Semi) - 69.0) / 12.0);
        const double freq3 = 440.0 * std::pow(2.0, (note1 + static_cast<double>(osc3Semi) - 69.0) / 12.0);
        const double subInc = (freq1 * 0.5) / std::max(8000.0, getSampleRate());

        osc1.setFrequency(freq1);
        osc1.setMorphPosition(wavePos);
        osc1.setUnison(unisonCount, unisonDetune, 0.85f);

        osc2.setFrequency(freq2);
        osc2.setMorphPosition(wavePos);
        osc2.setUnison(1, 0.0f, 0.0f);

        osc3.setFrequency(freq3);
        osc3.setMorphPosition(1.0f - wavePos);
        osc3.setUnison(1, 0.0f, 0.0f);

        // Key-tracking + voice cutoff drift
        const float keyTrackRatio = static_cast<float>(std::pow(2.0, (note1 - 60.0) * 0.5 / 12.0));
        const float f2Cut = std::clamp(f2CutoffBase * offsets.cutoffMult * keyTrackRatio, 20.0f, 19500.0f);
        filter2SVF.setParameters(f2Cut, f2Res, 0.0f);

        const float gainScale = noteVelocity * 0.28f;
        float* outL = outputBuffer.getWritePointer(0);
        float* outR = outputBuffer.getNumChannels() > 1 ? outputBuffer.getWritePointer(1) : outL;

        // Update filter coefficients every 8 samples for smooth envelope sweeps & low CPU overhead
        int controlCounter = 0;

        while (--numSamples >= 0) {
            const float aEnv = ampAdsr.getNextSample();
            const float fEnv = filterAdsr.getNextSample();

            if (controlCounter == 0) {
                const float envOctaves = fEnv * f1EnvAmt * 5.5f;
                const float f1Cut = std::clamp(
                    f1CutoffBase * offsets.cutoffMult * keyTrackRatio * std::pow(2.0f, envOctaves),
                    20.0f, 19500.0f);

                if (filter1Model == Redtails::Synth::Filter1Model::OberheimSEM) {
                    filter1SEM.setParameters(f1Cut, f1Res, f1Drive);
                } else {
                    const bool isFourPole = (filter1Model == Redtails::Synth::Filter1Model::JupiterLP24);
                    filter1Ladder.setParameters(f1Cut, f1Res, f1Drive, isFourPole);
                }
            }
            controlCounter = (controlCounter + 1) & 7;

            // Render Oscillators 1, 2, 3 & Sub
            float s1L = 0.0f, s1R = 0.0f;
            osc1.processSample(*table1, s1L, s1R);

            float s2L = 0.0f, s2R = 0.0f;
            if (osc2Mix > 0.001f && table2 != nullptr)
                osc2.processSample(*table2, s2L, s2R);

            float s3L = 0.0f, s3R = 0.0f;
            if (osc3Mix > 0.001f && table3 != nullptr)
                osc3.processSample(*table3, s3L, s3R);

            // Band-limited pure sine/triangle-blended sub-oscillator (-1 octave)
            const float subSample = static_cast<float>(std::sin(subPhase * juce::MathConstants<double>::twoPi)) * subMix;
            subPhase += subInc;
            if (subPhase >= 1.0) subPhase -= 1.0;

            const float busAL = s1L + osc2Mix * s2L;
            const float busAR = s1R + osc2Mix * s2R;
            const float busBL = osc3Mix * s3L + subSample;
            const float busBR = osc3Mix * s3R + subSample;

            auto runFilter1 = [&](float inL, float inR, float& oL, float& oR) noexcept {
                if (filter1Model == Redtails::Synth::Filter1Model::OberheimSEM)
                    filter1SEM.processMorphStereo(inL, inR, semMorph, oL, oR);
                else
                    filter1Ladder.processStereo(inL, inR, oL, oR);
            };

            float filtL = 0.0f, filtR = 0.0f;
            if (filterRouting == Redtails::Synth::DualFilterRouting::Serial) {
                float midL = 0.0f, midR = 0.0f;
                runFilter1(busAL + busBL, busAR + busBR, midL, midR);
                filter2SVF.processModeStereo(midL, midR, f2Mode, filtL, filtR);
            } else if (filterRouting == Redtails::Synth::DualFilterRouting::Parallel) {
                float f1L = 0.0f, f1R = 0.0f, f2L = 0.0f, f2R = 0.0f;
                const float inL = busAL + busBL;
                const float inR = busAR + busBR;
                runFilter1(inL, inR, f1L, f1R);
                filter2SVF.processModeStereo(inL, inR, f2Mode, f2L, f2R);
                filtL = 0.65f * (f1L + f2L);
                filtR = 0.65f * (f1R + f2R);
            } else {
                // Split routing: Osc 1+2 -> Filter 1 | Osc 3+Sub -> Filter 2
                float f1L = 0.0f, f1R = 0.0f, f2L = 0.0f, f2R = 0.0f;
                runFilter1(busAL, busAR, f1L, f1R);
                filter2SVF.processModeStereo(busBL, busBR, f2Mode, f2L, f2R);
                filtL = f1L + f2L;
                filtR = f1R + f2R;
            }

            // Apply amplitude envelope & per-voice stereo pan spread
            const float envGain = gainScale * aEnv;
            const float voiceL = filtL * envGain * offsets.gainL;
            const float voiceR = filtR * envGain * offsets.gainR;

            outL[startSample] += voiceL;
            if (outR != outL)
                outR[startSample] += voiceR;

            ++startSample;

            if (!ampAdsr.isActive()) {
                clearCurrentNote();
                break;
            }
        }
    }

private:
    int voiceIndex = 0;
    const Redtails::Synth::WavetableBank& bank;
    Redtails::Synth::AnalogDriftEngine& driftEngine;
    juce::AudioProcessorValueTreeState& apvts;

    Redtails::Synth::WavetableOscillator osc1;
    Redtails::Synth::WavetableOscillator osc2;
    Redtails::Synth::WavetableOscillator osc3;
    double subPhase = 0.0;

    Redtails::Synth::ZDFCascadeLadderFilter filter1Ladder;
    Redtails::Synth::ZDFStateVariableFilter filter1SEM;
    Redtails::Synth::ZDFStateVariableFilter filter2SVF;

    juce::ADSR ampAdsr;
    juce::ADSR filterAdsr;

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
        synth.addVoice(new HyperION16Voice(i, wavetableBank, driftEngine, apvts));

    synth.addSound(new HyperION16Sound());
}

juce::AudioProcessorValueTreeState::ParameterLayout HyperION16AudioProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // Oscillator Section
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
        "unisonDetune", "Unison Detune", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.26f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc2Mix", "Osc 2 Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc2Semi", "Osc 2 Semitones", juce::NormalisableRange<float>(-24.0f, 24.0f, 1.0f), -12.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc3Mix", "Osc 3 Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.20f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc3Semi", "Osc 3 Semitones", juce::NormalisableRange<float>(-24.0f, 24.0f, 1.0f), 7.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "subMix", "Sub Osc Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.25f));

    // Dual ZDF Filter Section
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "filter1Model", "Filter 1 Model",
        juce::StringArray{ "Jupiter LP 24dB", "Jupiter LP 12dB", "Oberheim SEM" },
        0));
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "filterRouting", "Filter Routing",
        juce::StringArray{ "Serial (F1->F2)", "Parallel (F1+F2)", "Split (1+2 | 3+Sub)" },
        0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "filter1Cutoff", "Filter 1 Cutoff",
        juce::NormalisableRange<float>(20.0f, 18000.0f, 1.0f, 0.28f), 3200.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "filter1Res", "Filter 1 Resonance", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.22f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "filter1EnvAmt", "Filter 1 Env Amt", juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f), 0.35f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "filter1Drive", "Filter 1 Drive", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.20f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "semMorph", "SEM LP-Notch-HP", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "filter2Mode", "Filter 2 Mode",
        juce::StringArray{ "LP 12dB", "BP 12dB", "HP 12dB", "Notch" },
        0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "filter2Cutoff", "Filter 2 Cutoff",
        juce::NormalisableRange<float>(20.0f, 18000.0f, 1.0f, 0.28f), 14000.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "filter2Res", "Filter 2 Resonance", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.12f));

    // Analog Drift & Stereo Voice Spread
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "vintageDrift", "Vintage Drift", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.30f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "voiceSpread", "Voice Pan Spread", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.45f));

    // Master FX & Output
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "chorusMix", "Chorus Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "chorusRate", "Chorus Rate", juce::NormalisableRange<float>(0.05f, 5.0f, 0.01f, 0.45f), 0.65f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "delayMix", "Delay Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.20f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "masterGain", "Master Gain", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.80f));

    return { params.begin(), params.end() };
}

bool HyperION16AudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void HyperION16AudioProcessor::prepareToPlay(double sampleRate, int) {
    synth.setCurrentPlaybackSampleRate(sampleRate);
    driftEngine.prepare(sampleRate);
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
