#pragma once
#include "WavetableData.h"
#include "HyperionUnisonEngine.h"
#include <array>
#include <cmath>
#include <algorithm>
#include <cstdint>
#include <cstring>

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
        punchDecayCoef = static_cast<float>(std::exp(-1.0 / std::max(1.0, 0.018 * sampleRate)));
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
        hpf.setCutoff(baseFreqHz, sampleRate);
    }

    void setMorphPosition(float normalizedPos) noexcept {
        morphPos = std::clamp(normalizedPos, 0.0f, 1.0f);
    }

    // Phase 4 TI2 Oscillator & HyperSaw extended controls
    void setExtendedOptions(bool steppedInterp,
                            float formantShiftAmt,
                            float punchAmt,
                            bool lockPhaseOnNoteOn,
                            float hsSubMixAmt = 0.0f,
                            bool hsSyncEnable = false) noexcept
    {
        wtStepped     = steppedInterp;
        const float clampedFormant = std::clamp(formantShiftAmt, -1.0f, 1.0f);
        if (std::abs(clampedFormant - formantShift) > 1.0e-6f) {
            formantShift = clampedFormant;
            cachedFormantMult = (std::abs(formantShift) > 0.001f)
                ? std::pow(2.0, static_cast<double>(formantShift) * 1.5) : 1.0;
        }
        punchAmount   = std::clamp(punchAmt, 0.0f, 1.0f);
        phaseLocked   = lockPhaseOnNoteOn;
        hsSubMix      = std::clamp(hsSubMixAmt, 0.0f, 1.0f);
        hsSync        = hsSyncEnable;
    }

    void triggerNoteOn(double basePhase = 0.0) noexcept {
        if (phaseLocked)
            resetPhases(basePhase);
        else
            randomizePhases();
        subPhase = 0.0;
        punchEnv = 1.0f;
        // punchDecayCoef is precomputed in prepare()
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
        const float frameFrac = wtStepped ? 0.0f : (scaledFrame - static_cast<float>(frameA));
        const bool morphFrames = (!wtStepped && frameFrac > 1.0e-5f);

        const auto& fA = table.frames[static_cast<size_t>(frameA)];
        const auto& fB = table.frames[static_cast<size_t>(frameB)];

        const double basePhaseInc = std::min(0.48, effFreqHz * invSampleRate);
        const bool applyFormant = (std::abs(formantShift) > 0.001f);
        const double formantMult = cachedFormantMult;

        auto readWithFormant = [&](double ph, double pInc) noexcept -> float {
            if (!applyFormant)
                return readBandLimitedSample(fA, fB, frameFrac, morphFrames, pInc, ph);
            const double scaled = ph * formantMult;
            const double warped = scaled - std::floor(scaled);
            const float p = static_cast<float>(ph);
            // Zero at ph = 0 and ph = 1 eliminates cycle-boundary phase-wrap clicks
            const float win = 4.0f * p * (1.0f - p);
            const float raw = readBandLimitedSample(fA, fB, frameFrac, morphFrames, std::min(0.48, pInc * formantMult), warped);
            return raw * win * 1.35f;
        };

        float punchGain = 1.0f;
        if (punchAmount > 0.001f && punchEnv > 1.0e-4f) {
            punchGain = 1.0f + punchAmount * 0.65f * punchEnv;
            punchEnv *= punchDecayCoef;
        }

        if (unisonVoices <= 1) {
            const float sample = readWithFormant(phases[0], basePhaseInc) * punchGain;
            phases[0] += basePhaseInc;
            if (phases[0] >= 1.0) phases[0] -= 1.0;

            outL = sample;
            outR = sample;
            addHyperSawSub(basePhaseInc, punchGain, outL, outR);
            return;
        }

        float sumL = 0.0f;
        float sumR = 0.0f;
        bool masterWrapped = false;

        for (int v = 0; v < unisonVoices; ++v) {
            const auto uv = static_cast<size_t>(v);
            const double phaseInc = std::min(0.48, basePhaseInc * detuneMults[uv]);

            // Per-voice mip selection guarantees zero aliasing even at +273 cents (9-voice HyperSaw max)
            const float s = readWithFormant(phases[uv], phaseInc);
            phases[uv] += phaseInc;
            if (phases[uv] >= 1.0) {
                phases[uv] -= 1.0;
                if (v == 0) masterWrapped = true;
            }
            if (hsSync && masterWrapped && v > 0) {
                phases[uv] = phases[0];
            }

            sumL += s * voiceGainL[uv];
            sumR += s * voiceGainR[uv];
        }

        outL = sumL * unisonOutScale * punchGain;
        outR = sumR * unisonOutScale * punchGain;

        // Adam Szabo Section 3.3: Pitch-tracked high-pass filter at fundamental f0
        // (cutoff updated at control rate in setFrequency() to avoid per-sample std::tan)
        hpf.processStereo(outL, outR);

        // HyperSaw dedicated sub-oscillator (1 octave down, PolyBLEP band-limited, blended post-HPF)
        addHyperSawSub(basePhaseInc, punchGain, outL, outR);
    }

private:
    static inline float polyBlep(double t, double dt) noexcept {
        if (t < dt) {
            const double x = t / dt;
            return static_cast<float>(x + x - x * x - 1.0);
        }
        if (t > 1.0 - dt) {
            const double x = (t - 1.0) / dt;
            return static_cast<float>(x * x + x + x + 1.0);
        }
        return 0.0f;
    }

    inline void addHyperSawSub(double basePhaseInc, float punchGain, float& outL, float& outR) noexcept {
        if (hsSubMix <= 0.001f)
            return;
        const double dt = std::min(0.48, basePhaseInc * 0.5);
        subPhase += dt;
        if (subPhase >= 1.0) subPhase -= 1.0;

        float sq = (subPhase < 0.5) ? 1.0f : -1.0f;
        sq += polyBlep(subPhase, dt);
        double shifted = subPhase + 0.5;
        if (shifted >= 1.0) shifted -= 1.0;
        sq -= polyBlep(shifted, dt);

        const float subAmt = hsSubMix * 0.47f * punchGain;
        outL += sq * subAmt;
        outR += sq * subAmt;
    }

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

    static inline float fastLog2(float x) noexcept {
        uint32_t bits = 0;
        std::memcpy(&bits, &x, sizeof(bits));
        const float expVal = static_cast<float>(static_cast<int32_t>((bits >> 23) & 0xFFu) - 127);
        const uint32_t mantBits = (bits & 0x007FFFFFu) | 0x3F800000u;
        float m = 1.0f;
        std::memcpy(&m, &mantBits, sizeof(m));
        // Minimax quadratic approximation of log2(m) on [1, 2): max error < 0.009
        return expVal + (-0.34484843f * m + 2.02466578f) * m - 1.67487759f;
    }

    static inline float readBandLimitedSample(const WavetableFrame& fA,
                                              const WavetableFrame& fB,
                                              float frameFrac,
                                              bool morphFrames,
                                              double phaseInc,
                                              double phase) noexcept
    {
        const float scaledInc = static_cast<float>(std::max(1.0, phaseInc * static_cast<double>(kTableSize)));
        const float exactMip = std::clamp(fastLog2(scaledInc),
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

    bool wtStepped = false;
    float formantShift = 0.0f;
    double cachedFormantMult = 1.0;
    float punchAmount = 0.0f;
    float punchEnv = 0.0f;
    float punchDecayCoef = 0.998f;
    bool phaseLocked = false;
    float hsSubMix = 0.0f;
    bool hsSync = false;
    double subPhase = 0.0;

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
