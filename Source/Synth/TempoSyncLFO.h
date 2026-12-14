#pragma once
#include <cmath>
#include <algorithm>
#include <cstdint>

namespace Redtails::Synth {

enum class LFOWaveform : int {
    Sine = 0,
    Triangle = 1,
    SawUp = 2,
    RampDown = 3,
    Square = 4,
    SampleAndHold = 5,
    SmoothRandom = 6
};

enum class LFOSyncDivision : int {
    Div4_1 = 0,  // 4 Bars (16 beats)
    Div2_1 = 1,  // 2 Bars (8 beats)
    Div1_1 = 2,  // 1 Bar (4 beats)
    Div1_2D = 3, // Dotted 1/2 (3 beats)
    Div1_2 = 4,  // 1/2 (2 beats)
    Div1_2T = 5, // Triplet 1/2 (4/3 beats)
    Div1_4D = 6, // Dotted 1/4 (1.5 beats)
    Div1_4 = 7,  // 1/4 (1 beat)
    Div1_4T = 8, // Triplet 1/4 (2/3 beat)
    Div1_8D = 9, // Dotted 1/8 (0.75 beat)
    Div1_8 = 10, // 1/8 (0.5 beat)
    Div1_8T = 11,// Triplet 1/8 (1/3 beat)
    Div1_16 = 12,// 1/16 (0.25 beat)
    Div1_32 = 13 // 1/32 (0.125 beat)
};

enum class LFOMode : int {
    Poly = 0,
    Mono = 1,
    EnvOneShot = 2
};

class TempoSyncLFO {
public:
    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(8000.0, newSampleRate);
        invSampleRate = 1.0 / sampleRate;
    }

    void triggerNoteOn(bool retrigger, double startPhase = 0.0) noexcept {
        if (retrigger || lfoMode == LFOMode::EnvOneShot) {
            phase = std::fmod(std::max(0.0, startPhase), 1.0);
            oneShotFinished = false;
            prevSH = currentSH;
            currentSH = nextRandomBipolar();
            fadeGain = (fadeTimeSec <= 0.001f) ? 1.0f : 0.0f;
        }
    }

    void setExtendedParameters(LFOMode mode, float contourAmt, float keyFollowAmt, int midiNote = 60) noexcept {
        lfoMode = mode;
        contour = std::clamp(contourAmt, -1.0f, 1.0f);
        keyFollow = std::clamp(keyFollowAmt, 0.0f, 1.0f);
        currentMidiNote = std::clamp(midiNote, 0, 127);
    }

    void setParameters(LFOWaveform wave,
                       bool syncToHost,
                       float freeRateHz,
                       LFOSyncDivision division,
                       double hostBpm,
                       float fadeSeconds = 0.0f,
                       float rateModOctaves = 0.0f) noexcept
    {
        waveform = wave;
        fadeTimeSec = std::max(0.0f, fadeSeconds);

        double baseHz = static_cast<double>(std::clamp(freeRateHz, 0.01f, 100.0f));
        if (syncToHost) {
            static constexpr double kBeatsPerCycle[14] = {
                16.0, 8.0, 4.0, 3.0, 2.0, 4.0 / 3.0,
                1.5, 1.0, 2.0 / 3.0, 0.75, 0.5, 1.0 / 3.0, 0.25, 0.125
            };
            const int divIdx = std::clamp(static_cast<int>(division), 0, 13);
            const double bpm = std::clamp(hostBpm, 20.0, 300.0);
            const double beatsPerSec = bpm / 60.0;
            baseHz = beatsPerSec / kBeatsPerCycle[divIdx];
        }

        const double keyOctaves = (keyFollow > 0.001f)
            ? (static_cast<double>(currentMidiNote - 60) / 12.0) * static_cast<double>(keyFollow)
            : 0.0;
        const double totalModOct = std::clamp(static_cast<double>(rateModOctaves) + keyOctaves, -4.0, 4.0);
        const double modMult = (std::abs(totalModOct) > 1.0e-6) ? std::pow(2.0, totalModOct) : 1.0;
        effectiveHz = std::clamp(baseHz * modMult, 0.01, 120.0);
    }

    // Advances LFO by `numSamples` (control-rate block) and returns bipolar value [-1.0 .. +1.0]
    inline float advanceBlock(int numSamples) noexcept {
        const double dt = static_cast<double>(std::max(1, numSamples)) * invSampleRate;
        if (lfoMode == LFOMode::EnvOneShot && oneShotFinished) {
            currentOutput = evaluateWaveform(1.0) * fadeGain;
            return currentOutput;
        }

        const double prevPhase = phase;
        phase += effectiveHz * dt;

        if (phase >= 1.0) {
            if (lfoMode == LFOMode::EnvOneShot) {
                phase = 1.0;
                oneShotFinished = true;
            } else {
                phase -= std::floor(phase);
                prevSH = currentSH;
                currentSH = nextRandomBipolar();
            }
        } else if (prevPhase < 0.5 && phase >= 0.5 && waveform == LFOWaveform::SampleAndHold) {
            // Half-cycle refresh keeps S&H snappy
            prevSH = currentSH;
            currentSH = nextRandomBipolar();
        }

        if (fadeTimeSec > 0.001f && fadeGain < 1.0f) {
            fadeGain = std::min(1.0f, fadeGain + static_cast<float>(dt) / fadeTimeSec);
        } else {
            fadeGain = 1.0f;
        }

        currentOutput = evaluateWaveform(phase) * fadeGain;
        return currentOutput;
    }

    float getCurrentValue() const noexcept {
        return currentOutput;
    }

private:
    float evaluateWaveform(double p) const noexcept {
        constexpr double kTwoPi = 6.28318530717958647692;
        // Apply TI2-style contour phase warping (-1..+1)
        if (std::abs(contour) > 0.001f && waveform != LFOWaveform::SampleAndHold) {
            const double expVal = std::pow(2.0, static_cast<double>(-contour) * 1.6);
            p = std::pow(std::clamp(p, 0.0, 1.0), expVal);
        }
        switch (waveform) {
            case LFOWaveform::Sine:
                return static_cast<float>(std::sin(kTwoPi * p));

            case LFOWaveform::Triangle:
                return static_cast<float>((p < 0.5) ? (4.0 * p - 1.0) : (3.0 - 4.0 * p));

            case LFOWaveform::SawUp:
                return static_cast<float>(2.0 * p - 1.0);

            case LFOWaveform::RampDown:
                return static_cast<float>(1.0 - 2.0 * p);

            case LFOWaveform::Square:
                return (p < 0.5) ? 1.0f : -1.0f;

            case LFOWaveform::SampleAndHold:
                return currentSH;

            case LFOWaveform::SmoothRandom: {
                // Cosine-interpolated smooth random walk
                const float t = static_cast<float>(0.5 * (1.0 - std::cos(3.14159265358979323846 * p)));
                return prevSH + (currentSH - prevSH) * t;
            }
        }
        return 0.0f;
    }

    float nextRandomBipolar() noexcept {
        rngState = rngState * 1664525u + 1013904223u;
        const float uni = static_cast<float>(rngState & 0x00FFFFFFu) / static_cast<float>(0x01000000u);
        return uni * 2.0f - 1.0f;
    }

    double sampleRate = 48000.0;
    double invSampleRate = 1.0 / 48000.0;
    double phase = 0.0;
    double effectiveHz = 1.0;

    LFOWaveform waveform = LFOWaveform::Triangle;
    LFOMode lfoMode = LFOMode::Poly;
    float contour = 0.0f;
    float keyFollow = 0.0f;
    int currentMidiNote = 60;
    bool oneShotFinished = false;
    float fadeTimeSec = 0.0f;
    float fadeGain = 1.0f;

    uint32_t rngState = 0x5A17C391u;
    float prevSH = 0.0f;
    float currentSH = 0.25f;
    float currentOutput = 0.0f;
};

} // namespace Redtails::Synth
