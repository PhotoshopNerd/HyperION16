#pragma once
#include <JuceHeader.h>
#include <array>
#include <cmath>
#include <algorithm>

namespace Redtails::FX {

enum class CharacterMode : int {
    Off = 0,
    AnalogBoost,   // Virus TI2-style sub-bass harmonic boost & warmth
    VintageWarm,   // Soft transformer saturation + gentle HF roll-off
    ModernCrisp    // Tight low-end + exciter air shelf
};

struct PartEQParams {
    float lowFreqHz   = 100.0f;   // 30..400 Hz
    float lowGainDb   = 0.0f;     // -16..+16 dB
    float midFreqHz   = 1000.0f;  // 150..8000 Hz
    float midGainDb   = 0.0f;     // -16..+16 dB
    float midQ        = 1.0f;     // 0.3..6.0
    float highFreqHz  = 6000.0f;  // 1500..16000 Hz
    float highGainDb  = 0.0f;     // -16..+16 dB

    CharacterMode characterMode = CharacterMode::Off;
    float characterAmount01 = 0.0f; // 0..1
};

// 3-Band Per-Part EQ + Virus TI2 "Character" / Analog Boost Stage
class PartEQCharacter {
public:
    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(1.0, newSampleRate);
        reset();
        updateCoefficients(lastParams, true);
    }

    void reset() noexcept {
        for (size_t ch = 0; ch < 2; ++ch) {
            lowBand[ch].reset();
            midBand[ch].reset();
            highBand[ch].reset();
            subLpState[ch] = 0.0f;
            airHpState[ch] = 0.0f;
            warmLpState[ch] = 0.0f;
        }
    }

    void processBlock(juce::AudioBuffer<float>& buffer, const PartEQParams& params) noexcept {
        updateCoefficients(params, false);

        const int numSamples = buffer.getNumSamples();
        const int numChannels = std::min(2, buffer.getNumChannels());

        const float charAmt = std::clamp(params.characterAmount01, 0.0f, 1.0f);
        const bool doChar = (params.characterMode != CharacterMode::Off && charAmt > 0.0001f);
        const float srScale = static_cast<float>(44100.0 / std::max(8000.0, sampleRate));
        const float analogAlpha = 1.0f - std::pow(1.0f - 0.015f, srScale);
        const float warmAlpha   = 1.0f - std::pow(1.0f - (0.65f - charAmt * 0.35f), srScale);
        const float crispAlpha  = 1.0f - std::pow(1.0f - 0.35f, srScale);
        const float warmDcBias  = (params.characterMode == CharacterMode::VintageWarm && doChar)
            ? std::tanh(0.08f * charAmt) : 0.0f;

        for (int ch = 0; ch < numChannels; ++ch) {
            const auto c = static_cast<size_t>(ch);
            float* data = buffer.getWritePointer(ch);
            auto& bLow = lowBand[c];
            auto& bMid = midBand[c];
            auto& bHigh = highBand[c];

            for (int i = 0; i < numSamples; ++i) {
                float x = data[i];

                // 3-Band EQ
                x = bLow.process(x);
                x = bMid.process(x);
                x = bHigh.process(x);

                // Character / Analog Boost stage
                if (doChar) {
                    x = processCharacterSample(x, ch, params.characterMode, charAmt,
                                               analogAlpha, warmAlpha, crispAlpha, warmDcBias);
                }

                data[i] = x;
            }
        }
    }

private:
    struct Biquad {
        float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;
        float z1 = 0.0f, z2 = 0.0f;

        void reset() noexcept { z1 = 0.0f; z2 = 0.0f; }

        inline float process(float x) noexcept {
            const float y = b0 * x + z1;
            z1 = b1 * x - a1 * y + z2;
            z2 = b2 * x - a2 * y;
            return y;
        }
    };

    static constexpr double kPi = 3.14159265358979323846;

    void setLowShelf(Biquad& b, float freq, float gainDb) noexcept {
        const double f = std::clamp(static_cast<double>(freq), 20.0, sampleRate * 0.45);
        const double A = std::pow(10.0, static_cast<double>(gainDb) / 40.0);
        const double w0 = 2.0 * kPi * f / sampleRate;
        const double cosw = std::cos(w0);
        const double sinw = std::sin(w0);
        const double alpha = sinw / 2.0 * std::sqrt(2.0); // S = 1.0
        const double twoSqrtAAlpha = 2.0 * std::sqrt(A) * alpha;

        const double a0 = (A + 1.0) + (A - 1.0) * cosw + twoSqrtAAlpha;
        b.b0 = static_cast<float>((A * ((A + 1.0) - (A - 1.0) * cosw + twoSqrtAAlpha)) / a0);
        b.b1 = static_cast<float>((2.0 * A * ((A - 1.0) - (A + 1.0) * cosw)) / a0);
        b.b2 = static_cast<float>((A * ((A + 1.0) - (A - 1.0) * cosw - twoSqrtAAlpha)) / a0);
        b.a1 = static_cast<float>((-2.0 * ((A - 1.0) + (A + 1.0) * cosw)) / a0);
        b.a2 = static_cast<float>(((A + 1.0) + (A - 1.0) * cosw - twoSqrtAAlpha) / a0);
    }

    void setPeak(Biquad& b, float freq, float gainDb, float q) noexcept {
        const double f = std::clamp(static_cast<double>(freq), 20.0, sampleRate * 0.45);
        const double A = std::pow(10.0, static_cast<double>(gainDb) / 40.0);
        const double w0 = 2.0 * kPi * f / sampleRate;
        const double cosw = std::cos(w0);
        const double sinw = std::sin(w0);
        const double alpha = sinw / (2.0 * std::max(0.2, static_cast<double>(q)));

        const double a0 = 1.0 + alpha / A;
        b.b0 = static_cast<float>((1.0 + alpha * A) / a0);
        b.b1 = static_cast<float>((-2.0 * cosw) / a0);
        b.b2 = static_cast<float>((1.0 - alpha * A) / a0);
        b.a1 = static_cast<float>((-2.0 * cosw) / a0);
        b.a2 = static_cast<float>((1.0 - alpha / A) / a0);
    }

    void setHighShelf(Biquad& b, float freq, float gainDb) noexcept {
        const double f = std::clamp(static_cast<double>(freq), 20.0, sampleRate * 0.45);
        const double A = std::pow(10.0, static_cast<double>(gainDb) / 40.0);
        const double w0 = 2.0 * kPi * f / sampleRate;
        const double cosw = std::cos(w0);
        const double sinw = std::sin(w0);
        const double alpha = sinw / 2.0 * std::sqrt(2.0);
        const double twoSqrtAAlpha = 2.0 * std::sqrt(A) * alpha;

        const double a0 = (A + 1.0) - (A - 1.0) * cosw + twoSqrtAAlpha;
        b.b0 = static_cast<float>((A * ((A + 1.0) + (A - 1.0) * cosw + twoSqrtAAlpha)) / a0);
        b.b1 = static_cast<float>((-2.0 * A * ((A - 1.0) + (A + 1.0) * cosw)) / a0);
        b.b2 = static_cast<float>((A * ((A + 1.0) + (A - 1.0) * cosw - twoSqrtAAlpha)) / a0);
        b.a1 = static_cast<float>((2.0 * ((A - 1.0) - (A + 1.0) * cosw)) / a0);
        b.a2 = static_cast<float>(((A + 1.0) - (A - 1.0) * cosw - twoSqrtAAlpha) / a0);
    }

    static inline bool floatChanged(float a, float b) noexcept {
        return std::abs(a - b) > 1.0e-6f;
    }

    void updateCoefficients(const PartEQParams& p, bool force) noexcept {
        if (force || floatChanged(p.lowFreqHz, lastParams.lowFreqHz) || floatChanged(p.lowGainDb, lastParams.lowGainDb)) {
            for (size_t ch = 0; ch < 2; ++ch) setLowShelf(lowBand[ch], p.lowFreqHz, p.lowGainDb);
        }
        if (force || floatChanged(p.midFreqHz, lastParams.midFreqHz) || floatChanged(p.midGainDb, lastParams.midGainDb) || floatChanged(p.midQ, lastParams.midQ)) {
            for (size_t ch = 0; ch < 2; ++ch) setPeak(midBand[ch], p.midFreqHz, p.midGainDb, p.midQ);
        }
        if (force || floatChanged(p.highFreqHz, lastParams.highFreqHz) || floatChanged(p.highGainDb, lastParams.highGainDb)) {
            for (size_t ch = 0; ch < 2; ++ch) setHighShelf(highBand[ch], p.highFreqHz, p.highGainDb);
        }
        lastParams = p;
    }

    inline float processCharacterSample(float x, int ch, CharacterMode mode, float amt,
                                        float analogAlpha, float warmAlpha, float crispAlpha, float warmDcBias) noexcept {
        const auto c = static_cast<size_t>(ch);
        switch (mode) {
            case CharacterMode::AnalogBoost: {
                // Isolate ~110 Hz sub band, saturate softly for punchy analog low-end weight
                subLpState[c] += analogAlpha * (x - subLpState[c]);
                const float boostedSub = std::tanh(subLpState[c] * (1.0f + amt * 3.2f));
                return std::tanh(x + boostedSub * (amt * 0.65f));
            }
            case CharacterMode::VintageWarm: {
                // Asymmetric console saturation + gentle HF tape roll-off
                const float drive = 1.0f + amt * 2.5f;
                const float sat = std::tanh(x * drive + 0.08f * amt) - warmDcBias;
                warmLpState[c] += warmAlpha * (sat - warmLpState[c]);
                return x * (1.0f - amt) + warmLpState[c] * amt;
            }
            case CharacterMode::ModernCrisp: {
                // High-frequency harmonic air exciter (> 4 kHz)
                airHpState[c] += crispAlpha * (x - airHpState[c]);
                const float highs = x - airHpState[c];
                const float excited = std::tanh(highs * (1.0f + amt * 4.0f));
                return x + excited * (amt * 0.45f);
            }
            case CharacterMode::Off:
            default:
                return x;
        }
    }

    double sampleRate = 44100.0;
    PartEQParams lastParams {};
    std::array<Biquad, 2> lowBand {};
    std::array<Biquad, 2> midBand {};
    std::array<Biquad, 2> highBand {};
    std::array<float, 2> subLpState {};
    std::array<float, 2> airHpState {};
    std::array<float, 2> warmLpState {};
};

} // namespace Redtails::FX
