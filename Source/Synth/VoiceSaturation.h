#pragma once
#include <JuceHeader.h>
#include <cmath>
#include <algorithm>

namespace Redtails::Synth {

enum class SaturationCurve : int {
    Off = 0,
    SoftClip,       // Warm tanh analog saturation
    HardClip,       // Diode hard clip
    WaveShaper,     // Chebyshev-style harmonic folder
    AsymTube,       // Asymmetric 2nd-harmonic triode bias
    Rectifier,      // Full-wave rectifier (octave-up fuzz)
    BitReducer,     // Quantization bit-crusher
    RateReducer,    // Sample-and-hold decimation
    LowPassSat,     // Pre-emphasis bass saturation
    HighPassSat     // Pre-emphasis fizz/air saturation
};

enum class SaturationRouting : int {
    PreFilter = 0,
    BetweenFilters = 1,
    PostFilter = 2
};

class VoiceSaturation {
public:
    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(1.0, newSampleRate);
        reset();
    }

    void reset() noexcept {
        lpState = 0.0f;
        hpState = 0.0f;
        holdSample = 0.0f;
        holdCounter = 0.0f;
    }

    inline float processSample(float x, SaturationCurve curve, float drive01) noexcept {
        if (curve == SaturationCurve::Off || drive01 <= 0.0001f)
            return x;

        const float d = std::clamp(drive01, 0.0f, 1.0f);
        const float gain = 1.0f + d * 14.0f; // Up to ~23.5 dB drive

        switch (curve) {
            case SaturationCurve::SoftClip:
                return std::tanh(x * gain) / std::tanh(gain * 0.5f + 0.5f);

            case SaturationCurve::HardClip:
                return std::clamp(x * gain, -1.0f, 1.0f);

            case SaturationCurve::WaveShaper: {
                const float driven = x * (1.0f + d * 6.0f);
                return std::sin(driven * 1.5707963f);
            }

            case SaturationCurve::AsymTube: {
                const float biased = x * gain + 0.25f * d;
                const float shaped = (biased >= 0.0f)
                    ? std::tanh(biased)
                    : std::tanh(biased * 0.65f);
                return shaped - std::tanh(0.25f * d); // DC offset removal
            }

            case SaturationCurve::Rectifier: {
                const float rect = std::abs(x * (1.0f + d * 3.0f)) * 2.0f - 1.0f;
                return x * (1.0f - d) + std::clamp(rect, -1.0f, 1.0f) * d;
            }

            case SaturationCurve::BitReducer: {
                // 16-bit down to 2-bit
                const float bits = 16.0f - d * 14.0f;
                const float steps = std::pow(2.0f, bits);
                return std::round(x * steps) / steps;
            }

            case SaturationCurve::RateReducer: {
                // Downsample factor from 1x to 48x
                const float step = 1.0f + d * d * 47.0f;
                holdCounter += 1.0f;
                if (holdCounter >= step) {
                    holdCounter -= step;
                    holdSample = x;
                }
                return holdSample;
            }

            case SaturationCurve::LowPassSat: {
                // 1-pole LP (~350 Hz) pushed into soft clip, blended with dry highs
                const float alpha = 0.05f;
                lpState += alpha * (x - lpState);
                const float highs = x - lpState;
                return std::tanh(lpState * gain) + highs * 0.85f;
            }

            case SaturationCurve::HighPassSat: {
                // 1-pole HP (~1.2 kHz) pushed into soft clip, preserving clean sub
                const float alpha = 0.16f;
                hpState += alpha * (x - hpState);
                const float highs = x - hpState;
                return hpState + std::tanh(highs * gain);
            }

            default:
                return x;
        }
    }

private:
    double sampleRate = 44100.0;
    float lpState = 0.0f;
    float hpState = 0.0f;
    float holdSample = 0.0f;
    float holdCounter = 0.0f;
};

} // namespace Redtails::Synth
