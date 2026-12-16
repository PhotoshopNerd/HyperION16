#pragma once
#include <JuceHeader.h>
#include <cmath>
#include <algorithm>
#include <array>

namespace Redtails::Synth {

// =========================================================================
// Topology-Preserving Transform (TPT) Zero-Delay Feedback (ZDF) Filter Core
// Covers filter characters across all 5 oscillator synth banks:
//  - Virus TI
//  - Jupiter-8
//  - Sequential / OB
//  - Novation Peak
//  - Diva Circuit
// =========================================================================

enum class Filter1Model : int {
    // Jupiter-8
    JupiterLP24 = 0,     // 24 dB/oct resonant cascade low-pass
    JupiterLP12 = 1,     // 12 dB/oct bright resonant low-pass

    // Sequential / OB
    OberheimSEM = 2,     // 12 dB/oct continuous morph: LP (0.0) -> Notch (0.5) -> HP (1.0)
    SequentialLP24 = 3,  // 24 dB/oct punchy analog low-pass
    SequentialLP12 = 4,  // 12 dB/oct warm analog low-pass
    OBNotchBP = 5,       // State-variable band-pass / notch character

    // Virus TI
    VirusCascade24 = 6,  // 24 dB/oct saturated multi-pole cascade low-pass
    VirusCascade12 = 7,  // 12 dB/oct dual-stage cascade low-pass
    VirusBandStop = 8,   // Band-reject / notch-sculpted cascade filter

    // Novation Peak
    PeakLP24 = 9,        // 24 dB/oct modern analog low-pass with drive
    PeakLP12 = 10,       // 12 dB/oct open analog low-pass
    PeakBP12 = 11,       // 12 dB/oct resonant band-pass
    PeakHP12 = 12,       // 12 dB/oct resonant high-pass

    // Diva Circuit
    DivaLadder24 = 13,   // 24 dB/oct vintage ladder with stage saturation
    DivaLadder12 = 14,   // 12 dB/oct vintage ladder low-pass
    DivaBite24 = 15,     // High-resonance biting / edgy 24 dB/oct circuit
    DivaMultimode = 16   // Multimode LP/BP/HP hybrid circuit
};

// Filter 2 Modes:
// Indices 0..3 remain unchanged for backwards compatibility with existing presets.
// Indices 4..11 add multi-synth 24dB, band-reject, vowel/formant-notch & bite modes.
enum class Filter2Mode : int {
    LP12          = 0,  // Classic 12 dB/oct Low-Pass
    BP12          = 1,  // Classic 12 dB/oct Band-Pass
    HP12          = 2,  // Classic 12 dB/oct High-Pass
    Notch         = 3,  // Classic 12 dB/oct Notch
    LP24Cascade   = 4,  // 24 dB/oct Steep Low-Pass (Jupiter / Diva / Sequential)
    BP24Peak      = 5,  // 24 dB/oct Focused Band-Pass (Peak / Virus)
    HP24Sculpt    = 6,  // 24 dB/oct Steep High-Pass Sculptor
    BandRejectSVF = 7,  // Band-Reject / Dual Notch+BP Blend (Virus TI / OB)
    VowelNotch    = 8,  // Formant / Dual-Peak Vocal Notch
    DivaBiteLP    = 9,  // Edgy / Biting Saturated Low-Pass (Diva Bite)
    PeakDriveBP   = 10, // Overdriven Band-Pass Sculptor (Novation Peak)
    TiltMorph     = 11  // Tilt / Morphing Low-High Balance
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

// Stereo 2-Pole TPT State-Variable Filter (Oberheim SEM, Sequential/OB, Peak & Sculpting Core)
class ZDFStateVariableFilter {
public:
    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(8000.0, newSampleRate);
        invSampleRate = 1.0 / sampleRate;
        lastCutoff = -1.0f;
        lastRes = -1.0f;
        lastDrive = -1.0f;
        lastResCurve = -1.0f;
        lastMinDamp = -1.0f;
        lastDriveScale = -1.0f;
        reset();
    }

    void reset() noexcept {
        ic1L = ic2L = 0.0f;
        ic1R = ic2R = 0.0f;
        ic1L_s2 = ic2L_s2 = 0.0f;
        ic1R_s2 = ic2R_s2 = 0.0f;
    }

    void setParameters(float cutoffHz,
                       float resonance,
                       float driveAmount = 0.0f,
                       float resCurveExponent = 1.85f,
                       float minDamping = 0.035f,
                       float driveScale = 3.5f) noexcept {
        if (std::abs(cutoffHz - lastCutoff) < 0.05f
            && std::abs(resonance - lastRes) < 1.0e-5f
            && std::abs(driveAmount - lastDrive) < 1.0e-5f
            && std::abs(resCurveExponent - lastResCurve) < 1.0e-5f
            && std::abs(minDamping - lastMinDamp) < 1.0e-5f
            && std::abs(driveScale - lastDriveScale) < 1.0e-5f)
        {
            return;
        }
        lastCutoff = cutoffHz;
        lastRes = resonance;
        lastDrive = driveAmount;
        lastResCurve = resCurveExponent;
        lastMinDamp = minDamping;
        lastDriveScale = driveScale;

        const double fc = std::clamp(static_cast<double>(cutoffHz), 15.0, sampleRate * 0.47);
        const double gd = std::tan(juce::MathConstants<double>::pi * fc * invSampleRate);

        const double res = std::clamp(static_cast<double>(resonance), 0.0, 1.0);
        const double shapedRes = 1.0 - std::pow(1.0 - res, static_cast<double>(resCurveExponent));
        const double kd = std::max(static_cast<double>(minDamping), 2.0 * (1.0 - shapedRes));

        const double a1d = 1.0 / (1.0 + gd * (gd + kd));
        const double a2d = gd * a1d;
        const double a3d = gd * a2d;

        g  = static_cast<float>(gd);
        k  = static_cast<float>(kd);
        a1 = static_cast<float>(a1d);
        a2 = static_cast<float>(a2d);
        a3 = static_cast<float>(a3d);

        // Stage 2 damping floor prevents Q^2 blowup in 24 dB SVF cascades
        const double kd2  = std::max(0.45, std::sqrt(kd * 2.0));
        const double a1d2 = 1.0 / (1.0 + gd * (gd + kd2));
        const double a2d2 = gd * a1d2;
        const double a3d2 = gd * a2d2;
        k_s2  = static_cast<float>(kd2);
        a1_s2 = static_cast<float>(a1d2);
        a2_s2 = static_cast<float>(a2d2);
        a3_s2 = static_cast<float>(a3d2);

        drive = 1.0f + std::clamp(driveAmount, 0.0f, 1.0f) * driveScale;
        invDrive = 1.0f / std::tanh(drive);
    }

    // Continuous SEM morph: morph = 0.0 (LP), 0.5 (Notch), 1.0 (HP)
    inline void processMorphStereo(float inL, float inR, float morph, float& outL, float& outR) noexcept {
        const float dInL = (drive > 1.001f) ? (fastTanh(inL * drive) * invDrive) : inL;
        const float dInR = (drive > 1.001f) ? (fastTanh(inR * drive) * invDrive) : inR;

        const float v3L = dInL - ic2L;
        const float v1L = a1 * ic1L + a2 * v3L;
        const float v2L = ic2L + a2 * ic1L + a3 * v3L;
        ic1L = fastTanh((2.0f * v1L - ic1L) * 0.45f) * 2.2222222f;
        ic2L = fastTanh((2.0f * v2L - ic2L) * 0.45f) * 2.2222222f;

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

    // Discrete mode helper (0 = LP, 1 = BP, 2 = HP, 3 = Notch, 4 = Band-Reject/Notch+BP, 5 = VowelNotch)
    inline void processModeStereo(float inL, float inR, int mode, float& outL, float& outR) noexcept {
        const float dInL = (drive > 1.001f) ? (fastTanh(inL * drive) * invDrive) : inL;
        const float dInR = (drive > 1.001f) ? (fastTanh(inR * drive) * invDrive) : inR;

        const float v3L = dInL - ic2L;
        const float v1L = a1 * ic1L + a2 * v3L;
        const float v2L = ic2L + a2 * ic1L + a3 * v3L;
        ic1L = fastTanh((2.0f * v1L - ic1L) * 0.45f) * 2.2222222f;
        ic2L = fastTanh((2.0f * v2L - ic2L) * 0.45f) * 2.2222222f;

        const float v3R = dInR - ic2R;
        const float v1R = a1 * ic1R + a2 * v3R;
        const float v2R = ic2R + a2 * ic1R + a3 * v3R;
        ic1R = fastTanh((2.0f * v1R - ic1R) * 0.45f) * 2.2222222f;
        ic2R = fastTanh((2.0f * v2R - ic2R) * 0.45f) * 2.2222222f;

        const float hpL = dInL - k * v1L - v2L;
        const float hpR = dInR - k * v1R - v2R;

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
            case 4: // Band-Reject / Dual-sculpted Notch + BP blend
                outL = 0.75f * (v2L + hpL) + 0.35f * v1L;
                outR = 0.75f * (v2R + hpR) + 0.35f * v1R;
                break;
            case 5: // Vowel / Formant Notch
                outL = 0.65f * (v2L + hpL) - 0.45f * v1L;
                outR = 0.65f * (v2R + hpR) - 0.45f * v1R;
                break;
            case 0: // Low-Pass
            default:
                outL = v2L;
                outR = v2R;
                break;
        }
    }

    // Single-pass LP -> BP -> HP multimode morph (fixes 3x state corruption in DivaMultimode)
    inline void processMultimodeStereo(float inL, float inR, float morph, float& outL, float& outR) noexcept {
        const float dInL = (drive > 1.001f) ? (fastTanh(inL * drive) * invDrive) : inL;
        const float dInR = (drive > 1.001f) ? (fastTanh(inR * drive) * invDrive) : inR;

        const float v3L = dInL - ic2L;
        const float v1L = a1 * ic1L + a2 * v3L;
        const float v2L = ic2L + a2 * ic1L + a3 * v3L;
        ic1L = fastTanh((2.0f * v1L - ic1L) * 0.45f) * 2.2222222f;
        ic2L = fastTanh((2.0f * v2L - ic2L) * 0.45f) * 2.2222222f;

        const float v3R = dInR - ic2R;
        const float v1R = a1 * ic1R + a2 * v3R;
        const float v2R = ic2R + a2 * ic1R + a3 * v3R;
        ic1R = fastTanh((2.0f * v1R - ic1R) * 0.45f) * 2.2222222f;
        ic2R = fastTanh((2.0f * v2R - ic2R) * 0.45f) * 2.2222222f;

        const float hpL = dInL - k * v1L - v2L;
        const float hpR = dInR - k * v1R - v2R;

        const float m = std::clamp(morph, 0.0f, 1.0f);
        if (m < 0.5f) {
            const float t = m * 2.0f;
            outL = (1.0f - t) * v2L + t * v1L;
            outR = (1.0f - t) * v2R + t * v1R;
        } else {
            const float t = (m - 0.5f) * 2.0f;
            outL = (1.0f - t) * v1L + t * hpL;
            outR = (1.0f - t) * v1R + t * hpR;
        }
    }

    // True 2-stage 24 dB/oct SVF cascade with independent stage-2 integrators (mode: 1 = BP24, 2 = HP24)
    inline void processMode24Stereo(float inL, float inR, int mode, float& outL, float& outR) noexcept {
        float s1L = 0.0f, s1R = 0.0f;
        processModeStereo(inL, inR, mode, s1L, s1R);

        // Stage 2 (no double input drive; uses gentler Stage-2 damping to prevent Q^2 blowup)
        const float v3L = s1L - ic2L_s2;
        const float v1L = a1_s2 * ic1L_s2 + a2_s2 * v3L;
        const float v2L = ic2L_s2 + a2_s2 * ic1L_s2 + a3_s2 * v3L;
        ic1L_s2 = fastTanh((2.0f * v1L - ic1L_s2) * 0.45f) * 2.2222222f;
        ic2L_s2 = fastTanh((2.0f * v2L - ic2L_s2) * 0.45f) * 2.2222222f;

        const float v3R = s1R - ic2R_s2;
        const float v1R = a1_s2 * ic1R_s2 + a2_s2 * v3R;
        const float v2R = ic2R_s2 + a2_s2 * ic1R_s2 + a3_s2 * v3R;
        ic1R_s2 = fastTanh((2.0f * v1R - ic1R_s2) * 0.45f) * 2.2222222f;
        ic2R_s2 = fastTanh((2.0f * v2R - ic2R_s2) * 0.45f) * 2.2222222f;

        if (mode == 2) {
            outL = s1L - k_s2 * v1L - v2L;
            outR = s1R - k_s2 * v1R - v2R;
        } else {
            outL = v1L;
            outR = v1R;
        }
    }

private:
    double sampleRate = 48000.0;
    double invSampleRate = 1.0 / 48000.0;
    float lastCutoff = -1.0f, lastRes = -1.0f, lastDrive = -1.0f;
    float lastResCurve = -1.0f, lastMinDamp = -1.0f, lastDriveScale = -1.0f;
    float g = 0.1f, k = 1.0f, a1 = 0.5f, a2 = 0.1f, a3 = 0.01f;
    float k_s2 = 1.0f, a1_s2 = 0.5f, a2_s2 = 0.1f, a3_s2 = 0.01f;
    float drive = 1.0f, invDrive = 1.0f;
    float ic1L = 0.0f, ic2L = 0.0f;
    float ic1R = 0.0f, ic2R = 0.0f;
    float ic1L_s2 = 0.0f, ic2L_s2 = 0.0f;
    float ic1R_s2 = 0.0f, ic2R_s2 = 0.0f;
};

// Stereo 4-Pole Zero-Delay Feedback Cascade Ladder (Jupiter-8, Sequential, Virus TI & Diva)
class ZDFCascadeLadderFilter {
public:
    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(8000.0, newSampleRate);
        invSampleRate = 1.0 / sampleRate;
        lastCutoff = -1.0f;
        lastRes = -1.0f;
        lastDrive = -1.0f;
        lastMaxResK4 = -1.0f;
        lastMaxResK2 = -1.0f;
        lastSatGain = -1.0f;
        lastBassCompScale = -1.0f;
        lastDriveScale = -1.0f;
        reset();
    }

    void reset() noexcept {
        sL.fill(0.0f);
        sR.fill(0.0f);
    }

    void setParameters(float cutoffHz,
                       float resonance,
                       float driveAmount,
                       bool fourPole = true,
                       float maxResK4 = 3.96f,
                       float maxResK2 = 2.65f,
                       float satGain = 0.72f,
                       float bassCompScale = 0.35f,
                       float driveScale = 4.0f) noexcept {
        if (std::abs(cutoffHz - lastCutoff) < 0.05f
            && std::abs(resonance - lastRes) < 1.0e-5f
            && std::abs(driveAmount - lastDrive) < 1.0e-5f
            && std::abs(maxResK4 - lastMaxResK4) < 1.0e-5f
            && std::abs(maxResK2 - lastMaxResK2) < 1.0e-5f
            && std::abs(satGain - lastSatGain) < 1.0e-5f
            && std::abs(bassCompScale - lastBassCompScale) < 1.0e-5f
            && std::abs(driveScale - lastDriveScale) < 1.0e-5f
            && fourPole == isFourPole)
        {
            return;
        }
        lastCutoff = cutoffHz;
        lastRes = resonance;
        lastDrive = driveAmount;
        lastMaxResK4 = maxResK4;
        lastMaxResK2 = maxResK2;
        lastSatGain = satGain;
        satGainCached = std::max(0.1f, satGain);
        invSatGainCached = 1.0f / satGainCached;
        lastBassCompScale = bassCompScale;
        lastDriveScale = driveScale;
        isFourPole = fourPole;

        const double fc = std::clamp(static_cast<double>(cutoffHz), 15.0, sampleRate * 0.46);
        const double wd = juce::MathConstants<double>::twoPi * fc;
        const double wa = (2.0 * sampleRate) * std::tan(wd * invSampleRate * 0.5);
        const double gVal = wa * invSampleRate * 0.5;

        const double Gd = gVal / (1.0 + gVal);
        const double G2d = Gd * Gd;
        const double G3d = G2d * Gd;
        const double G4d = G2d * G2d;

        const double res = std::clamp(static_cast<double>(resonance), 0.0, 1.0);
        const double shapedRes = 1.0 - std::pow(1.0 - res, 1.65);
        const double kd = shapedRes * static_cast<double>(fourPole ? maxResK4 : maxResK2);

        G  = static_cast<float>(Gd);
        G2 = static_cast<float>(G2d);
        G3 = static_cast<float>(G3d);
        k  = static_cast<float>(kd);
        invDenom4 = static_cast<float>(1.0 / (1.0 + kd * G4d));
        invDenom2 = static_cast<float>(1.0 / (1.0 + kd * G2d));

        bassComp = static_cast<float>(1.0 + static_cast<double>(bassCompScale) * shapedRes);

        drive = 1.0f + std::clamp(driveAmount, 0.0f, 1.0f) * driveScale;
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
        const float sg = satGainCached;
        const float invSg = invSatGainCached;

        if (isFourPole) {
            const float S = G3 * s[0] + G2 * s[1] + G * s[2] + s[3];
            const float u = (x - k * S) * invDenom4;
            const float uSat = fastTanh(u * sg) * invSg;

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
            const float S = G * s[0] + s[1];
            const float u = (x - k * S) * invDenom2;
            const float uSat = fastTanh(u * sg) * invSg;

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
    float lastMaxResK4 = -1.0f, lastMaxResK2 = -1.0f;
    float lastSatGain = 0.72f, lastBassCompScale = 0.35f, lastDriveScale = -1.0f;
    float satGainCached = 0.72f;
    float invSatGainCached = 1.0f / 0.72f;
    float G = 0.1f, G2 = 0.01f, G3 = 0.001f;
    float k = 0.0f;
    float invDenom4 = 1.0f, invDenom2 = 1.0f;
    float bassComp = 1.0f;
    bool isFourPole = true;
    float drive = 1.0f, invDrive = 1.0f;

    std::array<float, 4> sL{};
    std::array<float, 4> sR{};
};

// Helper to apply any Filter1Model cleanly across ZDFCascadeLadderFilter & ZDFStateVariableFilter
inline void configureFilter1Model(Filter1Model model,
                                float cutoffHz,
                                float resonance,
                                float driveAmount,
                                ZDFCascadeLadderFilter& ladder,
                                ZDFStateVariableFilter& svf) noexcept {
    switch (model) {
        case Filter1Model::JupiterLP24:
            ladder.setParameters(cutoffHz, resonance, driveAmount, true, 3.96f, 2.65f, 0.72f, 0.35f, 4.0f);
            break;
        case Filter1Model::JupiterLP12:
            ladder.setParameters(cutoffHz, resonance, driveAmount, false, 3.96f, 2.75f, 0.78f, 0.25f, 3.5f);
            break;
        case Filter1Model::SequentialLP24:
            ladder.setParameters(cutoffHz, resonance, driveAmount * 0.85f + 0.15f, true, 3.98f, 2.65f, 0.92f, 0.20f, 4.5f);
            break;
        case Filter1Model::SequentialLP12:
            ladder.setParameters(cutoffHz, resonance, driveAmount * 0.85f + 0.10f, false, 3.98f, 2.70f, 0.85f, 0.18f, 3.8f);
            break;
        case Filter1Model::VirusCascade24:
            ladder.setParameters(cutoffHz, resonance, driveAmount * 0.9f + 0.20f, true, 3.99f, 2.80f, 1.15f, 0.40f, 5.2f);
            break;
        case Filter1Model::VirusCascade12:
            ladder.setParameters(cutoffHz, resonance, driveAmount * 0.9f + 0.15f, false, 3.99f, 2.85f, 1.05f, 0.30f, 4.5f);
            break;
        case Filter1Model::DivaLadder24:
            ladder.setParameters(cutoffHz, resonance, driveAmount * 0.85f + 0.22f, true, 3.97f, 2.65f, 1.25f, 0.45f, 4.8f);
            break;
        case Filter1Model::DivaLadder12:
            ladder.setParameters(cutoffHz, resonance, driveAmount * 0.85f + 0.18f, false, 3.97f, 2.75f, 1.10f, 0.32f, 4.2f);
            break;
        case Filter1Model::DivaBite24:
            ladder.setParameters(cutoffHz, resonance, driveAmount * 0.95f + 0.30f, true, 3.99f, 2.90f, 1.45f, 0.15f, 5.5f);
            break;
        case Filter1Model::PeakLP24:
            ladder.setParameters(cutoffHz, resonance, driveAmount * 0.9f + 0.15f, true, 3.95f, 2.65f, 0.95f, 0.30f, 4.4f);
            break;
        case Filter1Model::PeakLP12:
            ladder.setParameters(cutoffHz, resonance, driveAmount * 0.85f + 0.10f, false, 3.95f, 2.70f, 0.88f, 0.25f, 3.8f);
            break;
        case Filter1Model::OberheimSEM:
            svf.setParameters(cutoffHz, resonance, driveAmount, 1.85f, 0.035f, 3.5f);
            break;
        case Filter1Model::OBNotchBP:
            svf.setParameters(cutoffHz, resonance, driveAmount * 0.85f + 0.12f, 2.10f, 0.025f, 3.8f);
            break;
        case Filter1Model::VirusBandStop:
            svf.setParameters(cutoffHz, resonance, driveAmount * 0.90f + 0.18f, 1.95f, 0.030f, 4.4f);
            break;
        case Filter1Model::PeakBP12:
        case Filter1Model::PeakHP12:
        case Filter1Model::DivaMultimode:
        default:
            svf.setParameters(cutoffHz, resonance, driveAmount * 0.90f + 0.12f, 1.90f, 0.030f, 4.2f);
            break;
    }
}

inline void processFilter1ModelStereo(Filter1Model model,
                                      float inL,
                                      float inR,
                                      float semMorph,
                                      ZDFCascadeLadderFilter& ladder,
                                      ZDFStateVariableFilter& svf,
                                      float& outL,
                                      float& outR) noexcept {
    switch (model) {
        case Filter1Model::OberheimSEM:
            svf.processMorphStereo(inL, inR, semMorph, outL, outR);
            break;
        case Filter1Model::OBNotchBP:
            svf.processModeStereo(inL, inR, (semMorph >= 0.5f) ? 3 : 1, outL, outR);
            break;
        case Filter1Model::VirusBandStop:
            svf.processModeStereo(inL, inR, 4, outL, outR);
            break;
        case Filter1Model::PeakBP12:
            svf.processModeStereo(inL, inR, 1, outL, outR);
            break;
        case Filter1Model::PeakHP12:
            svf.processModeStereo(inL, inR, 2, outL, outR);
            break;
        case Filter1Model::DivaMultimode:
            svf.processMultimodeStereo(inL, inR, semMorph, outL, outR);
            break;
        case Filter1Model::JupiterLP24:
        case Filter1Model::JupiterLP12:
        case Filter1Model::SequentialLP24:
        case Filter1Model::SequentialLP12:
        case Filter1Model::VirusCascade24:
        case Filter1Model::VirusCascade12:
        case Filter1Model::PeakLP24:
        case Filter1Model::PeakLP12:
        case Filter1Model::DivaLadder24:
        case Filter1Model::DivaLadder12:
        case Filter1Model::DivaBite24:
        default:
            ladder.processStereo(inL, inR, outL, outR);
            break;
    }
}

// Helper to configure & run Filter 2 across all 12 Filter2Mode entries
inline void configureFilter2Mode(int modeInt,
                               float cutoffHz,
                               float resonance,
                               ZDFCascadeLadderFilter& ladder2,
                               ZDFStateVariableFilter& svf2) noexcept {
    const auto mode = static_cast<Filter2Mode>(
        std::clamp(modeInt, 0, static_cast<int>(Filter2Mode::TiltMorph)));

    switch (mode) {
        case Filter2Mode::LP24Cascade:
            ladder2.setParameters(cutoffHz, resonance, 0.10f, true, 3.96f, 2.65f, 0.80f, 0.30f, 3.8f);
            break;
        case Filter2Mode::DivaBiteLP:
            ladder2.setParameters(cutoffHz, resonance, 0.55f, true, 3.99f, 2.90f, 1.40f, 0.15f, 5.2f);
            break;
        case Filter2Mode::BP24Peak:
            svf2.setParameters(cutoffHz, resonance, 0.12f, 2.05f, 0.025f, 3.8f);
            break;
        case Filter2Mode::HP24Sculpt:
            svf2.setParameters(cutoffHz, resonance, 0.10f, 1.90f, 0.030f, 3.6f);
            break;
        case Filter2Mode::BandRejectSVF:
            svf2.setParameters(cutoffHz, resonance, 0.22f, 1.95f, 0.030f, 4.2f);
            break;
        case Filter2Mode::VowelNotch:
            svf2.setParameters(cutoffHz, resonance, 0.25f, 2.10f, 0.025f, 4.0f);
            break;
        case Filter2Mode::PeakDriveBP:
            svf2.setParameters(cutoffHz, resonance, 0.50f, 2.00f, 0.025f, 5.0f);
            break;
        case Filter2Mode::TiltMorph:
        case Filter2Mode::LP12:
        case Filter2Mode::BP12:
        case Filter2Mode::HP12:
        case Filter2Mode::Notch:
        default:
            svf2.setParameters(cutoffHz, resonance, 0.0f, 1.85f, 0.035f, 3.5f);
            break;
    }
}

inline void processFilter2ModeStereo(int modeInt,
                                     float inL,
                                     float inR,
                                     float morphPos,
                                     ZDFCascadeLadderFilter& ladder2,
                                     ZDFStateVariableFilter& svf2,
                                     float& outL,
                                     float& outR) noexcept {
    const auto mode = static_cast<Filter2Mode>(
        std::clamp(modeInt, 0, static_cast<int>(Filter2Mode::TiltMorph)));

    switch (mode) {
        case Filter2Mode::LP12:
            svf2.processModeStereo(inL, inR, 0, outL, outR);
            break;
        case Filter2Mode::BP12:
        case Filter2Mode::PeakDriveBP:
            svf2.processModeStereo(inL, inR, 1, outL, outR);
            break;
        case Filter2Mode::HP12:
            svf2.processModeStereo(inL, inR, 2, outL, outR);
            break;
        case Filter2Mode::Notch:
            svf2.processModeStereo(inL, inR, 3, outL, outR);
            break;
        case Filter2Mode::BandRejectSVF:
            svf2.processModeStereo(inL, inR, 4, outL, outR);
            break;
        case Filter2Mode::VowelNotch:
            svf2.processModeStereo(inL, inR, 5, outL, outR);
            break;
        case Filter2Mode::LP24Cascade:
        case Filter2Mode::DivaBiteLP:
            ladder2.processStereo(inL, inR, outL, outR);
            break;
        case Filter2Mode::BP24Peak:
            svf2.processMode24Stereo(inL, inR, 1, outL, outR);
            break;
        case Filter2Mode::HP24Sculpt:
            svf2.processMode24Stereo(inL, inR, 2, outL, outR);
            break;
        case Filter2Mode::TiltMorph:
            svf2.processMorphStereo(inL, inR, morphPos, outL, outR);
            break;
        default:
            svf2.processModeStereo(inL, inR, 0, outL, outR);
            break;
    }
}

// Helper for UI ComboBoxes: keeps ALL filter choices available while placing the
// selected synth bank's filters at the top of the displayed list, mapped back to
// their canonical APVTS parameter indices.
struct FilterChoiceEntry {
    int canonicalIndex = 0;
    const char* label = "";
    int synthBankId = 0; // 0=Virus TI, 1=Jupiter-8, 2=Sequential/OB, 3=Novation Peak, 4=Diva Circuit
};

inline std::array<FilterChoiceEntry, 17> getAllFilter1Choices() noexcept {
    return {{
        { 0,  "Jupiter-8: LP 24dB",       1 },
        { 1,  "Jupiter-8: LP 12dB",       1 },
        { 2,  "Sequential/OB: SEM Morph",   2 },
        { 3,  "Sequential/OB: LP 24dB",     2 },
        { 4,  "Sequential/OB: LP 12dB",     2 },
        { 5,  "Sequential/OB: BP/Notch",    2 },
        { 6,  "Virus TI: Cascade 24dB",     0 },
        { 7,  "Virus TI: Cascade 12dB",     0 },
        { 8,  "Virus TI: Band-Reject",      0 },
        { 9,  "Novation Peak: LP 24dB",     3 },
        { 10, "Novation Peak: LP 12dB",     3 },
        { 11, "Novation Peak: BP 12dB",     3 },
        { 12, "Novation Peak: HP 12dB",     3 },
        { 13, "Diva Circuit: Ladder 24dB",  4 },
        { 14, "Diva Circuit: Ladder 12dB",  4 },
        { 15, "Diva Circuit: Bite 24dB",    4 },
        { 16, "Diva Circuit: Multimode",    4 }
    }};
}

inline std::array<FilterChoiceEntry, 17> getFilter1ChoicesPrioritizedForBank(int selectedBankId) noexcept {
    auto all = getAllFilter1Choices();
    std::stable_partition(all.begin(), all.end(), [selectedBankId](const FilterChoiceEntry& e) {
        return e.synthBankId == selectedBankId;
    });
    return all;
}

inline std::array<FilterChoiceEntry, 12> getAllFilter2Choices() noexcept {
    return {{
        { 0,  "LP 12dB (Core)",               1 },
        { 1,  "BP 12dB (Core)",               3 },
        { 2,  "HP 12dB (Core)",               2 },
        { 3,  "Notch 12dB (Core)",            2 },
        { 4,  "Jupiter/Diva: LP 24dB",        1 },
        { 5,  "Peak/Virus: BP 24dB",          3 },
        { 6,  "HP 24dB Sculptor",             4 },
        { 7,  "Virus/OB: Band-Reject",        0 },
        { 8,  "Vowel / Formant Notch",        0 },
        { 9,  "Diva: Bite LP 24dB",           4 },
        { 10, "Peak: Overdrive BP",           3 },
        { 11, "Tilt Morph (LP <-> HP)",       2 }
    }};
}

inline std::array<FilterChoiceEntry, 12> getFilter2ChoicesPrioritizedForBank(int selectedBankId) noexcept {
    auto all = getAllFilter2Choices();
    std::stable_partition(all.begin(), all.end(), [selectedBankId](const FilterChoiceEntry& e) {
        return e.synthBankId == selectedBankId;
    });
    return all;
}

} // namespace Redtails::Synth
