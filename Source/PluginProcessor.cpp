#include "HyperionUnisonEngine.h"
#include "WavetableOscillator.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

namespace hyperion16::plugin {

// Voice count options and unison mode labels exposed to the host/UI.
// Applies across all oscillator waveforms and supports 1, 3, 5, 7, ... voices.
inline const std::vector<std::string>& getUnisonVoiceChoices() {
    static const std::vector<std::string> kChoices = {
        "1 Voice",
        "3 Voices",
        "5 Voices",
        "7 SuperSaw",
        "9 Voices",
        "11 Voices",
        "13 Voices",
        "15 Voices"
    };
    return kChoices;
}

inline int voiceChoiceIndexToCount(int choiceIdx) noexcept {
    static constexpr int kCounts[] = { 1, 3, 5, 7, 9, 11, 13, 15 };
    const int clamped = std::clamp(choiceIdx, 0, static_cast<int>(sizeof(kCounts) / sizeof(kCounts[0])) - 1);
    return kCounts[clamped];
}

struct SynthParams {
    int voiceChoiceIndex = 3; // Default "7 SuperSaw"
    unison::UnisonMode unisonMode = unison::UnisonMode::SzaboSuperSaw;
    WavetableOscillator::WaveformType waveform = WavetableOscillator::WaveformType::Saw;
    double detune = 0.5;               // [0.0, 1.0]
    double mix = 0.65;                 // [0.0, 1.0] (center vs. side balance)
    double stereoWidth = 0.85;         // [0.0, 1.0]
    bool randomizePhaseOnNote = true;  // Szabo free-running/random phase per note trigger
    bool enableFundamentalHpf = true;  // Pitch-tracked HPF at fundamental
    double hpfCutoffMultiplier = 1.0;  // Cutoff ratio relative to fundamental f0
};

class HyperionOscillatorProcessor {
public:
    void prepareToPlay(double sampleRate) noexcept {
        sampleRate_ = std::max(1.0, sampleRate);
        osc1_.prepare(sampleRate_);
        osc2_.prepare(sampleRate_);
        osc3_.prepare(sampleRate_);
        applyParameters(params_);
    }

    void updateParameters(const SynthParams& newParams) noexcept {
        params_ = newParams;
        applyParameters(params_);
    }

    void noteOn(double freqHz, uint32_t seed = 0) noexcept {
        osc1_.startNote(freqHz, seed);
        osc2_.startNote(freqHz, seed ? (seed ^ 0x9E3779B9u) : 0u);
        osc3_.startNote(freqHz, seed ? (seed ^ 0x85EBCA6Bu) : 0u);
    }

    void processBlock(double baseFreqHz, int numSamples, std::vector<double>& leftOut, std::vector<double>& rightOut) {
        if (static_cast<int>(leftOut.size()) < numSamples) {
            leftOut.resize(static_cast<size_t>(numSamples), 0.0);
        }
        if (static_cast<int>(rightOut.size()) < numSamples) {
            rightOut.resize(static_cast<size_t>(numSamples), 0.0);
        }

        for (int i = 0; i < numSamples; ++i) {
            double l1 = 0.0, r1 = 0.0;
            double l2 = 0.0, r2 = 0.0;
            double l3 = 0.0, r3 = 0.0;

            osc1_.processSample(baseFreqHz, 1.0, l1, r1);
            osc2_.processSample(baseFreqHz, 1.0, l2, r2);
            osc3_.processSample(baseFreqHz, 1.0, l3, r3);

            leftOut[static_cast<size_t>(i)]  = 0.6 * l1 + 0.2 * l2 + 0.2 * l3;
            rightOut[static_cast<size_t>(i)] = 0.6 * r1 + 0.2 * r2 + 0.2 * r3;
        }
    }

private:
    double sampleRate_ = 44100.0;
    SynthParams params_{};
    WavetableOscillator osc1_;
    WavetableOscillator osc2_;
    WavetableOscillator osc3_;

    void applyParameters(const SynthParams& p) noexcept {
        const int voices = voiceChoiceIndexToCount(p.voiceChoiceIndex);
        osc1_.setWaveform(p.waveform);
        osc2_.setWaveform(p.waveform);
        osc3_.setWaveform(p.waveform);

        osc1_.setUnisonParameters(
            voices,
            p.unisonMode,
            p.detune,
            p.mix,
            p.stereoWidth,
            p.randomizePhaseOnNote,
            p.enableFundamentalHpf,
            p.hpfCutoffMultiplier);

        // Keep osc2 and osc3 available for multi-oscillator layering; apply unison to all
        // so any waveform and voice count behaves consistently.
        osc2_.setUnisonParameters(
            voices,
            p.unisonMode,
            p.detune * 0.5,
            p.mix,
            p.stereoWidth * 0.75,
            p.randomizePhaseOnNote,
            p.enableFundamentalHpf,
            p.hpfCutoffMultiplier);

        osc3_.setUnisonParameters(
            voices,
            p.unisonMode,
            p.detune * 0.25,
            p.mix,
            p.stereoWidth * 0.5,
            p.randomizePhaseOnNote,
            p.enableFundamentalHpf,
            p.hpfCutoffMultiplier);
    }
};

} // namespace hyperion16::plugin
