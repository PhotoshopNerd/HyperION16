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

// Stereo 2-Pole TPT State-Variable Filter (Oberheim SEM & Sculpting Core)
class ZDFStateVariableFilter {
public:
    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(8000.0, newSampleRate);
        invSampleRate = 1.0 / sampleRate;
        reset();
    }

    void reset() noexcept {
        ic1L = ic2L = 0.0;
        ic1R = ic2R = 0.0;
    }

    void setParameters(float cutoffHz, float resonance, float driveAmount = 0.0f) noexcept {
        const double fc = std::clamp(static_cast<double>(cutoffHz), 18.0, sampleRate * 0.47);
        g = std::tan(juce::MathConstants<double>::pi * fc * invSampleRate);

        // Resonance [0..1] -> damping k [2.0 down to 0.035] for musical self-oscillation
        const double res = std::clamp(static_cast<double>(resonance), 0.0, 1.0);
        const double shapedRes = 1.0 - std::pow(1.0 - res, 1.85);
        k = std::max(0.035, 2.0 * (1.0 - shapedRes));

        a1 = 1.0 / (1.0 + g * (g + k));
        a2 = g * a1;
        a3 = g * a2;

        drive = 1.0f + std::clamp(driveAmount, 0.0f, 1.0f) * 3.5f;
        invDrive = 1.0f / std::tanh(drive);
    }

    // Continuous SEM morph: morph = 0.0 (LP), 0.5 (Notch), 1.0 (HP)
    inline void processMorphStereo(float inL, float inR, float morph, float& outL, float& outR) noexcept {
        const float dInL = (drive > 1.001f) ? (std::tanh(inL * drive) * invDrive) : inL;
        const float dInR = (drive > 1.001f) ? (std::tanh(inR * drive) * invDrive) : inR;

        // Left channel
        const double v3L = static_cast<double>(dInL) - ic2L;
        const double v1L = a1 * ic1L + a2 * v3L;
        const double v2L = ic2L + a2 * ic1L + a3 * v3L;
        ic1L = 2.0 * v1L - ic1L;
        ic2L = 2.0 * v2L - ic2L;

        // Right channel
        const double v3R = static_cast<double>(dInR) - ic2R;
        const double v1R = a1 * ic1R + a2 * v3R;
        const double v2R = ic2R + a2 * ic1R + a3 * v3R;
        ic1R = 2.0 * v1R - ic1R;
        ic2R = 2.0 * v2R - ic2R;

        // Soft-limit integrator states to keep self-oscillation warm and bounded
        ic1L = std::tanh(ic1L * 0.45) * 2.2222;
        ic2L = std::tanh(ic2L * 0.45) * 2.2222;
        ic1R = std::tanh(ic1R * 0.45) * 2.2222;
        ic2R = std::tanh(ic2R * 0.45) * 2.2222;

        const double lpL = v2L;
        const double bpL = v1L;
        const double hpL = static_cast<double>(dInL) - k * bpL - lpL;

        const double lpR = v2R;
        const double bpR = v1R;
        const double hpR = static_cast<double>(dInR) - k * bpR - lpR;

        const double m = std::clamp(static_cast<double>(morph), 0.0, 1.0);
        const double wLP = 1.0 - m;
        const double wHP = m;

        outL = static_cast<float>(wLP * lpL + wHP * hpL);
        outR = static_cast<float>(wLP * lpR + wHP * hpR);
    }

    // Discrete mode helper for Filter 2 sculpting core (0 = LP, 1 = BP, 2 = HP, 3 = Notch)
    inline void processModeStereo(float inL, float inR, int mode, float& outL, float& outR) noexcept {
        const double v3L = static_cast<double>(inL) - ic2L;
        const double v1L = a1 * ic1L + a2 * v3L;
        const double v2L = ic2L + a2 * ic1L + a3 * v3L;
        ic1L = std::tanh((2.0 * v1L - ic1L) * 0.45) * 2.2222;
        ic2L = std::tanh((2.0 * v2L - ic2L) * 0.45) * 2.2222;

        const double v3R = static_cast<double>(inR) - ic2R;
        const double v1R = a1 * ic1R + a2 * v3R;
        const double v2R = ic2R + a2 * ic1R + a3 * v3R;
        ic1R = std::tanh((2.0 * v1R - ic1R) * 0.45) * 2.2222;
        ic2R = std::tanh((2.0 * v2R - ic2R) * 0.45) * 2.2222;

        const double hpL = static_cast<double>(inL) - k * v1L - v2L;
        const double hpR = static_cast<double>(inR) - k * v1R - v2R;

        switch (mode) {
            case 1: // Band-Pass
                outL = static_cast<float>(v1L);
                outR = static_cast<float>(v1R);
                break;
            case 2: // High-Pass
                outL = static_cast<float>(hpL);
                outR = static_cast<float>(hpR);
                break;
            case 3: // Notch
                outL = static_cast<float>(v2L + hpL);
                outR = static_cast<float>(v2R + hpR);
                break;
            case 0: // Low-Pass
            default:
                outL = static_cast<float>(v2L);
                outR = static_cast<float>(v2R);
                break;
        }
    }

private:
    double sampleRate = 48000.0;
    double invSampleRate = 1.0 / 48000.0;
    double g = 0.1, k = 1.0, a1 = 0.5, a2 = 0.1, a3 = 0.01;
    float drive = 1.0f, invDrive = 1.0f;
    double ic1L = 0.0, ic2L = 0.0;
    double ic1R = 0.0, ic2R = 0.0;
};

// Stereo 4-Pole Zero-Delay Feedback Cascade Ladder (Roland Jupiter-8 / U-He Diva style)
class ZDFCascadeLadderFilter {
public:
    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(8000.0, newSampleRate);
        invSampleRate = 1.0 / sampleRate;
        reset();
    }

    void reset() noexcept {
        sL.fill(0.0);
        sR.fill(0.0);
    }

    void setParameters(float cutoffHz, float resonance, float driveAmount, bool fourPole = true) noexcept {
        const double fc = std::clamp(static_cast<double>(cutoffHz), 18.0, sampleRate * 0.46);
        const double wd = juce::MathConstants<double>::twoPi * fc;
        const double wa = (2.0 * sampleRate) * std::tan(wd * invSampleRate * 0.5);
        const double gVal = wa * invSampleRate * 0.5;

        G = gVal / (1.0 + gVal);
        G2 = G * G;
        G3 = G2 * G;
        G4 = G2 * G2;
        oneMinusG = 1.0 - G;

        // Resonance [0..1] -> k [0..3.98] (4.0 = exact theoretical self-oscillation threshold)
        const double res = std::clamp(static_cast<double>(resonance), 0.0, 1.0);
        const double shapedRes = 1.0 - std::pow(1.0 - res, 1.65);
        k = shapedRes * (fourPole ? 3.96 : 2.65);
        isFourPole = fourPole;

        // Subtle passband bass compensation so high resonance doesn't thin out low-end
        bassComp = 1.0 + 0.35 * shapedRes;

        drive = 1.0f + std::clamp(driveAmount, 0.0f, 1.0f) * 4.0f;
        invDrive = 1.0f / std::tanh(drive);
    }

    inline void processStereo(float inL, float inR, float& outL, float& outR) noexcept {
        const float dInL = (drive > 1.001f) ? (std::tanh(inL * drive) * invDrive) : inL;
        const float dInR = (drive > 1.001f) ? (std::tanh(inR * drive) * invDrive) : inR;

        outL = processChannel(static_cast<double>(dInL) * bassComp, sL);
        outR = processChannel(static_cast<double>(dInR) * bassComp, sR);
    }

private:
    inline float processChannel(double x, std::array<double, 4>& s) noexcept {
        if (isFourPole) {
            const double S = G3 * s[0] + G2 * s[1] + G * s[2] + s[3];
            const double u = (x - k * S) / (1.0 + k * G4);

            // Nonlinear feedback saturation inside the ladder stages (Diva / Jupiter warmth)
            const double uSat = std::tanh(u * 0.72) * 1.388889;

            const double v0 = G * (uSat - s[0]);
            const double y0 = v0 + s[0];
            s[0] = y0 + v0;

            const double v1 = G * (y0 - s[1]);
            const double y1 = v1 + s[1];
            s[1] = y1 + v1;

            const double v2 = G * (y1 - s[2]);
            const double y2 = v2 + s[2];
            s[2] = y2 + v2;

            const double v3 = G * (y2 - s[3]);
            const double y3 = v3 + s[3];
            s[3] = y3 + v3;

            return static_cast<float>(y3);
        } else {
            // 2-pole (12 dB/oct) tap off stage 2
            const double S = G * s[0] + s[1];
            const double u = (x - k * S) / (1.0 + k * G2);
            const double uSat = std::tanh(u * 0.72) * 1.388889;

            const double v0 = G * (uSat - s[0]);
            const double y0 = v0 + s[0];
            s[0] = y0 + v0;

            const double v1 = G * (y0 - s[1]);
            const double y1 = v1 + s[1];
            s[1] = y1 + v1;

            return static_cast<float>(y1);
        }
    }

    double sampleRate = 48000.0;
    double invSampleRate = 1.0 / 48000.0;
    double G = 0.1, G2 = 0.01, G3 = 0.001, G4 = 0.0001, oneMinusG = 0.9;
    double k = 0.0;
    double bassComp = 1.0;
    bool isFourPole = true;
    float drive = 1.0f, invDrive = 1.0f;

    std::array<double, 4> sL{};
    std::array<double, 4> sR{};
};

} // namespace Redtails::Synth
