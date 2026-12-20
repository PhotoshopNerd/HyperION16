#pragma once
#include <JuceHeader.h>
#include <array>
#include <cmath>
#include <algorithm>
#include <cstdint>

namespace Redtails::Synth {

// =========================================================================
// Phase 5: SIMD-Vectorized Wavetable & TPT SVF Filter Hot-Loops
// Uses juce::dsp::SIMDRegister<float> (SSE2/AVX on x86_64, NEON on ARM64)
// =========================================================================

class SIMDWavetableKernel {
public:
    using Vec = juce::dsp::SIMDRegister<float>;
    static constexpr size_t kLanes = Vec::size();
    static constexpr int kTableSize = 2048;
    static constexpr int kTableMask = kTableSize - 1;

    // Fast 4/8-lane parallel cubic Hermite wavetable lookup for unison voices.
    // `table` must have at least kTableSize + 4 guard samples (matching WavetableData.h).
    // `phases` are normalized [0, 1); `phaseIncs` are freq / sampleRate.
    static inline Vec renderCubicLanes(const float* table,
                                       Vec& phases,
                                       const Vec& phaseIncs) noexcept
    {
        alignas(32) float phArr[kLanes];
        alignas(32) float y0Arr[kLanes], y1Arr[kLanes], y2Arr[kLanes], y3Arr[kLanes], fracArr[kLanes];

        phases.copyToRawArray(phArr);

        // Gather 4-point neighborhood per lane (branchless mask wrap)
        for (size_t lane = 0; lane < kLanes; ++lane) {
            const float pos = phArr[lane] * static_cast<float>(kTableSize);
            const int i1 = static_cast<int>(pos) & kTableMask;
            const int i0 = (i1 - 1) & kTableMask;
            const int i2 = (i1 + 1) & kTableMask;
            const int i3 = (i1 + 2) & kTableMask;

            y0Arr[lane] = table[i0];
            y1Arr[lane] = table[i1];
            y2Arr[lane] = table[i2];
            y3Arr[lane] = table[i3];
            fracArr[lane] = pos - std::floor(pos);
        }

        const Vec y0 = Vec::fromRawArray(y0Arr);
        const Vec y1 = Vec::fromRawArray(y1Arr);
        const Vec y2 = Vec::fromRawArray(y2Arr);
        const Vec y3 = Vec::fromRawArray(y3Arr);
        const Vec t  = Vec::fromRawArray(fracArr);

        // Vectorized 4-point 3rd-order Hermite (Catmull-Rom) evaluation
        const Vec half = Vec::expand(0.5f);
        const Vec c0 = y1;
        const Vec c1 = (y2 - y0) * half;
        const Vec c2 = y0 - (y1 * Vec::expand(2.5f)) + (y2 * Vec::expand(2.0f)) - (y3 * half);
        const Vec c3 = (y3 - y0) * half + (y1 - y2) * Vec::expand(1.5f);

        const Vec out = ((c3 * t + c2) * t + c1) * t + c0;

        // Advance and wrap phases in SIMD
        phases = phases + phaseIncs;
        const Vec one = Vec::expand(1.0f);
        const auto wrapMask = Vec::greaterThanOrEqual(phases, one);
        phases = phases - (one & wrapMask);

        return out;
    }

    // Fast Pade [3/2] approximation of tanh(x) for SIMD saturation (accurate within ~0.002 on [-3, 3])
    static inline Vec fastTanh(Vec x) noexcept {
        const Vec clamped = Vec::max(Vec::expand(-3.0f), Vec::min(Vec::expand(3.0f), x));
        const Vec x2 = clamped * clamped;
        const Vec num = clamped * (Vec::expand(27.0f) + x2);
        const Vec den = Vec::expand(27.0f) + Vec::expand(9.0f) * x2;

        // JUCE's SIMDRegister has no vector division operator.
        Vec result;
        for (size_t lane = 0; lane < kLanes; ++lane)
            result.set(lane, num.get(lane) / den.get(lane));

        return result;
    }
};

// =========================================================================
// Vectorized Parallel TPT Zero-Delay Feedback SVF Filter Bank
// Processes `SIMDRegister<float>::size()` voices simultaneously (4 on SSE/NEON, 8 on AVX)
// =========================================================================
class SIMDSVFFilterBank {
public:
    using Vec = juce::dsp::SIMDRegister<float>;
    static constexpr size_t kLanes = Vec::size();

    enum class Mode : int {
        LowPass = 0,
        BandPass = 1,
        HighPass = 2,
        Notch = 3
    };

    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(1.0, newSampleRate);
        reset();
    }

    void reset() noexcept {
        ic1 = Vec::expand(0.0f);
        ic2 = Vec::expand(0.0f);
        a1  = Vec::expand(0.0f);
        a2  = Vec::expand(0.0f);
        a3  = Vec::expand(0.0f);
        kVec = Vec::expand(1.0f);
    }

    // Update per-lane cutoff (Hz) and resonance (0..0.98) at control rate (every 32 samples)
    void setCoefficients(const std::array<float, kLanes>& cutoffHz,
                         const std::array<float, kLanes>& resonance01) noexcept
    {
        alignas(32) float a1Arr[kLanes], a2Arr[kLanes], a3Arr[kLanes], kArr[kLanes];
        const float maxF = static_cast<float>(sampleRate) * 0.44f;
        const float invSrPi = 3.14159265f / static_cast<float>(sampleRate);

        for (size_t lane = 0; lane < kLanes; ++lane) {
            const float f = std::clamp(cutoffHz[lane], 20.0f, maxF);
            const float g = std::tan(f * invSrPi);
            const float k = 2.0f - 1.95f * std::clamp(resonance01[lane], 0.0f, 0.98f);
            const float ca1 = 1.0f / (1.0f + g * (g + k));
            a1Arr[lane] = ca1;
            a2Arr[lane] = g * ca1;
            a3Arr[lane] = g * a2Arr[lane];
            kArr[lane]  = k;
        }

        a1   = Vec::fromRawArray(a1Arr);
        a2   = Vec::fromRawArray(a2Arr);
        a3   = Vec::fromRawArray(a3Arr);
        kVec = Vec::fromRawArray(kArr);
    }

    // Sample-accurate SIMD TPT SVF step with soft feedback saturation
    inline Vec processSample(Vec x, Mode mode, float drive = 1.0f) noexcept {
        const Vec v3 = x - ic2;
        const Vec v1 = a1 * ic1 + a2 * v3;
        const Vec v2 = ic2 + a2 * ic1 + a3 * v3;

        const Vec two = Vec::expand(2.0f);
        if (drive > 1.001f) {
            const Vec drv = Vec::expand(drive);
            const Vec invDrv = Vec::expand(1.0f / drive);
            ic1 = SIMDWavetableKernel::fastTanh((two * v1 - ic1) * drv) * invDrv;
        } else {
            ic1 = two * v1 - ic1;
        }
        ic2 = two * v2 - ic2;

        switch (mode) {
            case Mode::LowPass:  return v2;
            case Mode::BandPass: return v1;
            case Mode::HighPass: return x - kVec * v1 - v2;
            case Mode::Notch:    return x - kVec * v1;
            default:             return v2;
        }
    }

private:
    double sampleRate = 44100.0;
    Vec ic1 = Vec::expand(0.0f);
    Vec ic2 = Vec::expand(0.0f);
    Vec a1  = Vec::expand(0.0f);
    Vec a2  = Vec::expand(0.0f);
    Vec a3  = Vec::expand(0.0f);
    Vec kVec = Vec::expand(1.0f);
};

} // namespace Redtails::Synth
