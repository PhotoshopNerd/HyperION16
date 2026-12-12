#ifndef HYPERION16_UNISON_ENGINE_H
#define HYPERION16_UNISON_ENGINE_H

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace hyperion16::unison {

enum class UnisonMode {
    ClassicLinear = 0,
    SzaboSuperSaw = 1
};

// Adam Szabo (2010), "How to Emulate the Super Saw", Section 3.1:
// 11th-order polynomial curve fit mapping normalized detune control x in [0, 1]
// to detune amount y.
inline double evalSzaboDetunePolynomial(double x) noexcept {
    x = std::clamp(x, 0.0, 1.0);
    const double x2  = x * x;
    const double x3  = x2 * x;
    const double x4  = x2 * x2;
    const double x5  = x4 * x;
    const double x6  = x3 * x3;
    const double x7  = x6 * x;
    const double x8  = x4 * x4;
    const double x9  = x8 * x;
    const double x10 = x8 * x2;
    const double x11 = x10 * x;

    return  10028.7312891634  * x11
          - 50818.8652045924  * x10
          + 111363.4808729368 * x9
          - 138150.6761080548 * x8
          + 106649.6679158292 * x7
          - 53046.9642751875  * x6
          + 17019.9518580080  * x5
          - 3425.0836591318   * x4
          + 404.2703938388    * x3
          - 24.1878824391     * x2
          + 0.6717417634      * x
          + 0.0030115596;
}

// First-order pitch-tracked high-pass filter (Szabo Section 3.3:
// tracks fundamental frequency f0 to remove low-end rumble and folded-back aliasing).
class PitchTrackedHighPass {
public:
    void prepare(double sampleRate) noexcept {
        sr = std::max(1.0, sampleRate);
        reset();
    }

    void reset() noexcept {
        x1 = 0.0;
        y1 = 0.0;
    }

    void setCutoffHz(double cutoffHz) noexcept {
        const double clamped = std::clamp(cutoffHz, 1.0, 0.45 * sr);
        const double x = std::exp(-2.0 * 3.14159265358979323846 * clamped / sr);
        a0 = 0.5 * (1.0 + x);
        a1 = -0.5 * (1.0 + x);
        b1 = -x;
    }

    double processSample(double input) noexcept {
        const double y = a0 * input + a1 * x1 - b1 * y1;
        x1 = input;
        y1 = y;
        return y;
    }

private:
    double sr = 44100.0;
    double x1 = 0.0;
    double y1 = 0.0;
    double a0 = 1.0;
    double a1 = 0.0;
    double b1 = 0.0;
};

struct VoiceWeights {
    double detuneRatio = 1.0; // frequency multiplier around base pitch
    double gainL = 1.0;
    double gainR = 1.0;
    double startPhase = 0.0; // [0.0, 1.0)
};

// Computes generalized voice parameters for ANY voice count >= 1 and ANY waveform.
// - mode == SzaboSuperSaw:
//     * Uses Szabo's 11th-order polynomial curve for non-linear detune spread
//     * Linearly attenuates center voice while raising outer/side voices parabolically
//       as mixAmount moves from 0..1 (Szabo Section 3.2)
//     * Assigns free-running/random start phase per voice per note trigger (Szabo Section 3.4)
// - mode == ClassicLinear:
//     * Preserves linear spread and equal-energy gain scaling across all voices
inline void computeGeneralizedUnisonVoices(
    int numVoices,
    int maxVoices,
    UnisonMode mode,
    double detuneAmount,     // [0.0, 1.0]
    double mixAmount,        // [0.0, 1.0] (0 = center dominant, 1 = side voices emphasized)
    double stereoWidth,      // [0.0, 1.0]
    bool randomizePhaseOnNote,
    uint32_t& rngState,
    VoiceWeights* outVoices) noexcept
{
    numVoices = std::clamp(numVoices, 1, maxVoices);
    detuneAmount = std::clamp(detuneAmount, 0.0, 1.0);
    mixAmount = std::clamp(mixAmount, 0.0, 1.0);
    stereoWidth = std::clamp(stereoWidth, 0.0, 1.0);

    auto nextRand01 = [&rngState]() noexcept -> double {
        rngState = rngState * 1664525u + 1013904223u;
        return static_cast<double>(rngState & 0x00FFFFFFu) / 16777216.0;
    };

    const bool hasCenter = (numVoices % 2) == 1;
    const int centerIdx = hasCenter ? (numVoices / 2) : -1;
    const double halfSpan = (numVoices > 1) ? 0.5 * static_cast<double>(numVoices - 1) : 1.0;

    // Szabo Section 3.2: center decreases linearly, side voices follow a parabolic curve.
    const double centerMixGain = std::clamp(1.0 - mixAmount, 0.0, 1.0);
    const double sideMixGain   = std::clamp(mixAmount * mixAmount, 0.0, 1.0);

    const double polyAtFull = std::max(1e-9, evalSzaboDetunePolynomial(1.0));
    const double polyVal    = evalSzaboDetunePolynomial(detuneAmount);

    double energySumSq = 0.0;
    const int safeCount = std::min(numVoices, 64);

    for (int v = 0; v < safeCount; ++v) {
        double u = 0.0;
        if (numVoices > 1) {
            if (hasCenter) {
                u = static_cast<double>(v - centerIdx) / halfSpan;
            } else {
                const double offset = static_cast<double>(v) - 0.5 * static_cast<double>(numVoices - 1);
                u = offset / halfSpan;
            }
        }

        const double absU = std::abs(u);
        double ratio = 1.0;
        double gain = 1.0;

        if (mode == UnisonMode::SzaboSuperSaw) {
            const double shapeWeight = std::pow(absU, 1.35);
            const double normalizedCurve = std::clamp(polyVal / polyAtFull, 0.0, 2.0);
            const double semitoneOffset = (u >= 0.0 ? 1.0 : -1.0)
                                        * shapeWeight
                                        * normalizedCurve
                                        * 7.0;
            ratio = std::pow(2.0, semitoneOffset / 12.0);

            const bool isCenterVoice = hasCenter && (v == centerIdx);
            if (isCenterVoice) {
                gain = centerMixGain;
            } else {
                const double pairWeight = 0.35 + 0.65 * (absU * absU);
                gain = sideMixGain * pairWeight;
            }
        } else {
            const double semitoneOffset = u * detuneAmount * 0.75;
            ratio = std::pow(2.0, semitoneOffset / 12.0);
            gain = 1.0;
        }

        const double pan = std::clamp(u * stereoWidth, -1.0, 1.0);
        const double panAngle = 0.25 * 3.14159265358979323846 * (pan + 1.0);
        const double gL = std::cos(panAngle);
        const double gR = std::sin(panAngle);

        double phase = 0.0;
        if (randomizePhaseOnNote || mode == UnisonMode::SzaboSuperSaw) {
            phase = nextRand01();
        } else {
            phase = std::fmod(0.5 + 0.6180339887498949 * static_cast<double>(v), 1.0);
        }

        outVoices[v].detuneRatio = ratio;
        outVoices[v].startPhase = phase;
        outVoices[v].gainL = gain * gL;
        outVoices[v].gainR = gain * gR;

        energySumSq += gain * gain;
    }

    const double normScale = (energySumSq > 1e-12) ? (1.0 / std::sqrt(energySumSq)) : 1.0;
    for (int v = 0; v < safeCount; ++v) {
        outVoices[v].gainL *= normScale;
        outVoices[v].gainR *= normScale;
    }
}

} // namespace hyperion16::unison

#endif
