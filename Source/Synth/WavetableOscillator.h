#pragma once
#include "WavetableData.h"
#include <array>
#include <cmath>
#include <algorithm>

namespace Redtails::Synth {

class WavetableOscillator {
public:
    static constexpr int kMaxUnisonVoices = 7;

    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(1.0, newSampleRate);
        invSampleRate = 1.0 / sampleRate;
        resetPhases(0.0);
    }

    void resetPhases(double basePhase = 0.0) noexcept {
        // Golden-ratio phase dispersion prevents comb-filtering burst on note-on
        static constexpr double kPhaseOffsets[kMaxUnisonVoices] = {
            0.0, 0.381966, 0.763932, 0.145898, 0.527864, 0.909830, 0.291796
        };
        for (int v = 0; v < kMaxUnisonVoices; ++v) {
            phases[static_cast<size_t>(v)] = std::fmod(basePhase + kPhaseOffsets[v], 1.0);
        }
    }

    void setFrequency(double hz) noexcept {
        baseFreqHz = std::clamp(hz, 1.0, sampleRate * 0.48);
    }

    void setMorphPosition(float normalizedPos) noexcept {
        morphPos = std::clamp(normalizedPos, 0.0f, 1.0f);
    }

    void setUnison(int numVoices, float detuneAmount, float stereoSpread) noexcept {
        unisonVoices = std::clamp(numVoices, 1, kMaxUnisonVoices);
        unisonDetune = std::clamp(detuneAmount, 0.0f, 1.0f);
        unisonSpread = std::clamp(stereoSpread, 0.0f, 1.0f);
    }

    inline void processSample(const WavetableSet& table, float& outL, float& outR) noexcept {
        processSampleModulated(table, 1.0, 0.0f, outL, outR);
    }

    // Audio-rate modulated sample generator (supports X-Mod FM ratio and Wave Pos offset)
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

        // Resolve frame indices & morph fraction
        const float scaledFrame = effMorph * static_cast<float>(std::max(0, numFrames - 1));
        const int frameA = std::clamp(static_cast<int>(scaledFrame), 0, numFrames - 1);
        const int frameB = std::min(frameA + 1, numFrames - 1);
        const float frameFrac = scaledFrame - static_cast<float>(frameA);

        const auto& fA = table.frames[static_cast<size_t>(frameA)];
        const auto& fB = table.frames[static_cast<size_t>(frameB)];

        if (unisonVoices <= 1) {
            const double phaseInc = effFreqHz * invSampleRate;
            const float sample = readMorphMipSample(fA, fB, frameFrac, phases[0], phaseInc);
            phases[0] += phaseInc;
            if (phases[0] >= 1.0) phases[0] -= 1.0;

            outL = sample;
            outR = sample;
            return;
        }

        // HyperSaw / Super-Unison detune offsets (up to +/- ~45 cents at max detune)
        static constexpr double kDetuneRatios[kMaxUnisonVoices] = {
            0.0, -0.34, 0.34, -0.68, 0.68, -1.0, 1.0
        };
        static constexpr float kPanPositions[kMaxUnisonVoices] = {
            0.0f, -0.65f, 0.65f, -0.85f, 0.85f, -1.0f, 1.0f
        };

        const double maxDetuneCents = 45.0 * static_cast<double>(unisonDetune);
        const float normGain = 1.0f / std::sqrt(static_cast<float>(unisonVoices));

        float sumL = 0.0f;
        float sumR = 0.0f;

        for (int v = 0; v < unisonVoices; ++v) {
            const auto uv = static_cast<size_t>(v);
            const double cents = kDetuneRatios[v] * maxDetuneCents;
            const double detuneMult = std::pow(2.0, cents / 1200.0);
            const double phaseInc = std::min(0.48, (effFreqHz * detuneMult) * invSampleRate);

            const float s = readMorphMipSample(fA, fB, frameFrac, phases[uv], phaseInc);
            phases[uv] += phaseInc;
            if (phases[uv] >= 1.0) phases[uv] -= 1.0;

            const float pan = kPanPositions[v] * unisonSpread;
            const float gainL = 0.5f * (1.0f - pan);
            const float gainR = 0.5f * (1.0f + pan);

            sumL += s * gainL;
            sumR += s * gainR;
        }

        outL = sumL * normGain * 1.35f;
        outR = sumR * normGain * 1.35f;
    }

private:
    static inline float readCubicTable(const std::array<float, kPaddedSize>& table, double phase) noexcept {
        const double pos = phase * static_cast<double>(kTableSize);
        const int idx = static_cast<int>(pos) & kTableMask;
        const float frac = static_cast<float>(pos - std::floor(pos));

        // Guard samples at [2048..2051] make idx+1 and idx+2 safe without modulo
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

    static inline float readMorphMipSample(const WavetableFrame& frameA,
                                           const WavetableFrame& frameB,
                                           float frameFrac,
                                           double phase,
                                           double phaseInc) noexcept
    {
        const double scaledInc = std::max(1.0, phaseInc * static_cast<double>(kTableSize));
        const float exactMip = std::clamp(static_cast<float>(std::log2(scaledInc)),
                                          0.0f,
                                          static_cast<float>(kNumMipLevels - 1));
        const int mip0 = static_cast<int>(exactMip);
        const int mip1 = std::min(mip0 + 1, kNumMipLevels - 1);
        const float mipFrac = exactMip - static_cast<float>(mip0);

        const float a0 = readCubicTable(frameA.mipLevels[static_cast<size_t>(mip0)], phase);
        const float a1 = readCubicTable(frameA.mipLevels[static_cast<size_t>(mip1)], phase);
        const float sampleA = a0 + (a1 - a0) * mipFrac;

        if (frameFrac <= 1.0e-5f)
            return sampleA;

        const float b0 = readCubicTable(frameB.mipLevels[static_cast<size_t>(mip0)], phase);
        const float b1 = readCubicTable(frameB.mipLevels[static_cast<size_t>(mip1)], phase);
        const float sampleB = b0 + (b1 - b0) * mipFrac;

        return sampleA + (sampleB - sampleA) * frameFrac;
    }

    double sampleRate = 48000.0;
    double invSampleRate = 1.0 / 48000.0;
    double baseFreqHz = 440.0;
    float morphPos = 0.0f;

    int unisonVoices = 1;
    float unisonDetune = 0.25f;
    float unisonSpread = 0.75f;

    std::array<double, kMaxUnisonVoices> phases{};
};

} // namespace Redtails::Synth
