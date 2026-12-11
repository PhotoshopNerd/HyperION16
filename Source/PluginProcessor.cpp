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
                    const HyperION16AudioProcessor& procRef,
                    const Redtails::Synth::WavetableBank& bankRef,
                    Redtails::Synth::AnalogDriftEngine& driftRef,
                    juce::AudioProcessorValueTreeState& stateRef)
        : voiceIndex(voiceIdx), processor(procRef), bank(bankRef), driftEngine(driftRef), apvts(stateRef) {}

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
        lastOsc3Mono = 0.0f;
        noiseFilterState = 0.0f;

        filter1Ladder.prepare(sr);
        filter1SEM.prepare(sr);
        filter2SVF.prepare(sr);

        const float vintageAmt = apvts.getRawParameterValue("vintageDrift")->load();
        const float spreadAmt  = apvts.getRawParameterValue("voiceSpread")->load();
        const auto offsets = driftEngine.computeVoiceOffsets(voiceIndex, 1, vintageAmt, spreadAmt);
        voiceEnvScale = offsets.envMult;

        env1Amp.prepare(sr);
        env2Filter.prepare(sr);
        env3Mod.prepare(sr);
        updateEnvelopeParameters();
        env1Amp.noteOn();
        env2Filter.noteOn();
        env3Mod.noteOn();

        lfo1.prepare(sr);
        lfo2.prepare(sr);
        lfo3.prepare(sr);
        lfo1.triggerNoteOn(apvts.getRawParameterValue("lfo1Retrig")->load() > 0.5f, 0.0);
        lfo2.triggerNoteOn(apvts.getRawParameterValue("lfo2Retrig")->load() > 0.5f, 0.0);
        lfo3.triggerNoteOn(apvts.getRawParameterValue("lfo3Retrig")->load() > 0.5f, 0.0);
    }

    void stopNote(float, bool allowTailOff) override {
        if (allowTailOff) {
            env1Amp.noteOff();
            env2Filter.noteOff();
            env3Mod.noteOff();
        } else {
            env1Amp.reset();
            env2Filter.reset();
            env3Mod.reset();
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

        updateEnvelopeParameters();

        // Read Oscillator, Sub & Noise parameters
        const auto bankId = static_cast<Redtails::Synth::SynthBankId>(
            static_cast<int>(apvts.getRawParameterValue("osc1Bank")->load()));
        const int waveIdx = static_cast<int>(apvts.getRawParameterValue("osc1Wave")->load());
        const float wavePosBase = apvts.getRawParameterValue("wavePos")->load();

        const int unisonIdx = static_cast<int>(apvts.getRawParameterValue("unisonVoices")->load());
        static constexpr int kUnisonCounts[4] = { 1, 3, 5, 7 };
        const int unisonCount = kUnisonCounts[std::clamp(unisonIdx, 0, 3)];
        const float unisonDetuneBase = apvts.getRawParameterValue("unisonDetune")->load();
        const float unisonSpreadBase = apvts.getRawParameterValue("unisonSpread")->load();

        const float osc2MixBase  = apvts.getRawParameterValue("osc2Mix")->load();
        const float osc2SemiBase = apvts.getRawParameterValue("osc2Semi")->load();
        const float osc2FineBase = apvts.getRawParameterValue("osc2Fine")->load();
        const float osc3MixBase  = apvts.getRawParameterValue("osc3Mix")->load();
        const float osc3SemiBase = apvts.getRawParameterValue("osc3Semi")->load();
        const float osc3FineBase = apvts.getRawParameterValue("osc3Fine")->load();

        const float subMixBase   = apvts.getRawParameterValue("subMix")->load();
        const int   subShape     = static_cast<int>(apvts.getRawParameterValue("subShape")->load());
        const float noiseLevel   = apvts.getRawParameterValue("noiseLevel")->load();
        const float noiseColor   = apvts.getRawParameterValue("noiseColor")->load();

        // Read Dual ZDF Filter & Analog Drift parameters
        const auto filter1Model = static_cast<Redtails::Synth::Filter1Model>(
            static_cast<int>(apvts.getRawParameterValue("filter1Model")->load()));
        const auto filterRouting = static_cast<Redtails::Synth::DualFilterRouting>(
            static_cast<int>(apvts.getRawParameterValue("filterRouting")->load()));

        const float f1CutoffBase = apvts.getRawParameterValue("filter1Cutoff")->load();
        const float f1ResBase    = apvts.getRawParameterValue("filter1Res")->load();
        const float f1EnvAmt     = apvts.getRawParameterValue("filter1EnvAmt")->load();
        const float f1DriveBase  = apvts.getRawParameterValue("filter1Drive")->load();
        const float semMorphBase = apvts.getRawParameterValue("semMorph")->load();
        const float keyTrackAmt  = apvts.getRawParameterValue("keyTrack")->load();

        const float f2CutoffBase = apvts.getRawParameterValue("filter2Cutoff")->load();
        const float f2ResBase    = apvts.getRawParameterValue("filter2Res")->load();
        const float f2EnvAmt     = apvts.getRawParameterValue("f2EnvAmt")->load();
        const float f2Spread     = apvts.getRawParameterValue("f2Spread")->load();
        const int   f2Mode       = static_cast<int>(apvts.getRawParameterValue("filter2Mode")->load());

        const float vintageAmt   = apvts.getRawParameterValue("vintageDrift")->load();
        const float spreadBase   = apvts.getRawParameterValue("voiceSpread")->load();

        // Read Audio-Rate Poly-Mod / X-Mod & Animate Macros
        Redtails::Synth::PolyModSettings xmod;
        xmod.osc3ToOsc1Pitch = apvts.getRawParameterValue("xmodOsc3Pitch")->load();
        xmod.osc3ToWavePos   = apvts.getRawParameterValue("xmodOsc3Wave")->load();
        xmod.osc3ToF1Cutoff  = apvts.getRawParameterValue("xmodOsc3Filt")->load();
        xmod.env2ToOsc1Pitch = apvts.getRawParameterValue("xmodEnv2Pitch")->load();

        const float animate1 = apvts.getRawParameterValue("animate1")->load();
        const float animate2 = apvts.getRawParameterValue("animate2")->load();

        // Read 16-Slot Modulation Matrix configuration
        std::array<Redtails::Synth::ModSlot, Redtails::Synth::ModMatrixEngine::kNumSlots> slots;
        for (int s = 0; s < Redtails::Synth::ModMatrixEngine::kNumSlots; ++s) {
            const juce::String prefix = "mod" + juce::String(s + 1);
            slots[static_cast<size_t>(s)].source = static_cast<Redtails::Synth::ModSource>(
                static_cast<int>(apvts.getRawParameterValue(prefix + "Src")->load()));
            slots[static_cast<size_t>(s)].dest = static_cast<Redtails::Synth::ModDest>(
                static_cast<int>(apvts.getRawParameterValue(prefix + "Dst")->load()));
            slots[static_cast<size_t>(s)].amount = apvts.getRawParameterValue(prefix + "Amt")->load();
        }

        auto table1 = bank.getWavetable(bankId, waveIdx);
        auto table2 = bank.getWavetable(bankId, 0);
        auto table3 = bank.getWavetable(bankId, 2);
        if (table1 == nullptr)
            return;

        // Per-voice analog tolerance & thermal wander
        const auto offsets = driftEngine.computeVoiceOffsets(voiceIndex, numSamples, vintageAmt, spreadBase);
        const double hostBpm = processor.getCurrentHostBpm();
        const float modWheel = processor.getModWheelValue();
        const float aftertouch = processor.getAftertouchValue();
        const float keyTrackBipolar = std::clamp(static_cast<float>(baseMidiNote - 60) / 48.0f, -1.0f, 1.0f);

        lfo1.setParameters(
            static_cast<Redtails::Synth::LFOWaveform>(static_cast<int>(apvts.getRawParameterValue("lfo1Wave")->load())),
            apvts.getRawParameterValue("lfo1Sync")->load() > 0.5f,
            apvts.getRawParameterValue("lfo1Rate")->load(),
            static_cast<Redtails::Synth::LFOSyncDivision>(static_cast<int>(apvts.getRawParameterValue("lfo1Div")->load())),
            hostBpm, 0.0f, cachedLfo1RateMod);
        lfo2.setParameters(
            static_cast<Redtails::Synth::LFOWaveform>(static_cast<int>(apvts.getRawParameterValue("lfo2Wave")->load())),
            apvts.getRawParameterValue("lfo2Sync")->load() > 0.5f,
            apvts.getRawParameterValue("lfo2Rate")->load(),
            static_cast<Redtails::Synth::LFOSyncDivision>(static_cast<int>(apvts.getRawParameterValue("lfo2Div")->load())),
            hostBpm, 0.0f, cachedLfo2RateMod);
        lfo3.setParameters(
            static_cast<Redtails::Synth::LFOWaveform>(static_cast<int>(apvts.getRawParameterValue("lfo3Wave")->load())),
            apvts.getRawParameterValue("lfo3Sync")->load() > 0.5f,
            apvts.getRawParameterValue("lfo3Rate")->load(),
            static_cast<Redtails::Synth::LFOSyncDivision>(static_cast<int>(apvts.getRawParameterValue("lfo3Div")->load())),
            hostBpm, 0.0f, 0.0f);

        const float lfo1Val = lfo1.advanceBlock(numSamples);
        const float lfo2Val = lfo2.advanceBlock(numSamples);
        const float lfo3Val = lfo3.advanceBlock(numSamples);

        const double baseNote = static_cast<double>(baseMidiNote) + pitchWheelSemis + offsets.pitchSemis;
        const float keyTrackRatio = static_cast<float>(std::pow(2.0, (baseNote - 60.0) * static_cast<double>(keyTrackAmt) / 12.0));
        const float gainScale = noteVelocity * 0.28f;
        const float noiseAlpha = 0.06f + noiseColor * 0.90f;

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

        int controlCounter = 0;

        while (--numSamples >= 0) {
            const float e1 = env1Amp.getNextSample();
            const float e2 = env2Filter.getNextSample();
            const float e3 = env3Mod.getNextSample();

            if (controlCounter == 0) {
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

                Redtails::Synth::ModMatrixEngine::evaluate(slots, modSources, modDests);

                cachedLfo1RateMod = modDests.get(Redtails::Synth::ModDest::LFO1Rate) * 3.0f;
                cachedLfo2RateMod = modDests.get(Redtails::Synth::ModDest::LFO2Rate) * 3.0f;

                const double osc1ModSemis = static_cast<double>(modDests.get(Redtails::Synth::ModDest::Osc1Pitch)) * 24.0;
                const double osc2ModSemis = static_cast<double>(modDests.get(Redtails::Synth::ModDest::Osc2Pitch)) * 24.0;
                const double osc3ModSemis = static_cast<double>(modDests.get(Redtails::Synth::ModDest::Osc3Pitch)) * 24.0;

                const double freq1 = 440.0 * std::pow(2.0, (baseNote + osc1ModSemis - 69.0) / 12.0);
                const double freq2 = 440.0 * std::pow(2.0, (baseNote + static_cast<double>(osc2SemiBase + osc2FineBase * 0.01f) + osc2ModSemis - 69.0) / 12.0);
                const double freq3 = 440.0 * std::pow(2.0, (baseNote + static_cast<double>(osc3SemiBase + osc3FineBase * 0.01f) + osc3ModSemis - 69.0) / 12.0);
                cachedSubInc = (freq1 * 0.5) / std::max(8000.0, getSampleRate());

                const float effWavePos = std::clamp(wavePosBase + modDests.get(Redtails::Synth::ModDest::Osc1WavePos), 0.0f, 1.0f);
                const float effDetune  = std::clamp(unisonDetuneBase + modDests.get(Redtails::Synth::ModDest::UnisonDetune), 0.0f, 1.0f);

                osc1.setFrequency(freq1);
                osc1.setMorphPosition(effWavePos);
                osc1.setUnison(unisonCount, effDetune, unisonSpreadBase);

                osc2.setFrequency(freq2);
                osc2.setMorphPosition(effWavePos);
                osc2.setUnison(1, 0.0f, 0.0f);

                osc3.setFrequency(freq3);
                osc3.setMorphPosition(1.0f - effWavePos);
                osc3.setUnison(1, 0.0f, 0.0f);

                osc2Mix = std::clamp(osc2MixBase + modDests.get(Redtails::Synth::ModDest::Osc2Mix), 0.0f, 1.0f);
                osc3Mix = std::clamp(osc3MixBase + modDests.get(Redtails::Synth::ModDest::Osc3Mix), 0.0f, 1.0f);
                subMix  = std::clamp(subMixBase  + modDests.get(Redtails::Synth::ModDest::SubMix),  0.0f, 1.0f);

                f1EnvOctaves = (e2 * f1EnvAmt * 5.5f) + (modDests.get(Redtails::Synth::ModDest::Filter1Cutoff) * 5.0f);
                f1Res        = std::clamp(f1ResBase + modDests.get(Redtails::Synth::ModDest::Filter1Res), 0.0f, 1.0f);
                f1Drive      = std::clamp(f1DriveBase + modDests.get(Redtails::Synth::ModDest::Filter1Drive), 0.0f, 1.0f);
                semMorph     = std::clamp(semMorphBase + modDests.get(Redtails::Synth::ModDest::SEMMorph), 0.0f, 1.0f);

                const float f2Octaves = (e2 * f2EnvAmt * 5.0f) + (modDests.get(Redtails::Synth::ModDest::Filter2Cutoff) * 5.0f);
                const float f2StereoSpreadMult = std::pow(2.0f, ((voiceIndex % 2 == 0) ? -f2Spread : f2Spread) * 0.75f);
                const float f2Cut = std::clamp(
                    f2CutoffBase * offsets.cutoffMult * keyTrackRatio * f2StereoSpreadMult * std::pow(2.0f, f2Octaves),
                    20.0f, 19500.0f);
                const float f2Res = std::clamp(f2ResBase + modDests.get(Redtails::Synth::ModDest::Filter2Res), 0.0f, 1.0f);
                filter2SVF.setParameters(f2Cut, f2Res, 0.0f);

                const float effSpread = std::clamp(spreadBase + modDests.get(Redtails::Synth::ModDest::VoiceSpread), 0.0f, 1.0f);
                const auto spreadOffsets = driftEngine.computeVoiceOffsets(voiceIndex, 0, 0.0f, effSpread);
                voiceGainL = spreadOffsets.gainL;
                voiceGainR = spreadOffsets.gainR;
            }

            const bool hasAudioRateFilterFM = (xmod.osc3ToF1Cutoff > 0.001f);
            if (controlCounter == 0 || hasAudioRateFilterFM) {
                const float audioRateOct = lastOsc3Mono * xmod.osc3ToF1Cutoff * 3.5f;
                const float f1Cut = std::clamp(
                    f1CutoffBase * offsets.cutoffMult * keyTrackRatio * std::pow(2.0f, f1EnvOctaves + audioRateOct),
                    20.0f, 19500.0f);

                if (filter1Model == Redtails::Synth::Filter1Model::OberheimSEM) {
                    filter1SEM.setParameters(f1Cut, f1Res, f1Drive);
                } else {
                    const bool isFourPole = (filter1Model == Redtails::Synth::Filter1Model::JupiterLP24);
                    filter1Ladder.setParameters(f1Cut, f1Res, f1Drive, isFourPole);
                }
            }
            controlCounter = (controlCounter + 1) & 7;

            // Render Oscillator 3 first for audio-rate Poly-Mod / X-Mod
            float s3L = 0.0f, s3R = 0.0f;
            const bool needOsc3 = (osc3Mix > 0.001f) || (xmod.osc3ToOsc1Pitch > 0.001f)
                               || (xmod.osc3ToWavePos > 0.001f) || (xmod.osc3ToF1Cutoff > 0.001f);
            if (needOsc3 && table3 != nullptr) {
                osc3.processSample(*table3, s3L, s3R);
                lastOsc3Mono = 0.5f * (s3L + s3R);
            } else {
                lastOsc3Mono = 0.0f;
            }

            const double xmodSemis = static_cast<double>(lastOsc3Mono * xmod.osc3ToOsc1Pitch * 24.0f)
                                   + static_cast<double>(e2 * xmod.env2ToOsc1Pitch * 24.0f);
            const double osc1FreqMult = (std::abs(xmodSemis) > 1.0e-4) ? std::pow(2.0, xmodSemis / 12.0) : 1.0;
            const float  osc1MorphOff = lastOsc3Mono * xmod.osc3ToWavePos * 0.5f;

            float s1L = 0.0f, s1R = 0.0f;
            osc1.processSampleModulated(*table1, osc1FreqMult, osc1MorphOff, s1L, s1R);

            float s2L = 0.0f, s2R = 0.0f;
            if (osc2Mix > 0.001f && table2 != nullptr)
                osc2.processSample(*table2, s2L, s2R);

            // Sub-Oscillator (-1 octave: Sine, Triangle, or Pulse)
            float subRaw = 0.0f;
            if (subShape == 0) {
                subRaw = static_cast<float>(std::sin(subPhase * juce::MathConstants<double>::twoPi));
            } else if (subShape == 1) {
                subRaw = static_cast<float>((subPhase < 0.5) ? (4.0 * subPhase - 1.0) : (3.0 - 4.0 * subPhase));
            } else {
                subRaw = (subPhase < 0.5) ? 0.85f : -0.85f;
            }
            const float subSample = subRaw * subMix;
            subPhase += cachedSubInc;
            if (subPhase >= 1.0) subPhase -= 1.0;

            // Color-filtered Analog Noise Generator
            float noiseSample = 0.0f;
            if (noiseLevel > 0.001f) {
                noiseRng = noiseRng * 1664525u + 1013904223u;
                const float white = (static_cast<float>(noiseRng & 0x00FFFFFFu) / static_cast<float>(0x00800000u)) - 1.0f;
                noiseFilterState += noiseAlpha * (white - noiseFilterState);
                noiseSample = noiseFilterState * noiseLevel * 0.45f;
            }

            const float busAL = s1L + osc2Mix * s2L + noiseSample;
            const float busAR = s1R + osc2Mix * s2R + noiseSample;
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
                float f1L = 0.0f, f1R = 0.0f, f2L = 0.0f, f2R = 0.0f;
                runFilter1(busAL, busAR, f1L, f1R);
                filter2SVF.processModeStereo(busBL, busBR, f2Mode, f2L, f2R);
                filtL = f1L + f2L;
                filtR = f1R + f2R;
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
    }

private:
    void updateEnvelopeParameters() noexcept {
        env1Amp.setParameters(
            apvts.getRawParameterValue("env1A")->load(),
            apvts.getRawParameterValue("env1D")->load(),
            apvts.getRawParameterValue("env1S")->load(),
            apvts.getRawParameterValue("env1R")->load(),
            voiceEnvScale);

        env2Filter.setParameters(
            apvts.getRawParameterValue("env2A")->load(),
            apvts.getRawParameterValue("env2D")->load(),
            apvts.getRawParameterValue("env2S")->load(),
            apvts.getRawParameterValue("env2R")->load(),
            voiceEnvScale);

        env3Mod.setParameters(
            apvts.getRawParameterValue("env3A")->load(),
            apvts.getRawParameterValue("env3D")->load(),
            apvts.getRawParameterValue("env3S")->load(),
            apvts.getRawParameterValue("env3R")->load(),
            voiceEnvScale);
    }

    int voiceIndex = 0;
    const HyperION16AudioProcessor& processor;
    const Redtails::Synth::WavetableBank& bank;
    Redtails::Synth::AnalogDriftEngine& driftEngine;
    juce::AudioProcessorValueTreeState& apvts;

    Redtails::Synth::WavetableOscillator osc1;
    Redtails::Synth::WavetableOscillator osc2;
    Redtails::Synth::WavetableOscillator osc3;
    double subPhase = 0.0;
    double cachedSubInc = 0.005;
    float lastOsc3Mono = 0.0f;

    uint32_t noiseRng = 0x19842026u;
    float noiseFilterState = 0.0f;

    Redtails::Synth::ZDFCascadeLadderFilter filter1Ladder;
    Redtails::Synth::ZDFStateVariableFilter filter1SEM;
    Redtails::Synth::ZDFStateVariableFilter filter2SVF;

    Redtails::Synth::AnalogEnvelope env1Amp;
    Redtails::Synth::AnalogEnvelope env2Filter;
    Redtails::Synth::AnalogEnvelope env3Mod;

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
    : AudioProcessor(BusesProperties()
                     .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMETERS", createParameterLayout())
{
    constexpr int numVoices = 16;
    for (int i = 0; i < numVoices; ++i)
        synth.addVoice(new HyperION16Voice(i, *this, wavetableBank, driftEngine, apvts));

    synth.addSound(new HyperION16Sound());
}

juce::AudioProcessorValueTreeState::ParameterLayout HyperION16AudioProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // UI Theme Preset (5 Cyberpunk / Virus Themes) + Auto-Sync Toggle
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "uiTheme", "UI Color Theme",
        juce::StringArray{ "TI Polar", "Virus Indigo", "Solar Flare", "Acid Matrix", "Chroma Flow" },
        0));
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        "autoTheme", "Auto Theme Sync", true));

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
        3));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "unisonDetune", "Unison Detune", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.26f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "unisonSpread", "Unison Spread", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.85f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc2Mix", "Osc 2 Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc2Semi", "Osc 2 Semitones", juce::NormalisableRange<float>(-24.0f, 24.0f, 1.0f), -12.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc2Fine", "Osc 2 Fine", juce::NormalisableRange<float>(-50.0f, 50.0f, 1.0f), 14.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc3Mix", "Osc 3 Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.20f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc3Semi", "Osc 3 Semitones", juce::NormalisableRange<float>(-24.0f, 24.0f, 1.0f), 7.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "osc3Fine", "Osc 3 Fine", juce::NormalisableRange<float>(-50.0f, 50.0f, 1.0f), -8.0f));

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
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "keyTrack", "Key Track", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.50f));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        "filter2Mode", "Filter 2 Mode",
        juce::StringArray{ "LP 12dB", "BP 12dB", "HP 12dB", "Notch" },
        0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "filter2Cutoff", "Filter 2 Cutoff",
        juce::NormalisableRange<float>(20.0f, 18000.0f, 1.0f, 0.28f), 14000.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "filter2Res", "Filter 2 Resonance", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.12f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "f2EnvAmt", "Filter 2 Env Amt", juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f), 0.15f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "f2Spread", "Filter 2 Spread", juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f), 0.30f));

    // Analog Drift & Stereo Voice Spread
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "vintageDrift", "Vintage Drift", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.30f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "voiceSpread", "Voice Pan Spread", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.45f));

    // 3 Analog ADSR Envelopes
    auto timeRange = juce::NormalisableRange<float>(0.001f, 8.0f, 0.001f, 0.32f);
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

    // 3 Tempo-Synced LFOs
    const juce::StringArray lfoWaves { "Sine", "Triangle", "Saw Up", "Ramp Down", "Square", "S&H Random", "Smooth Rand" };
    const juce::StringArray lfoDivs  { "4/1", "2/1", "1/1", "1/2D", "1/2", "1/2T", "1/4D", "1/4", "1/4T", "1/8D", "1/8", "1/8T", "1/16", "1/32" };
    auto lfoRateRange = juce::NormalisableRange<float>(0.05f, 40.0f, 0.01f, 0.35f);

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

    // Audio-Rate Poly-Mod / X-Mod & Dual Animate Performance Macros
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

    // 16-Slot Modulation Matrix (matches Redtails::Synth::ModSource & ModDest 1:1)
    const juce::StringArray modSrcNames {
        "Off", "Env 1 (Amp)", "Env 2 (Filter)", "Env 3 (Mod)",
        "LFO 1", "LFO 2", "LFO 3",
        "Velocity", "Mod Wheel", "Aftertouch", "Key Track",
        "Animate 1", "Animate 2"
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
    static constexpr DefaultSlot kDefaultSlots[16] = {
        { 11,  9,  0.42f },
        { 11,  5,  0.30f },
        { 12,  2,  0.55f },
        { 12, 18,  0.35f },
        {  4,  9,  0.00f },
        {  5,  2,  0.00f },
        {  8,  1,  0.00f },
        {  9, 10,  0.00f },
        {  0,  0,  0.00f },
        {  0,  0,  0.00f },
        {  0,  0,  0.00f },
        {  0,  0,  0.00f },
        {  0,  0,  0.00f },
        {  0,  0,  0.00f },
        {  0,  0,  0.00f },
        {  0,  0,  0.00f }
    };

    for (int s = 0; s < 16; ++s) {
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

    // Master FX & Output
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "phaserMix", "Phaser Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "phaserRate", "Phaser Rate", juce::NormalisableRange<float>(0.05f, 6.0f, 0.01f, 0.45f), 0.45f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "phaserDepth", "Phaser Depth", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.65f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "phaserFeedback", "Phaser Feedback", juce::NormalisableRange<float>(0.0f, 0.88f, 0.001f), 0.40f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "chorusMix", "Chorus Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.35f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "chorusRate", "Chorus Rate", juce::NormalisableRange<float>(0.05f, 5.0f, 0.01f, 0.45f), 0.65f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "chorusDepth", "Chorus Depth", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.55f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "delayMix", "Delay Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.20f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "delayTime", "Delay Time", juce::NormalisableRange<float>(40.0f, 1200.0f, 1.0f, 0.45f), 380.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "delayFeedback", "Delay Feedback", juce::NormalisableRange<float>(0.0f, 0.90f, 0.001f), 0.38f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "reverbMix", "Reverb Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.22f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "reverbDecay", "Reverb Decay", juce::NormalisableRange<float>(0.3f, 12.0f, 0.01f, 0.45f), 2.4f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "reverbSize", "Reverb Size", juce::NormalisableRange<float>(0.4f, 1.6f, 0.001f), 1.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "reverbDamp", "Reverb Damping", juce::NormalisableRange<float>(1000.0f, 16000.0f, 1.0f, 0.45f), 6500.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "masterGain", "Master Gain", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.80f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "glueThresh", "Glue Threshold", juce::NormalisableRange<float>(-30.0f, 0.0f, 0.1f), -10.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "glueRatio", "Glue Ratio", juce::NormalisableRange<float>(1.5f, 10.0f, 0.1f), 3.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "glueMakeup", "Glue Makeup", juce::NormalisableRange<float>(0.0f, 12.0f, 0.1f), 1.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "limiterCeiling", "Limiter Ceiling", juce::NormalisableRange<float>(-6.0f, -0.1f, 0.05f), -0.3f));

    return { params.begin(), params.end() };
}

bool HyperION16AudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void HyperION16AudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    synth.setCurrentPlaybackSampleRate(sampleRate);
    driftEngine.prepare(sampleRate);

    SingleSuite::FX::PhaserEngine::Parameters pInit;
    pInit.mix = apvts.getRawParameterValue("phaserMix")->load();
    pInit.rateHz = apvts.getRawParameterValue("phaserRate")->load();
    pInit.sweep = apvts.getRawParameterValue("phaserDepth")->load();
    pInit.feedback = apvts.getRawParameterValue("phaserFeedback")->load();
    phaserEngine.setParameters(pInit);
    phaserEngine.prepare(sampleRate);

    chorusEngine.prepare(sampleRate);

    SingleSuite::FX::DelayEngine::Parameters dInit;
    dInit.timeMs = apvts.getRawParameterValue("delayTime")->load();
    dInit.feedback = apvts.getRawParameterValue("delayFeedback")->load();
    dInit.mix = apvts.getRawParameterValue("delayMix")->load();
    dInit.pingPong = true;
    delayEngine.setParameters(dInit);
    delayEngine.prepare(sampleRate);

    reverbEngine.prepare(sampleRate);
    ReverbParams rInit;
    rInit.decay = apvts.getRawParameterValue("reverbDecay")->load();
    rInit.size = apvts.getRawParameterValue("reverbSize")->load();
    rInit.damping = apvts.getRawParameterValue("reverbDamp")->load();
    reverbEngine.updateBlock(rInit);

    masterDynamics.prepare(sampleRate, samplesPerBlock);
}

void HyperION16AudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    const int numSamples = buffer.getNumSamples();
    if (buffer.getNumChannels() < 2 || numSamples == 0)
        return;

    if (auto* activePlayHead = getPlayHead()) {
        if (const auto pos = activePlayHead->getPosition()) {
            if (const auto bpm = pos->getBpm()) {
                if (*bpm > 10.0)
                    hostBpm.store(*bpm, std::memory_order_relaxed);
            }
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

    // 1. 16-Voice Polyphonic Synth Render
    synth.renderNextBlock(buffer, midiMessages, 0, numSamples);

    float chorusModOffset     = 0.0f;
    float delayModOffset      = 0.0f;
    float phaserModOffset     = 0.0f;
    float reverbModOffset     = 0.0f;
    float masterGainModOffset = 0.0f;
    const float anim1 = apvts.getRawParameterValue("animate1")->load();
    const float anim2 = apvts.getRawParameterValue("animate2")->load();
    const float mw    = modWheelValue.load(std::memory_order_relaxed);
    const float at    = aftertouchValue.load(std::memory_order_relaxed);

    for (int s = 0; s < 16; ++s) {
        const juce::String prefix = "mod" + juce::String(s + 1);
        const int src = static_cast<int>(apvts.getRawParameterValue(prefix + "Src")->load());
        const int dst = static_cast<int>(apvts.getRawParameterValue(prefix + "Dst")->load());
        const float amt = apvts.getRawParameterValue(prefix + "Amt")->load();
        if ((dst < 18 || dst > 22) || std::abs(amt) < 1.0e-5f)
            continue;

        float srcVal = 0.0f;
        if (src == 8) srcVal = mw;
        else if (src == 9) srcVal = at;
        else if (src == 11) srcVal = anim1;
        else if (src == 12) srcVal = anim2;
        else continue;

        if (dst == 18) chorusModOffset += srcVal * amt;
        else if (dst == 19) delayModOffset      += srcVal * amt;
        else if (dst == 20) phaserModOffset     += srcVal * amt;
        else if (dst == 21) reverbModOffset     += srcVal * amt;
        else if (dst == 22) masterGainModOffset += srcVal * amt;
    }

    // 2. Stereo Phaser
    SingleSuite::FX::PhaserEngine::Parameters phaserParams;
    phaserParams.mix      = std::clamp(apvts.getRawParameterValue("phaserMix")->load() + phaserModOffset, 0.0f, 1.0f);
    phaserParams.rateHz   = apvts.getRawParameterValue("phaserRate")->load();
    phaserParams.sweep    = apvts.getRawParameterValue("phaserDepth")->load();
    phaserParams.feedback = apvts.getRawParameterValue("phaserFeedback")->load();
    phaserEngine.setParameters(phaserParams);
    phaserEngine.process(buffer, 2);

    // 3. Stereo Chorus
    SingleSuite::FX::ChorusEngine::Parameters chorusParams;
    chorusParams.mix        = std::clamp(apvts.getRawParameterValue("chorusMix")->load() + chorusModOffset, 0.0f, 1.0f);
    chorusParams.rateHz     = apvts.getRawParameterValue("chorusRate")->load();
    chorusParams.depth      = apvts.getRawParameterValue("chorusDepth")->load();
    chorusParams.fourVoices = true;
    chorusEngine.setParameters(chorusParams);
    chorusEngine.process(buffer, 2);

    // 4. Stereo Ping-Pong Delay
    SingleSuite::FX::DelayEngine::Parameters delayParams;
    delayParams.timeMs   = apvts.getRawParameterValue("delayTime")->load();
    delayParams.feedback = apvts.getRawParameterValue("delayFeedback")->load();
    delayParams.mix      = std::clamp(apvts.getRawParameterValue("delayMix")->load() + delayModOffset, 0.0f, 1.0f);
    delayParams.pingPong = true;
    delayEngine.setParameters(delayParams);
    delayEngine.process(buffer, 2);

    // 5. FDN8 Stereo Reverb (dry/wet blend)
    const float revMix = std::clamp(apvts.getRawParameterValue("reverbMix")->load() + reverbModOffset, 0.0f, 1.0f);
    ReverbParams revParams;
    revParams.decay   = apvts.getRawParameterValue("reverbDecay")->load();
    revParams.size    = apvts.getRawParameterValue("reverbSize")->load();
    revParams.damping = apvts.getRawParameterValue("reverbDamp")->load();
    reverbEngine.updateBlock(revParams);

    float* chL = buffer.getWritePointer(0);
    float* chR = buffer.getWritePointer(1);
    for (int i = 0; i < numSamples; ++i) {
        const float dryL = chL[i];
        const float dryR = chR[i];
        float wetL = 0.0f;
        float wetR = 0.0f;
        reverbEngine.processSample(dryL, dryR, wetL, wetR);
        chL[i] = dryL + (wetL - dryL) * revMix;
        chR[i] = dryR + (wetR - dryR) * revMix;
    }

    // 6. Master Gain
    const float effMasterGain = std::clamp(
        apvts.getRawParameterValue("masterGain")->load() + masterGainModOffset, 0.0f, 1.5f);
    buffer.applyGain(effMasterGain);

    // 7. Mastering Output Glue Compressor + 4x True-Peak Brickwall Limiter
    Redtails::Synth::MasterDynamicsStage::Parameters dynParams;
    dynParams.glueThresholdDb  = apvts.getRawParameterValue("glueThresh")->load();
    dynParams.glueRatio        = apvts.getRawParameterValue("glueRatio")->load();
    dynParams.glueMakeupDb     = apvts.getRawParameterValue("glueMakeup")->load();
    dynParams.limiterCeilingDb = apvts.getRawParameterValue("limiterCeiling")->load();
    masterDynamics.setParameters(dynParams);
    masterDynamics.process(buffer);

    // 8. Publish stereo peak & gain-reduction telemetry to UI meters
    peakLeft.store(buffer.getMagnitude(0, 0, numSamples), std::memory_order_relaxed);
    peakRight.store(buffer.getMagnitude(1, 0, numSamples), std::memory_order_relaxed);
    gainReductionDb.store(masterDynamics.getLastGainReductionDb(), std::memory_order_relaxed);
}

void HyperION16AudioProcessor::setCurrentProgram(int index) {
    loadFactoryPreset(index);
}

const juce::String HyperION16AudioProcessor::getProgramName(int index) {
    return factoryPresets.getPresetName(index);
}

void HyperION16AudioProcessor::loadFactoryPreset(int index) {
    const int numPresets = factoryPresets.getNumPresets();
    if (numPresets <= 0)
        return;

    const int clamped = std::clamp(index, 0, numPresets - 1);
    currentProgramIndex = clamped;
    factoryPresets.applyPreset(clamped, apvts);
    activePresetName = factoryPresets.getPresetName(clamped);
}

Redtails::Synth::PatchTranslator::TranslationResult HyperION16AudioProcessor::importExternalPatchFile(const juce::File& file) {
    auto res = Redtails::Synth::PatchTranslator::importFromFile(file, apvts);
    if (res.success && res.presetName.isNotEmpty())
        activePresetName = res.presetName;
    return res;
}

bool HyperION16AudioProcessor::saveNativePresetFile(const juce::File& file, const juce::String& presetName) {
    const juce::String effectiveName = presetName.trim().isNotEmpty()
        ? presetName.trim()
        : file.getFileNameWithoutExtension();

    if (Redtails::Synth::PatchTranslator::exportNativeH16(file, effectiveName, apvts)) {
        activePresetName = effectiveName;
        return true;
    }
    return false;
}

Redtails::Synth::PatchTranslator::BatchResult HyperION16AudioProcessor::batchConvertPatchFiles(
    const juce::Array<juce::File>& files,
    const juce::File& outputDir)
{
    return Redtails::Synth::PatchTranslator::batchConvertToH16(files, outputDir, apvts);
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
    state.setProperty("activePresetName", activePresetName, nullptr);
    state.setProperty("currentProgramIndex", currentProgramIndex, nullptr);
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
        const auto savedPreset = tree.getProperty("activePresetName").toString();
        if (savedPreset.isNotEmpty())
            activePresetName = savedPreset;
        currentProgramIndex = static_cast<int>(tree.getProperty("currentProgramIndex", 0));
        apvts.replaceState(tree);
    }
}

juce::AudioProcessorEditor* HyperION16AudioProcessor::createEditor() {
    return new HyperION16AudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new HyperION16AudioProcessor();
}