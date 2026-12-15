#pragma once
#include <JuceHeader.h>
#include <array>
#include <cmath>
#include <algorithm>

namespace Redtails::FX {

enum class FreqShiftMode : int {
    FrequencyShift = 0, // Single-sideband Hilbert shifter (up/down Hz)
    StereoSpread,       // Opposite shift L (+Hz) and R (-Hz) for barber-pole width
    RingMod             // Classic stereo DSB ring modulator
};

struct FreqShifterParams {
    FreqShiftMode mode = FreqShiftMode::FrequencyShift;
    float shiftHz = 0.0f;       // -2000..+2000 Hz
    float stereoOffsetHz = 0.0f;// Extra R-channel detune for stereo motion
    float mix01 = 0.0f;         // 0..1 dry/wet
};

// 8th-Order All-Pass Hilbert Transform Frequency Shifter & Stereo Ring Modulator
class FreqShifterEngine {
public:
    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(1.0, newSampleRate);
        invSampleRate = 1.0 / sampleRate;
        reset();
    }

    void reset() noexcept {
        for (size_t ch = 0; ch < 2; ++ch) {
            hilbert[ch].reset();
            phase[ch] = 0.0;
        }
    }

    void processBlock(juce::AudioBuffer<float>& buffer, const FreqShifterParams& params) noexcept {
        const float wet = std::clamp(params.mix01, 0.0f, 1.0f);
        if (wet <= 0.0001f)
            return;

        const float dry = 1.0f - wet;
        const int numSamples = buffer.getNumSamples();
        const int numChannels = std::min(2, buffer.getNumChannels());

        const double freqL = static_cast<double>(params.shiftHz);
        const double freqR = (params.mode == FreqShiftMode::StereoSpread)
            ? static_cast<double>(-params.shiftHz + params.stereoOffsetHz)
            : static_cast<double>(params.shiftHz + params.stereoOffsetHz);

        const double inc[2] = {
            kTwoPi * freqL * invSampleRate,
            kTwoPi * freqR * invSampleRate
        };

        for (int ch = 0; ch < numChannels; ++ch) {
            const auto c = static_cast<size_t>(ch);
            float* data = buffer.getWritePointer(ch);
            auto& h = hilbert[c];
            const double dPh = inc[c];
            const double rotC = std::cos(dPh);
            const double rotS = std::sin(dPh);
            double curC = std::cos(phase[c]);
            double curS = std::sin(phase[c]);

            for (int i = 0; i < numSamples; ++i) {
                const float in = data[i];
                const float cosVal = static_cast<float>(curC);
                const float sinVal = static_cast<float>(curS);

                float shifted = in;
                if (params.mode == FreqShiftMode::RingMod) {
                    shifted = in * cosVal;
                } else {
                    float re = 0.0f, im = 0.0f;
                    h.process(in, re, im);
                    // SSB shift: Re*cos(wt) - Im*sin(wt)
                    shifted = re * cosVal - im * sinVal;
                }

                data[i] = in * dry + shifted * wet;

                const double nextC = curC * rotC - curS * rotS;
                const double nextS = curS * rotC + curC * rotS;
                curC = nextC;
                curS = nextS;
            }
            double endPh = phase[c] + dPh * static_cast<double>(numSamples);
            endPh = std::fmod(endPh, kTwoPi);
            phase[c] = endPh;
        }
    }

private:
    // Olli Niemitalo 90-degree phase-difference IIR All-Pass Hilbert pair
    struct HilbertPair {
        // 4 cascaded 2nd-order allpass sections per branch (a^2 coefficients)
        static constexpr std::array<float, 4> kCoeffA = { 0.6923878f, 0.9360654322959f, 0.9882295226860f, 0.9987488452737f };
        static constexpr std::array<float, 4> kCoeffB = { 0.4021921162426f, 0.8561710882420f, 0.9722909545651f, 0.9952884791278f };

        std::array<float, 4> aX1 {}, aX2 {}, aY1 {}, aY2 {};
        std::array<float, 4> bX1 {}, bX2 {}, bY1 {}, bY2 {};
        float delayB = 0.0f;

        void reset() noexcept {
            aX1.fill(0.0f); aX2.fill(0.0f); aY1.fill(0.0f); aY2.fill(0.0f);
            bX1.fill(0.0f); bX2.fill(0.0f); bY1.fill(0.0f); bY2.fill(0.0f);
            delayB = 0.0f;
        }

        inline void process(float x, float& outReal, float& outImag) noexcept {
            float sigA = x;
            for (size_t s = 0; s < 4; ++s) {
                const float c = kCoeffA[s];
                const float y = c * (sigA + aY2[s]) - aX2[s];
                aX2[s] = aX1[s]; aX1[s] = sigA;
                aY2[s] = aY1[s]; aY1[s] = y;
                sigA = y;
            }

            // 1-sample delay on branch B aligns group delay with branch A
            float sigB = delayB;
            delayB = x;
            for (size_t s = 0; s < 4; ++s) {
                const float c = kCoeffB[s];
                const float y = c * (sigB + bY2[s]) - bX2[s];
                bX2[s] = bX1[s]; bX1[s] = sigB;
                bY2[s] = bY1[s]; bY1[s] = y;
                sigB = y;
            }

            outReal = sigA;
            outImag = sigB;
        }
    };

    static constexpr double kTwoPi = 6.28318530717958647692;
    double sampleRate = 44100.0;
    double invSampleRate = 1.0 / 44100.0;
    std::array<HilbertPair, 2> hilbert {};
    std::array<double, 2> phase {};
};

} // namespace Redtails::FX
