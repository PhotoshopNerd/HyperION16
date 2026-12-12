#pragma once
#include <JuceHeader.h>
#include <cmath>
#include <algorithm>

namespace SingleSuite {

enum class LFOWaveform {
    Sine = 0,
    Triangle = 1,
    Square = 2,
    RampUp = 3
};

class QuadratureLFO {
public:
    void prepare(double sr) noexcept {
        sampleRate = std::max(1.0f, static_cast<float>(sr));
        invSampleRate = 1.0f / sampleRate;
        lastRateHz = -1.0f;
        reset();
    }

    void reset() noexcept {
        phase = 0.0f;
        oscSin = 0.0f;
        oscCos = 1.0f;
        renormCounter = 0;
    }

    inline void setRateHz(float hz) noexcept {
        const float clamped = std::clamp(hz, 0.01f, 30.0f);
        if (std::abs(clamped - lastRateHz) < 1.0e-5f)
            return;
        lastRateHz = clamped;
        phaseInc = clamped * invSampleRate;
        const float w = phaseInc * juce::MathConstants<float>::twoPi;
        cosInc = std::cos(w);
        sinInc = std::sin(w);
    }

    // Zero-trig quadrature sine/cosine generator:
    // outSin = sin(theta), outCos = cos(theta) = sin(theta + 90 deg)
    inline void nextQuadSine(float& outSin, float& outCos) noexcept {
        outSin = oscSin;
        outCos = oscCos;

        const float nextSin = oscSin * cosInc + oscCos * sinInc;
        const float nextCos = oscCos * cosInc - oscSin * sinInc;
        oscSin = nextSin;
        oscCos = nextCos;

        if ((++renormCounter & 255) == 0) {
            const float invMag = 1.5f - 0.5f * (oscSin * oscSin + oscCos * oscCos);
            oscSin *= invMag;
            oscCos *= invMag;
        }
    }

    // Returns unipolar [0..1] L/R modulation values with configurable stereo phase offset (0..0.5 cycles)
    inline void nextStereo(LFOWaveform shape, float stereoPhaseOffsetCycles, float& outL, float& outR) noexcept {
        const float pL = phase;
        float pR = phase + stereoPhaseOffsetCycles;
        if (pR >= 1.0f) pR -= 1.0f;

        outL = evaluate(shape, pL);
        outR = evaluate(shape, pR);

        phase += phaseInc;
        if (phase >= 1.0f) phase -= 1.0f;
    }

    // Returns bipolar [-1..1] sine at current phase + offset (in cycles) without advancing
    inline float sampleSineAtOffset(float phaseOffsetCycles) const noexcept {
        float p = phase + phaseOffsetCycles;
        if (p >= 1.0f) p -= 1.0f;
        return std::sin(p * juce::MathConstants<float>::twoPi);
    }

    inline void advance() noexcept {
        phase += phaseInc;
        if (phase >= 1.0f) phase -= 1.0f;
    }

private:
    static inline float evaluate(LFOWaveform shape, float p) noexcept {
        switch (shape) {
            case LFOWaveform::Sine:
                return 0.5f + 0.5f * std::sin(p * juce::MathConstants<float>::twoPi);
            case LFOWaveform::Triangle:
                return (p < 0.5f) ? (p * 2.0f) : (2.0f - p * 2.0f);
            case LFOWaveform::Square: {
                const float s = std::sin(p * juce::MathConstants<float>::twoPi);
                return 0.5f + 0.5f * std::tanh(s * 6.0f);
            }
            case LFOWaveform::RampUp:
                return p;
            default:
                return 0.5f + 0.5f * std::sin(p * juce::MathConstants<float>::twoPi);
        }
    }

    float sampleRate = 48000.0f;
    float invSampleRate = 1.0f / 48000.0f;
    float lastRateHz = -1.0f;
    float phase = 0.0f;
    float phaseInc = 0.0001f;

    float oscSin = 0.0f;
    float oscCos = 1.0f;
    float cosInc = 1.0f;
    float sinInc = 0.0f;
    int   renormCounter = 0;
};

} // namespace SingleSuite
