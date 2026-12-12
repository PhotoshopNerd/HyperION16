#pragma once
#include <JuceHeader.h>
#include <cmath>
#include <algorithm>
#include <array>

namespace Redtails::Synth {

// =========================================================================
// Topology-Preserving Transform (TPT) Zero-Delay Feedback (ZDF) Filter Core
// Implements:
//  1. Oberheim SEM 12 dB/oct State-Variable Filter (continuous LP -> Notch -> HP morph)
//  2. Roland Jupiter-8 / Diva 4-Pole (24 dB/oct) & 2-Pole (12 dB/oct) Cascade Ladder
//     with pre/post analog overdrive & self-oscillation saturation
// =========================================================================

enum class Filter1Model : int {
    JupiterLP24 = 0, // 24 dB/oct resonant cascade low-pass with circuit saturation
    JupiterLP12 = 1, // 12 dB/oct bright resonant low-pass
    OberheimSEM = 2  // 12 dB/oct continuous morph: LP (0.0) -> Notch (0.5) -> HP (1.0)
};

enum class DualFilterRouting : int {
    Serial   = 0, // Osc 1+2+3+Sub -> Filter 1 -> Filter 2
    Parallel = 1, // Osc 1+2+3+Sub -> (Filter 1 + Filter 2)
    Split    = 2  // Osc 1+2 -> Filter 1 | Osc 3+Sub -> Filter 2
};

// Fast smooth Padé [3/2] approximation to std::tanh(x) for audio-rate saturation
inline float fastTanh(float x) noexcept {
    if (x < -3.0f) return -1.0f;
    if (x >  3.0f) return  1.0f;
    const float x2 = x * x;
    return x * (27.0f + x2) / (27.0f + 9.0f * x2);
}

// Stereo 2-Pole TPT State-Variable Filter (Oberheim SEM & Sculpting Core)
class ZDFStateVariableFilter {
public:
    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(8000.0, newSampleRate);
        invSampleRate = 1.0 / sampleRate;
        lastCutoff = -1.0f;
        lastRes = -1.0f;
        lastDrive = -1.0f;
        reset();
    }

    void reset() noexcept {
        ic1L = ic2L = 0.0f;
        ic1R = ic2R = 0.0f;
    }

    void setParameters(float cutoffHz, float resonance, float driveAmount = 0.0f) noexcept {
        if (std::abs(cutoffHz - lastCutoff) < 0.05f
            && std::abs(resonance - lastRes) < 1.0e-5f
            && std::abs(driveAmount - lastDrive) < 1.0e-5f)
        {
            return;
        }
        lastCutoff = cutoffHz;
        lastRes = resonance;
        lastDrive = driveAmount;

        const double fc = std::clamp(static_cast<double>(cutoffHz), 18.0, sampleRate * 0.47);
        const double gd = std::tan(juce::MathConstants<double>::pi * fc * invSampleRate);

        // Resonance [0..1] -> damping k [2.0 down to 0.035] for musical self-oscillation
        const double res = std::clamp(static_cast<double>(resonance), 0.0, 1.0);
        const double shapedRes = 1.0 - std::pow(1.0 - res, 1.85);
        const double kd = std::max(0.035, 2.0 * (1.0 - shapedRes));

        const double a1d = 1.0 / (1.0 + gd * (gd + kd));
        const double a2d = gd * a1d;
        const double a3d = gd * a2d;

        g  = static_cast<float>(gd);
        k  = static_cast<float>(kd);
        a1 = static_cast<float>(a1d);
        a2 = static_cast<float>(a2d);
        a3 = static_cast<float>(a3d);

        drive = 1.0f + std::clamp(driveAmount, 0.0f, 1.0f) * 3.5f;
        invDrive = 1.0f / std::tanh(drive);
    }

    // Continuous SEM morph: morph = 0.0 (LP), 0.5 (Notch), 1.0 (HP)
    inline void processMorphStereo(float inL, float inR, float morph, float& outL, float& outR) noexcept {
        const float dInL = (drive > 1.001f) ? (fastTanh(inL * drive) * invDrive) : inL;
        const float dInR = (drive > 1.001f) ? (fastTanh(inR * drive) * invDrive) : inR;

        // Left channel
        const float v3L = dInL - ic2L;
        const float v1L = a1 * ic1L + a2 * v3L;
        const float v2L = ic2L + a2 * ic1L + a3 * v3L;
        ic1L = fastTanh((2.0f * v1L - ic1L) * 0.45f) * 2.2222222f;
        ic2L = fastTanh((2.0f * v2L - ic2L) * 0.45f) * 2.2222222f;

        // Right channel
        const float v3R = dInR - ic2R;
        const float v1R = a1 * ic1R + a2 * v3R;
        const float v2R = ic2R + a2 * ic1R + a3 * v3R;
        ic1R = fastTanh((2.0f * v1R - ic1R) * 0.45f) * 2.2222222f;
        ic2R = fastTanh((2.0f * v2R - ic2R) * 0.45f) * 2.2222222f;

        const float hpL = dInL - k * v1L - v2L;
        const float hpR = dInR - k * v1R - v2R;

        const float m = std::clamp(morph, 0.0f, 1.0f);
        const float wLP = 1.0f - m;

        outL = wLP * v2L + m * hpL;
        outR = wLP * v2R + m * hpR;
    }

    // Discrete mode helper for Filter 2 sculpting core (0 = LP, 1 = BP, 2 = HP, 3 = Notch)
    inline void processModeStereo(float inL, float inR, int mode, float& outL, float& outR) noexcept {
        const float v3L = inL - ic2L;
        const float v1L = a1 * ic1L + a2 * v3L;
        const float v2L = ic2L + a2 * ic1L + a3 * v3L;
        ic1L = fastTanh((2.0f * v1L - ic1L) * 0.45f) * 2.2222222f;
        ic2L = fastTanh((2.0f * v2L - ic2L) * 0.45f) * 2.2222222f;

        const float v3R = inR - ic2R;
        const float v1R = a1 * ic1R + a2 * v3R;
        const float v2R = ic2R + a2 * ic1R + a3 * v3R;
        ic1R = fastTanh((2.0f * v1R - ic1R) * 0.45f) * 2.2222222f;
        ic2R = fastTanh((2.0f * v2R - ic2R) * 0.45f) * 2.2222222f;

        const float hpL = inL - k * v1L - v2L;
        const float hpR = inR - k * v1R - v2R;

        switch (mode) {
            case 1: // Band-Pass
                outL = v1L;
                outR = v1R;
                break;
            case 2: // High-Pass
                outL = hpL;
                outR = hpR;
                break;
            case 3: // Notch
                outL = v2L + hpL;
                outR = v2R + hpR;
                break;
            case 0: // Low-Pass
            default:
                outL = v2L;
                outR = v2R;
                break;
        }
    }

private:
    double sampleRate = 48000.0;
    double invSampleRate = 1.0 / 48000.0;
    float lastCutoff = -1.0f, lastRes = -1.0f, lastDrive = -1.0f;
    float g = 0.1f, k = 1.0f, a1 = 0.5f, a2 = 0.1f, a3 = 0.01f;
    float drive = 1.0f, invDrive = 1.0f;
    float ic1L = 0.0f, ic2L = 0.0f;
    float ic1R = 0.0f, ic2R = 0.0f;
};

// Stereo 4-Pole Zero-Delay Feedback Cascade Ladder (Roland Jupiter-8 / U-He Diva style)
class ZDFCascadeLadderFilter {
public:
    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(8000.0, newSampleRate);
        invSampleRate = 1.0 / sampleRate;
        lastCutoff = -1.0f;
        lastRes = -1.0f;
        lastDrive = -1.0f;
        reset();
    }

    void reset() noexcept {
        sL.fill(0.0f);
        sR.fill(0.0f);
    }

    void setParameters(float cutoffHz, float resonance, float driveAmount, bool fourPole = true) noexcept {
        if (std::abs(cutoffHz - lastCutoff) < 0.05f
            && std::abs(resonance - lastRes) < 1.0e-5f
            && std::abs(driveAmount - lastDrive) < 1.0e-5f
            && fourPole == isFourPole)
        {
            return;
        }
        lastCutoff = cutoffHz;
        lastRes = resonance;
        lastDrive = driveAmount;
        isFourPole = fourPole;

        const double fc = std::clamp(static_cast<double>(cutoffHz), 18.0, sampleRate * 0.46);
        const double wd = juce::MathConstants<double>::twoPi * fc;
        const double wa = (2.0 * sampleRate) * std::tan(wd * invSampleRate * 0.5);
        const double gVal = wa * invSampleRate * 0.5;

        const double Gd = gVal / (1.0 + gVal);
        const double G2d = Gd * Gd;
        const double G3d = G2d * Gd;
        const double G4d = G2d * G2d;

        // Resonance [0..1] -> k [0..3.96] (4.0 = exact theoretical self-oscillation threshold)
        const double res = std::clamp(static_cast<double>(resonance), 0.0, 1.0);
        const double shapedRes = 1.0 - std::pow(1.0 - res, 1.65);
        const double kd = shapedRes * (fourPole ? 3.96 : 2.65);

        G  = static_cast<float>(Gd);
        G2 = static_cast<float>(G2d);
        G3 = static_cast<float>(G3d);
        k  = static_cast<float>(kd);
        invDenom4 = static_cast<float>(1.0 / (1.0 + kd * G4d));
        invDenom2 = static_cast<float>(1.0 / (1.0 + kd * G2d));

        // Subtle passband bass compensation so high resonance doesn't thin out low-end
        bassComp = static_cast<float>(1.0 + 0.35 * shapedRes);

        drive = 1.0f + std::clamp(driveAmount, 0.0f, 1.0f) * 4.0f;
        invDrive = 1.0f / std::tanh(drive);
    }

    inline void processStereo(float inL, float inR, float& outL, float& outR) noexcept {
        const float dInL = (drive > 1.001f) ? (fastTanh(inL * drive) * invDrive) : inL;
        const float dInR = (drive > 1.001f) ? (fastTanh(inR * drive) * invDrive) : inR;

        outL = processChannel(dInL * bassComp, sL);
        outR = processChannel(dInR * bassComp, sR);
    }

private:
    inline float processChannel(float x, std::array<float, 4>& s) noexcept {
        if (isFourPole) {
            const float S = G3 * s[0] + G2 * s[1] + G * s[2] + s[3];
            const float u = (x - k * S) * invDenom4;

            // Nonlinear feedback saturation inside the ladder stages (Diva / Jupiter warmth)
            const float uSat = fastTanh(u * 0.72f) * 1.388889f;

            const float v0 = G * (uSat - s[0]);
            const float y0 = v0 + s[0];
            s[0] = y0 + v0;

            const float v1 = G * (y0 - s[1]);
            const float y1 = v1 + s[1];
            s[1] = y1 + v1;

            const float v2 = G * (y1 - s[2]);
            const float y2 = v2 + s[2];
            s[2] = y2 + v2;

            const float v3 = G * (y2 - s[3]);
            const float y3 = v3 + s[3];
            s[3] = y3 + v3;

            return y3;
        } else {
            // 2-pole (12 dB/oct) tap off stage 2
            const float S = G * s[0] + s[1];
            const float u = (x - k * S) * invDenom2;
            const float uSat = fastTanh(u * 0.72f) * 1.388889f;

            const float v0 = G * (uSat - s[0]);
            const float y0 = v0 + s[0];
            s[0] = y0 + v0;

            const float v1 = G * (y0 - s[1]);
            const float y1 = v1 + s[1];
            s[1] = y1 + v1;

            return y1;
        }
    }

    double sampleRate = 48000.0;
    double invSampleRate = 1.0 / 48000.0;
    float lastCutoff = -1.0f, lastRes = -1.0f, lastDrive = -1.0f;
    float G = 0.1f, G2 = 0.01f, G3 = 0.001f;
    float k = 0.0f;
    float invDenom4 = 1.0f, invDenom2 = 1.0f;
    float bassComp = 1.0f;
    bool isFourPole = true;
    float drive = 1.0f, invDrive = 1.0f;

    std::array<float, 4> sL{};
    std::array<float, 4> sR{};
};

} // namespace Redtails::Synth
