#pragma once
#include <JuceHeader.h>
#include <vector>
#include <array>
#include <cmath>
#include <algorithm>

namespace Redtails::FX {

enum class DelayTopology : int {
    Stereo = 0,
    PingPong,
    DualTap
};

struct FilterDelayParams {
    DelayTopology topology = DelayTopology::PingPong;
    float timeLeftMs = 375.0f;     // 10..2000 ms
    float timeRightMs = 500.0f;    // Used in Stereo / DualTap
    float feedback01 = 0.45f;      // 0..0.95
    float lpCutoffHz = 6500.0f;    // Feedback low-pass filter
    float hpCutoffHz = 120.0f;     // Feedback high-pass filter
    float resonance01 = 0.15f;     // Filter color resonance
    float flutterRateHz = 0.6f;    // Tape flutter LFO rate (0.1..8 Hz)
    float flutterDepthMs = 0.8f;   // Tape flutter depth (0..6 ms)
    float saturation01 = 0.2f;     // Tape warmth in feedback loop
    float mix01 = 0.0f;            // 0..1 dry/wet (bypassed by default)
};

// Virus TI2-Style Modulated Tape / Resonant Filter Delay
class FilterDelayEngine {
public:
    void prepare(double newSampleRate) {
        sampleRate = std::max(1.0, newSampleRate);
        // Allocate power-of-two buffer supporting up to ~2.5 seconds at 96 kHz
        int req = static_cast<int>(sampleRate * 2.5) + 64;
        int sz = 1;
        while (sz < req) sz <<= 1;
        bufMask = sz - 1;
        delayBuf[0].assign(static_cast<size_t>(sz), 0.0f);
        delayBuf[1].assign(static_cast<size_t>(sz), 0.0f);
        reset();
    }

    void reset() noexcept {
        for (size_t ch = 0; ch < 2; ++ch) {
            std::fill(delayBuf[ch].begin(), delayBuf[ch].end(), 0.0f);
            svfIc1[ch] = 0.0f;
            svfIc2[ch] = 0.0f;
            hpState[ch] = 0.0f;
        }
        writePos = 0;
        lfoPhase = 0.0;
        smoothedDelayL = 0.0f;
        smoothedDelayR = 0.0f;
    }

    void processBlock(juce::AudioBuffer<float>& buffer, const FilterDelayParams& p) noexcept {
        if (delayBuf[0].empty()) return;
        const float wet = std::clamp(p.mix01, 0.0f, 1.0f);
        if (wet <= 0.0001f) return;

        const float dry = 1.0f - wet;
        const int numSamples = buffer.getNumSamples();
        const bool isStereo = (buffer.getNumChannels() >= 2);
        float* left = buffer.getWritePointer(0);
        float* right = isStereo ? buffer.getWritePointer(1) : nullptr;

        const float maxDelay = static_cast<float>(bufMask - 8);
        const float targetL = std::clamp(p.timeLeftMs * 0.001f * static_cast<float>(sampleRate), 4.0f, maxDelay);
        const float targetR = std::clamp(p.timeRightMs * 0.001f * static_cast<float>(sampleRate), 4.0f, maxDelay);

        if (smoothedDelayL < 1.0f) { smoothedDelayL = targetL; smoothedDelayR = targetR; }

        const float fb = std::clamp(p.feedback01, 0.0f, 0.96f);
        const float flutterSamples = std::clamp(p.flutterDepthMs, 0.0f, 8.0f) * 0.001f * static_cast<float>(sampleRate);
        const double lfoInc = (6.28318530718 * std::clamp(p.flutterRateHz, 0.05f, 10.0f)) / sampleRate;

        // Precompute SVF LP and 1-pole HP coefficients for the block
        const float lpF = std::clamp(p.lpCutoffHz, 80.0f, static_cast<float>(sampleRate) * 0.42f);
        const float g = std::tan(3.14159265f * lpF / static_cast<float>(sampleRate));
        const float k = 2.0f - 1.85f * std::clamp(p.resonance01, 0.0f, 0.95f);
        const float a1 = 1.0f / (1.0f + g * (g + k));
        const float a2 = g * a1;
        const float a3 = g * a2;

        const float hpF = std::clamp(p.hpCutoffHz, 20.0f, 4000.0f);
        const float hpAlpha = 1.0f - std::exp(-6.2831853f * hpF / static_cast<float>(sampleRate));
        const float satDrive = 1.0f + std::clamp(p.saturation01, 0.0f, 1.0f) * 2.5f;
        const float invTanhSatDrive = 1.0f / std::tanh(satDrive);
        const double rotC = std::cos(lfoInc);
        const double rotS = std::sin(lfoInc);
        double lfoC = std::cos(lfoPhase);
        double lfoS = std::sin(lfoPhase);

        for (int i = 0; i < numSamples; ++i) {
            smoothedDelayL += 0.0015f * (targetL - smoothedDelayL);
            smoothedDelayR += 0.0015f * (targetR - smoothedDelayR);

            const float modL = static_cast<float>(lfoS) * flutterSamples;
            const float modR = static_cast<float>(lfoC) * flutterSamples;
            const double nextC = lfoC * rotC - lfoS * rotS;
            const double nextS = lfoS * rotC + lfoC * rotS;
            lfoC = nextC;
            lfoS = nextS;

            const float dL = readHermite(0, std::clamp(smoothedDelayL + modL, 2.0f, maxDelay));
            const float dR = readHermite(1, std::clamp(smoothedDelayR + modR, 2.0f, maxDelay));

            // Filter + saturate feedback returns
            const float fL = processFeedbackFilter(0, dL, a1, a2, a3, hpAlpha, satDrive, invTanhSatDrive);
            const float fR = processFeedbackFilter(1, dR, a1, a2, a3, hpAlpha, satDrive, invTanhSatDrive);

            const float inL = left[i];
            const float inR = isStereo ? right[i] : inL;

            const auto wIdx = static_cast<size_t>(writePos);
            if (p.topology == DelayTopology::PingPong) {
                const float monoIn = 0.5f * (inL + inR);
                delayBuf[0][wIdx] = monoIn + fR * fb;
                delayBuf[1][wIdx] = fL * fb;
            } else if (p.topology == DelayTopology::DualTap) {
                delayBuf[0][wIdx] = inL + fL * fb;
                delayBuf[1][wIdx] = inR + (0.5f * fL + 0.5f * fR) * fb;
            } else { // Stereo
                delayBuf[0][wIdx] = inL + fL * fb;
                delayBuf[1][wIdx] = inR + fR * fb;
            }

            left[i] = inL * dry + dL * wet;
            if (isStereo)
                right[i] = inR * dry + dR * wet;

            writePos = (writePos + 1) & bufMask;
        }
        lfoPhase = std::fmod(lfoPhase + lfoInc * static_cast<double>(numSamples), 6.28318530718);
    }

private:
    inline float readHermite(int ch, float delaySamples) const noexcept {
        float readF = static_cast<float>(writePos) - delaySamples;
        if (readF < 0.0f) readF += static_cast<float>(bufMask + 1);

        const int i1 = static_cast<int>(readF) & bufMask;
        const int i0 = (i1 - 1) & bufMask;
        const int i2 = (i1 + 1) & bufMask;
        const int i3 = (i1 + 2) & bufMask;
        const float t = readF - std::floor(readF);

        const auto& b = delayBuf[static_cast<size_t>(ch)];
        const float y0 = b[static_cast<size_t>(i0)], y1 = b[static_cast<size_t>(i1)],
                    y2 = b[static_cast<size_t>(i2)], y3 = b[static_cast<size_t>(i3)];
        const float c0 = y1;
        const float c1 = 0.5f * (y2 - y0);
        const float c2 = y0 - 2.5f * y1 + 2.0f * y2 - 0.5f * y3;
        const float c3 = 0.5f * (y3 - y0) + 1.5f * (y1 - y2);
        return ((c3 * t + c2) * t + c1) * t + c0;
    }

    inline float processFeedbackFilter(int ch, float x, float a1, float a2, float a3,
                                       float hpAlpha, float satDrive, float invTanhSatDrive) noexcept
    {
        const auto c = static_cast<size_t>(ch);
        // High-pass DC / mud removal
        hpState[c] += hpAlpha * (x - hpState[c]);
        const float hpOut = x - hpState[c];

        // Resonant TPT SVF Low-pass
        const float v3 = hpOut - svfIc2[c];
        const float v1 = a1 * svfIc1[c] + a2 * v3;
        const float v2 = svfIc2[c] + a2 * svfIc1[c] + a3 * v3;
        svfIc1[c] = 2.0f * v1 - svfIc1[c];
        svfIc2[c] = 2.0f * v2 - svfIc2[c];

        // Soft tape saturation in feedback loop
        return std::tanh(v2 * satDrive) * invTanhSatDrive;
    }

    double sampleRate = 44100.0;
    int bufMask = 0;
    int writePos = 0;
    double lfoPhase = 0.0;
    float smoothedDelayL = 0.0f;
    float smoothedDelayR = 0.0f;
    std::array<std::vector<float>, 2> delayBuf {};
    std::array<float, 2> svfIc1 {}, svfIc2 {}, hpState {};
};

} // namespace Redtails::FX
