#pragma once
#include <cmath>
#include <cstdint>
#include <algorithm>

namespace Redtails::Synth {

enum class SubWaveform : int { Square = 0, Triangle = 1, Sine = 2 };

class SubNoiseRingMod {
public:
    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(1.0, newSampleRate);
        invSampleRate = 1.0 / sampleRate;
        reset();
    }

    void reset(uint32_t seed = 0x9E3779B9u) noexcept {
        subPhase = 0.0;
        rngState = (seed == 0) ? 0x9E3779B9u : seed;
        noiseLp = 0.0f;
        noiseHp = 0.0f;
    }

    // Sub-oscillator (-1 or -2 octaves below fundamental)
    inline float processSub(float freqHz, int octaveDown, SubWaveform wave) noexcept {
        const double div = (octaveDown >= 2) ? 0.25 : 0.5;
        subPhase += static_cast<double>(freqHz) * div * invSampleRate;
        if (subPhase >= 1.0) subPhase -= 1.0;

        if (wave == SubWaveform::Square)
            return (subPhase < 0.5) ? 1.0f : -1.0f;

        if (wave == SubWaveform::Sine)
            return std::sin(static_cast<float>(subPhase * 6.28318530717958647692));

        // Triangle
        return 1.0f - 4.0f * static_cast<float>(std::abs(subPhase - 0.5));
    }

    // Color: -1.0 = dark/brown LP, 0.0 = white, +1.0 = bright/metallic HP
    inline float processNoise(float colorNeg1ToPos1) noexcept {
        // Xorshift32 white noise in [-1, 1]
        uint32_t x = rngState;
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        rngState = x;
        const float white = (static_cast<float>(x) * 4.65661287e-10f) - 1.0f;

        const float c = std::clamp(colorNeg1ToPos1, -1.0f, 1.0f);
        if (c < 0.0f) {
            const float amt = -c;
            const float alpha = 0.02f + (1.0f - amt) * 0.45f;
            noiseLp += alpha * (white - noiseLp);
            return white * (1.0f - amt) + noiseLp * amt * 1.8f;
        }
        if (c > 0.0f) {
            const float alpha = 0.05f + c * 0.55f;
            noiseHp += alpha * (white - noiseHp);
            const float hp = white - noiseHp;
            return white * (1.0f - c) + hp * c * 1.4f;
        }
        return white;
    }

    // Pre-filter Ring Modulator (Osc 1 x Osc 2)
    static inline float mixWithRingMod(float osc1, float osc2, float ringModMix01) noexcept {
        const float m = std::clamp(ringModMix01, 0.0f, 1.0f);
        const float ring = osc1 * osc2;
        return (osc1 + osc2) * (1.0f - 0.5f * m) + ring * m;
    }

private:
    double sampleRate = 44100.0;
    double invSampleRate = 1.0 / 44100.0;
    double subPhase = 0.0;
    uint32_t rngState = 0x9E3779B9u;
    float noiseLp = 0.0f;
    float noiseHp = 0.0f;
};

} // namespace Redtails::Synth
