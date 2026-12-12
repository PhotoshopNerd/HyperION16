#pragma once
#include <array>
#include <atomic>
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace Redtails::Synth {

/**
 * Authentic Adam Szabo (2010) JP-8000 SuperSaw & 9-Voice HyperSaw Engine
 * Implements:
 *  1. Szabo 11th-order detune polynomial (Horner's method)
 *  2. Asymmetric fractional frequency offsets (7-voice JP-8000 + quadratic-extrapolated 9-voice HyperSaw)
 *  3. Szabo linear center / parabolic side mix curves with RMS gain compensation
 *  4. Pitch-tracked 2-pole ZDF Butterworth high-pass filter (fc = fundamental f0)
 *  5. Lock-free xorshift32 per-note phase randomization
 */
struct HyperionUnisonEngine {
    static constexpr int kMaxUnisonVoices = 9;

    // Ordering: Center (0), Pair 1 (1,2), Pair 2 (3,4), Pair 3 (5,6), Pair 4 HyperSaw (7,8)
    // Indices 0..6 are exact Adam Szabo Table 1 ratios; indices 7..8 are quadratic-extrapolated HyperSaw wings
    static constexpr std::array<double, kMaxUnisonVoices> kDetuneOffsets = {
         0.0,
        -0.01952356,  0.01991221,   // Pair 1 (3-voice core)
        -0.06288439,  0.06216538,   // Pair 2 (5-voice core)
        -0.11002313,  0.10745242,   // Pair 3 (7-voice JP-8000 SuperSaw)
        -0.17677612,  0.17101577    // Pair 4 (9-voice HyperSaw)
    };

    // Alternating stereo pan positions expanding outward from center
    static constexpr std::array<float, kMaxUnisonVoices> kPanPositions = {
         0.0f,
        -0.35f,  0.35f,
        -0.65f,  0.65f,
        -0.88f,  0.88f,
        -1.00f,  1.00f
    };

    // Szabo 11th-order detune curve polynomial evaluated via Horner's method
    static inline double evaluateDetuneCurve(float detuneKnob) noexcept {
        const double x = std::clamp(static_cast<double>(detuneKnob), 0.0, 1.0);
        if (x <= 1.0e-6)
            return 0.0;

        // Exact coefficients from Adam Szabo (2010), Section 3.1, p. 12
        double y = 10028.7312891634;
        y = y * x - 50818.8652045924;
        y = y * x + 111363.4808729368;
        y = y * x - 138150.6761080548;
        y = y * x + 106649.6679158292;
        y = y * x - 53046.9642751875;
        y = y * x + 17019.9518580080;
        y = y * x - 3425.0836591318;
        y = y * x + 404.2703938388;
        y = y * x - 24.1878824391;
        y = y * x + 0.6717417634;
        y = y * x + 0.0030115596;

        // Smoothly fade out the 0.00301156 polynomial constant floor near x = 0
        if (x < 0.02)
            y *= (x / 0.02);

        return std::clamp(y, 0.0, 1.0);
    }

    // Szabo Section 3.2 Mix Curves (Center: linear, Sides: parabolic)
    static inline void evaluateMixGains(float mixKnob, float& centerGain, float& sideGain) noexcept {
        const float m = std::clamp(mixKnob, 0.0f, 1.0f);
        centerGain = std::max(0.0f, -0.55366f * m + 0.99785f);
        sideGain   = std::max(0.0f, -0.73764f * m * m + 1.2841f * m + 0.044372f);
    }

    // Lock-free per-instance xorshift32 PRNG for free-running / randomized note-on phases
    struct PhasePRNG {
        uint32_t state = 0xA341316Cu;

        PhasePRNG() noexcept {
            static std::atomic<uint32_t> sCounter { 0x9E3779B9u };
            const uint32_t seed = sCounter.fetch_add(0x7F4A7C15u, std::memory_order_relaxed);
            state = (seed != 0u) ? seed : 0xA341316Cu;
        }

        inline double nextPhase01() noexcept {
            uint32_t x = state;
            x ^= x << 13;
            x ^= x >> 17;
            x ^= x << 5;
            state = x;
            return static_cast<double>(x >> 8) * (1.0 / 16777216.0);
        }
    };

    // Stereo 2-pole ZDF Butterworth High-Pass Filter (Q = 0.7071) pitch-tracked to f0
    struct PitchTrackedHPF {
        static constexpr float kPi = 3.14159265358979323846f;
        static constexpr float kDamping = 1.4142135623730951f; // 1 / Q for Butterworth (Q = 0.7071)

        float ic1L = 0.0f, ic2L = 0.0f;
        float ic1R = 0.0f, ic2R = 0.0f;
        float g = 0.01f, a1 = 0.99f, a2 = 0.01f, a3 = 0.0001f;
        double lastCutoffHz = -1.0;

        void reset() noexcept {
            ic1L = ic2L = 0.0f;
            ic1R = ic2R = 0.0f;
        }

        inline void setCutoff(double cutoffHz, double sampleRate) noexcept {
            if (std::abs(cutoffHz - lastCutoffHz) < 0.05)
                return;

            lastCutoffHz = cutoffHz;
            const double clampedHz = std::clamp(cutoffHz, 15.0, sampleRate * 0.42);
            g  = static_cast<float>(std::tan(static_cast<double>(kPi) * clampedHz / sampleRate));
            a1 = 1.0f / (1.0f + g * (g + kDamping));
            a2 = g * a1;
            a3 = g * a2;
        }

        inline void processStereo(float& inL, float& inR) noexcept {
            const float v3L = inL - ic2L;
            const float v1L = a1 * ic1L + a2 * v3L;
            const float v2L = ic2L + a2 * ic1L + a3 * v3L;
            ic1L = 2.0f * v1L - ic1L;
            ic2L = 2.0f * v2L - ic2L;
            inL  = inL - kDamping * v1L - v2L;

            const float v3R = inR - ic2R;
            const float v1R = a1 * ic1R + a2 * v3R;
            const float v2R = ic2R + a2 * ic1R + a3 * v3R;
            ic1R = 2.0f * v1R - ic1R;
            ic2R = 2.0f * v2R - ic2R;
            inR  = inR - kDamping * v1R - v2R;
        }
    };
};

} // namespace Redtails::Synth
