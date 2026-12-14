#pragma once
#include <array>
#include <cmath>
#include <algorithm>
#include <cstdint>

namespace Redtails::Synth {

// =========================================================================
// Per-Voice Analog Component Tolerance & Thermal Drift Engine
// Models OB-6 / Jupiter-8 / Diva analog voice card variances:
//  - Static per-voice calibration offsets (pitch cents, cutoff ratio, env speed)
//  - Slow thermal brownian LFO wander per voice
//  - Per-voice stereo voice-card pan spread
// =========================================================================
class AnalogDriftEngine {
public:
    static constexpr int kMaxVoices = 16;

    struct VoiceCalibration {
        double staticPitchSemis = 0.0;   // Static VCO trimmer offset (-0.18 to +0.18 semitones)
        float  staticCutoffMult = 1.0f;  // Static VCF capacitor tolerance (0.90 to 1.10)
        float  staticEnvMult    = 1.0f;  // Envelope RC timing variance (0.92 to 1.08)
        float  panPosition      = 0.0f;  // Voice-card stereo pan (-1.0 to +1.0)
        double driftPhase       = 0.0;   // Thermal wander oscillator phase
        double driftRateHz      = 0.12;  // Unique slow thermal rate per voice
    };

    AnalogDriftEngine() {
        // Deterministic golden-ratio & LCG voice card tolerances so voice dispersion is musical
        static constexpr double kGolden = 0.6180339887498949;
        for (int v = 0; v < kMaxVoices; ++v) {
            const auto uv = static_cast<size_t>(v);
            const double h1 = std::fmod(static_cast<double>(v + 1) * kGolden, 1.0) * 2.0 - 1.0;
            const double h2 = std::fmod(static_cast<double>(v + 5) * kGolden * 1.7, 1.0) * 2.0 - 1.0;
            const double h3 = std::fmod(static_cast<double>(v + 9) * kGolden * 2.3, 1.0) * 2.0 - 1.0;

            // Alternating L/R voice card panning (OB-6 / Jupiter-8 stereo voice allocation)
            const float sign = (v % 2 == 0) ? -1.0f : 1.0f;
            // Normalize across 8 voices per part (4 L/R pairs) so stereo spread reaches full +/-1.0
            const float pairIdx = static_cast<float>((v % 8) / 2);
            const float magnitude = 0.15f + 0.85f * (pairIdx / 3.0f);

            voices[uv].staticPitchSemis = h1 * 0.16;               // up to +/- 16 cents at 100% Vintage
            voices[uv].staticCutoffMult = 1.0f + static_cast<float>(h2) * 0.11f;
            voices[uv].staticEnvMult    = 1.0f + static_cast<float>(h3) * 0.08f;
            voices[uv].panPosition      = sign * magnitude;
            voices[uv].driftPhase       = std::fmod(static_cast<double>(v) * 0.37, 1.0);
            voices[uv].driftRateHz      = 0.07 + 0.11 * std::fmod(static_cast<double>(v) * kGolden, 1.0);
        }
    }

    void prepare(double sampleRate) noexcept {
        invSampleRate = 1.0 / std::max(8000.0, sampleRate);
    }

    float getPanPosition(int voiceIndex) const noexcept {
        const auto uv = static_cast<size_t>(std::clamp(voiceIndex, 0, kMaxVoices - 1));
        return voices[uv].panPosition;
    }

    // Advances thermal drift once per block and returns instantaneous voice offsets
    struct VoiceOffsets {
        double pitchSemis = 0.0;
        float  cutoffMult = 1.0f;
        float  envMult    = 1.0f;
        float  gainL      = 0.7071f;
        float  gainR      = 0.7071f;
    };

    VoiceOffsets computeVoiceOffsets(int voiceIndex,
                                     int numSamples,
                                     float vintageAmount,
                                     float voiceSpreadAmount) noexcept
    {
        const auto uv = static_cast<size_t>(std::clamp(voiceIndex, 0, kMaxVoices - 1));
        auto& vc = voices[uv];

        const float vint = std::clamp(vintageAmount, 0.0f, 1.0f);
        const float sprd = std::clamp(voiceSpreadAmount, 0.0f, 1.0f);

        vc.driftPhase += vc.driftRateHz * static_cast<double>(numSamples) * invSampleRate;
        if (vc.driftPhase >= 1.0)
            vc.driftPhase -= std::floor(vc.driftPhase);

        const double twoPi = 6.28318530717958647692;
        const double thermalA = std::sin(twoPi * vc.driftPhase);
        const double thermalB = std::cos(twoPi * vc.driftPhase * 1.618);

        VoiceOffsets out;
        out.pitchSemis = static_cast<double>(vint) * (vc.staticPitchSemis + thermalA * 0.09);
        out.cutoffMult = 1.0f + vint * ((vc.staticCutoffMult - 1.0f) + static_cast<float>(thermalB) * 0.05f);
        out.envMult    = 1.0f + vint * (vc.staticEnvMult - 1.0f);

        // Equal-power stereo pan law for per-voice stereo width
        const float pan = std::clamp(vc.panPosition * sprd, -1.0f, 1.0f);
        const float angle = (pan + 1.0f) * 0.78539816f; // [0 .. pi/2]
        out.gainL = std::cos(angle);
        out.gainR = std::sin(angle);

        return out;
    }

private:
    double invSampleRate = 1.0 / 48000.0;
    std::array<VoiceCalibration, kMaxVoices> voices;
};

} // namespace Redtails::Synth
