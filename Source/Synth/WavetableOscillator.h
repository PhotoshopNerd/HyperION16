#pragma once
#include "WavetableData.h"
#include "HyperionUnisonEngine.h"
#include <array>
#include <cmath>
#include <algorithm>

namespace Redtails::Synth {

class WavetableOscillator {
public:
    static constexpr int kMaxUnisonVoices = HyperionUnisonEngine::kMaxUnisonVoices;

    WavetableOscillator() {
        recomputeUnisonCache();
        randomizePhases();
    }

    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(1.0, newSampleRate);
        invSampleRate = 1.0 / sampleRate;
        hpf.reset();
        hpf.lastCutoffHz = -1.0;
        randomizePhases();
    }

    // Legacy deterministic phase reset (kept for API compatibility / Osc2 / Osc3)
    void resetPhases(double basePhase = 0.0) noexcept {
        static constexpr double kGoldenStep = 0.3819660112501051;
        for (int v = 0; v < kMaxUnisonVoices; ++v) {
            phases[static_cast<size_t>(v)] = std::fmod(basePhase + static_cast<double>(v) * kGoldenStep, 1.0);
        }
        hpf.reset();
    }

    // Adam Szabo Section 3.4: Free-running / strictly random phase per oscillator on note-on
    void randomizePhases() noexcept {
        for (int v = 0; v < kMaxUnisonVoices; ++v) {
            phases[static_cast<size_t>(v)] = prng.nextPhase01();
        }
        hpf.reset();
    }

    void setFrequency(double hz) noexcept {
        baseFreqHz = std::clamp(hz, 1.0, sampleRate * 0.48);
    }

    void setMorphPosition(float normalizedPos) noexcept {
        morphPos = std::clamp(normalizedPos, 0.0f, 1.0f);
    }

    // Default mixAmount = 0.75f preserves 3-arg backwards compatibility (classic JP-8000 sweet spot)
    void setUnison(int numVoices, float detuneAmount, float stereoSpread, float mixAmount = 0.75f) noexcept {
        const int clampedVoices   = std::clamp(numVoices, 1, kMaxUnisonVoices);
        const float clampedDetune = std::clamp(detuneAmount, 0.0f, 1.0f);
        const float clampedSpread = std::clamp(stereoSpread, 0.0f, 1.0f);
        const float clampedMix    = std::clamp(mixAmount, 0.0f, 1.0f);

        if (clampedVoices == unisonVoices
            && std::abs(clampedDetune - unisonDetune) < 1.0e-6f
            && std::abs(clampedSpread - unisonSpread) < 1.0e-6f
            && std::abs(clampedMix    - unisonMix)    < 1.0e-6f)
        {
            return;
        }

        unisonVoices = clampedVoices;
        unisonDetune = clampedDetune;
        unisonSpread = clampedSpread;
        unisonMix    = clampedMix;
        recomputeUnisonCache();
    }

    inline void processSample(const WavetableSet& table, float& outL, float& outR) noexcept {
        processSampleModulated(table, 1.0, 0.0f, outL, outR);
    }

    inline void processSampleModulated(const WavetableSet& table,
                                       double freqMultiplier,
                                       float morphOffset,
                                       float& outL,
                                       float& outR) noexcept
    {
        const int numFrames = table.getNumFrames();
        if (numFrames <= 0) {
            outL = outR = 0.0f;
            return;
        }

        const float effMorph = std::clamp(morphPos + morphOffset, 0.0f, 1.0f);
        const double effFreqHz = std::clamp(baseFreqHz * freqMultiplier, 1.0, sampleRate * 0.48);

        const float scaledFrame = effMorph * static_cast<float>(std::max(0, numFrames - 1));
        const int frameA = std::clamp(static_cast<int>(scaledFrame), 0, numFrames - 1);
        const int frameB = std::min(frameA + 1, numFrames - 1);
        const float frameFrac = scaledFrame - static_cast<float>(frameA);
        const bool morphFrames = (frameFrac > 1.0e-5f);

        const auto& fA = table.frames[static_cast<size_t>(frameA)];
        const auto& fB = table.frames[static_cast<size_t>(frameB)];

        const double basePhaseInc = std::min(0.48, effFreqHz * invSampleRate);

        if (unisonVoices <= 1) {
            const float sample = readBandLimitedSample(fA, fB, frameFrac, morphFrames, basePhaseInc, phases[0]);
            phases[0] += basePhaseInc;
            if (phases[0] >= 1.0) phases[0] -= 1.0;

            outL = sample;
            outR = sample;
            return;
        }

        float sumL = 0.0f;
        float sumR = 0.0f;

        for (int v = 0; v < unisonVoices; ++v) {
            const auto uv = static_cast<size_t>(v);
            const double phaseInc = std::min(0.48, basePhaseInc * detuneMults[uv]);

            // Per-voice mip selection guarantees zero aliasing even at +273 cents (9-voice HyperSaw max)
            const float s = readBandLimitedSample(fA, fB, frameFrac, morphFrames, phaseInc, phases[uv]);
            phases[uv] += phaseInc;
            if (phases[uv] >= 1.0) phases[uv] -= 1.0;

            sumL += s * voiceGainL[uv];
            sumR += s * voiceGainR[uv];
        }

        outL = sumL * unisonOutScale;
        outR = sumR * unisonOutScale;

        // Adam Szabo Section 3.3: Pitch-tracked high-pass filter at fundamental f0
        hpf.setCutoff(effFreqHz, sampleRate);
        hpf.processStereo(outL, outR);
    }

private:
    void recomputeUnisonCache() noexcept {
        const double detuneScale = HyperionUnisonEngine::evaluateDetuneCurve(unisonDetune);

        float centerGain = 1.0f;
        float sideGain   = 0.0f;
        if (unisonVoices > 1) {
            HyperionUnisonEngine::evaluateMixGains(unisonMix, centerGain, sideGain);
        }

        double energySumSq = 0.0;
        for (int v = 0; v < kMaxUnisonVoices; ++v) {
            const auto uv = static_cast<size_t>(v);
            detuneMults[uv] = std::max(0.1, 1.0 + HyperionUnisonEngine::kDetuneOffsets[uv] * detuneScale);

            const float voiceMix = (v == 0) ? centerGain : sideGain;
            const float pan = HyperionUnisonEngine::kPanPositions[uv] * unisonSpread;

            // Constant-power pan law scaled by Szabo mix gain
            const float angle = (pan + 1.0f) * 0.7853981633974483f; // pi/4
            voiceGainL[uv] = voiceMix * std::cos(angle);
            voiceGainR[uv] = voiceMix * std::sin(angle);

            if (v < unisonVoices) {
                energySumSq += static_cast<double>(voiceMix * voiceMix);
            }
        }

        // RMS normalization keeps perceived loudness steady across 1, 3, 5, 7, and 9 voices
        const float rms = static_cast<float>(std::sqrt(std::max(0.25, energySumSq)));
        unisonOutScale = (unisonVoices > 1) ? (1.15f / rms) : 1.0f;
    }

    static inline float readBandLimitedSample(const WavetableFrame& fA,
                                              const WavetableFrame& fB,
                                              float frameFrac,
                                              bool morphFrames,
                                              double phaseInc,
                                              double phase) noexcept
    {
        const double scaledInc = std::max(1.0, phaseInc * static_cast<double>(kTableSize));
        const float exactMip = std::clamp(static_cast<float>(std::log2(scaledInc)),
                                          0.0f,
                                          static_cast<float>(kNumMipLevels - 1));
        const int mip0 = static_cast<int>(exactMip);
        const int mip1 = std::min(mip0 + 1, kNumMipLevels - 1);
        const float mipFrac = exactMip - static_cast<float>(mip0);

        const float a0 = readCubicTable(fA.mipLevels[static_cast<size_t>(mip0)], phase);
        const float a1 = readCubicTable(fA.mipLevels[static_cast<size_t>(mip1)], phase);
        const float sampleA = a0 + (a1 - a0) * mipFrac;

        if (!morphFrames)
            return sampleA;

        const float b0 = readCubicTable(fB.mipLevels[static_cast<size_t>(mip0)], phase);
        const float b1 = readCubicTable(fB.mipLevels[static_cast<size_t>(mip1)], phase);
        const float sampleB = b0 + (b1 - b0) * mipFrac;

        return sampleA + (sampleB - sampleA) * frameFrac;
    }

    static inline float readCubicTable(const std::array<float, kPaddedSize>& table, double phase) noexcept {
        const double pos = phase * static_cast<double>(kTableSize);
        const int idx = static_cast<int>(pos) & kTableMask;
        const float frac = static_cast<float>(pos - std::floor(pos));

        const int idxPrev = (idx - 1) & kTableMask;
        const float y0 = table[static_cast<size_t>(idxPrev)];
        const float y1 = table[static_cast<size_t>(idx)];
        const float y2 = table[static_cast<size_t>(idx + 1)];
        const float y3 = table[static_cast<size_t>(idx + 2)];

        const float c0 = y1;
        const float c1 = 0.5f * (y2 - y0);
        const float c2 = y0 - 2.5f * y1 + 2.0f * y2 - 0.5f * y3;
        const float c3 = 0.5f * (y3 - y0) + 1.5f * (y1 - y2);

        return ((c3 * frac + c2) * frac + c1) * frac + c0;
    }

    double sampleRate = 48000.0;
    double invSampleRate = 1.0 / 48000.0;
    double baseFreqHz = 440.0;
    float morphPos = 0.0f;

    int unisonVoices = 1;
    float unisonDetune = 0.25f;
    float unisonSpread = 0.75f;
    float unisonMix = 0.75f;
    float unisonOutScale = 1.0f;

    HyperionUnisonEngine::PhasePRNG prng;
    HyperionUnisonEngine::PitchTrackedHPF hpf;

    std::array<double, kMaxUnisonVoices> phases{};
    std::array<double, kMaxUnisonVoices> detuneMults{};
    std::array<float, kMaxUnisonVoices>  voiceGainL{};
    std::array<float, kMaxUnisonVoices>  voiceGainR{};
};

} // namespace Redtails::Synth
