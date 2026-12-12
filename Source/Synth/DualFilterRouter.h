#pragma once
#include <JuceHeader.h>
#include <array>
#include <cmath>
#include <algorithm>
#include "ZDFFilter.h"
#include "VoiceSaturation.h"

namespace Redtails::Synth {

enum class FilterRoutingMode : int {
    Serial = 0,   // (Osc1 + Osc2) -> Filter 1 -> Filter 2
    Parallel = 1, // (Osc1 + Osc2) -> [Filter 1 || Filter 2] -> Balance
    Split = 2     // Osc1 -> Filter 1, Osc2 -> Filter 2
};

// Lightweight interpolated Comb Filter (Positive & Negative feedback)
class CombFilter {
public:
    static constexpr int kMaxDelaySamples = 4096;

    void prepare(double sr) noexcept {
        sampleRate = std::max(1.0, sr);
        reset();
    }

    void reset() noexcept {
        buffer.fill(0.0f);
        writePos = 0;
        dampState = 0.0f;
    }

    inline float processSample(float x, float freqHz, float feedbackNeg1ToPos1, float damping01 = 0.25f) noexcept {
        const float delaySamples = std::clamp(
            static_cast<float>(sampleRate) / std::max(20.0f, freqHz),
            2.0f, static_cast<float>(kMaxDelaySamples - 2));

        float readPos = static_cast<float>(writePos) - delaySamples;
        if (readPos < 0.0f) readPos += static_cast<float>(kMaxDelaySamples);

        const int idx0 = static_cast<int>(readPos);
        const int idx1 = (idx0 + 1) & (kMaxDelaySamples - 1);
        const float frac = readPos - static_cast<float>(idx0);

        const float delayed = buffer[idx0] + frac * (buffer[idx1] - buffer[idx0]);

        // 1-pole HF damping in feedback loop
        dampState += (1.0f - damping01 * 0.85f) * (delayed - dampState);
        const float fb = std::clamp(feedbackNeg1ToPos1, -0.98f, 0.98f);

        // Soft-limit feedback to prevent runaway self-oscillation
        const float out = x + std::tanh(dampState * fb);
        buffer[writePos] = out;
        writePos = (writePos + 1) & (kMaxDelaySamples - 1);
        return out;
    }

private:
    double sampleRate = 44100.0;
    std::array<float, kMaxDelaySamples> buffer {};
    int writePos = 0;
    float dampState = 0.0f;
};

// 3-Formant Parallel Bandpass Vowel Filter (morphs A -> E -> I -> O -> U)
class VowelFilter {
public:
    void prepare(double sr) noexcept {
        sampleRate = std::max(1.0, sr);
        reset();
    }

    void reset() noexcept {
        for (auto& s : z1) s = 0.0f;
        for (auto& s : z2) s = 0.0f;
    }

    // morph01: 0.0=A, 0.25=E, 0.5=I, 0.75=O, 1.0=U
    inline float processSample(float x, float morph01, float resonance01) noexcept {
        static constexpr float kFormants[5][3] = {
            { 730.0f, 1090.0f, 2440.0f }, // A
            { 530.0f, 1840.0f, 2480.0f }, // E
            { 270.0f, 2290.0f, 3010.0f }, // I
            { 570.0f,  840.0f, 2410.0f }, // O
            { 300.0f,  870.0f, 2240.0f }  // U
        };

        const float scaled = std::clamp(morph01, 0.0f, 1.0f) * 4.0f;
        const int i0 = std::min(3, static_cast<int>(scaled));
        const float frac = scaled - static_cast<float>(i0);
        const float q = 4.0f + std::clamp(resonance01, 0.0f, 1.0f) * 14.0f;

        float sum = 0.0f;
        for (int b = 0; b < 3; ++b) {
            const float f = kFormants[i0][b] + frac * (kFormants[i0 + 1][b] - kFormants[i0][b]);
            const float g = std::tan(3.14159265f * std::min(f, static_cast<float>(sampleRate) * 0.42f)
                                     / static_cast<float>(sampleRate));
            const float k = 1.0f / q;
            const float a1 = 1.0f / (1.0f + g * (g + k));
            const float a2 = g * a1;
            const float a3 = g * a2;

            const float v3 = x - z2[b];
            const float v1 = a1 * z1[b] + a2 * v3;
            const float v2 = z2[b] + a2 * z1[b] + a3 * v3;
            z1[b] = 2.0f * v1 - z1[b];
            z2[b] = 2.0f * v2 - z2[b];

            sum += v1; // Bandpass tap
        }
        return sum * 0.7f;
    }

private:
    double sampleRate = 44100.0;
    std::array<float, 3> z1 {};
    std::array<float, 3> z2 {};
};

} // namespace Redtails::Synth
