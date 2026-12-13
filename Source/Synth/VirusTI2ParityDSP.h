#pragma once
#include <cmath>
#include <algorithm>
#include <cstdint>

namespace Redtails::Synth {

/**
 * 1. Access Virus TI2-style 5-Stage ADSTR Envelope
 * Adds a bipolar Sustain Slope (Time) stage so held notes can rise or fall continuously.
 */
class ADSTREnvelope
{
public:
    enum class Stage { Idle, Attack, Decay, Sustain, Release };

    void prepare(double sr) noexcept { sampleRate = std::max(1.0, sr); }

    void setParameters(float attackSec, float decaySec, float sustainLvl,
                       float sustainSlope, float releaseSec) noexcept
    {
        attackCoeff  = calcCoeff(std::max(0.001f, attackSec));
        decayCoeff   = calcCoeff(std::max(0.001f, decaySec));
        releaseCoeff = calcCoeff(std::max(0.001f, releaseSec));
        sustainLevel = std::clamp(sustainLvl, 0.0f, 1.0f);
        // sustainSlope in [-1.0, +1.0]: 0.0 = flat sustain, negative = fall, positive = rise
        slopePerSample = (sustainSlope * 0.65f) / static_cast<float>(sampleRate);
    }

    void noteOn() noexcept  { stage = Stage::Attack; }
    void noteOff() noexcept { if (stage != Stage::Idle) stage = Stage::Release; }
    void reset() noexcept   { stage = Stage::Idle; value = 0.0f; }
    bool isActive() const noexcept { return stage != Stage::Idle; }

    float processSample() noexcept
    {
        switch (stage)
        {
            case Stage::Idle:
                return 0.0f;

            case Stage::Attack:
                value += (1.05f - value) * attackCoeff;
                if (value >= 1.0f) { value = 1.0f; stage = Stage::Decay; }
                break;

            case Stage::Decay:
                value += (sustainLevel - value) * decayCoeff;
                if (std::abs(value - sustainLevel) < 1.0e-4f) { value = sustainLevel; stage = Stage::Sustain; }
                break;

            case Stage::Sustain:
                value = std::clamp(value + slopePerSample, 0.0f, 1.0f);
                break;

            case Stage::Release:
                value += (0.0f - value) * releaseCoeff;
                if (value <= 1.0e-5f) { value = 0.0f; stage = Stage::Idle; }
                break;
        }
        return value;
    }

private:
    float calcCoeff(float seconds) const noexcept
    {
        return 1.0f - std::exp(-4.6f / static_cast<float>(seconds * sampleRate));
    }

    double sampleRate = 44100.0;
    Stage stage = Stage::Idle;
    float value = 0.0f;
    float attackCoeff = 0.01f, decayCoeff = 0.002f, releaseCoeff = 0.002f;
    float sustainLevel = 0.7f, slopePerSample = 0.0f;
};

/**
 * 2. Analog 1–4 Pole Cascade Filter with Circuit Overload (Virus TI2 Analog Mode)
 */
class AnalogCascadeFilter
{
public:
    void prepare(double sr) noexcept { sampleRate = std::max(1.0, sr); reset(); }
    void reset() noexcept { s1 = s2 = s3 = s4 = 0.0f; }

    float processSample(float x, float cutoffHz, float reso, float overload, int poles) noexcept
    {
        const float fc = std::clamp(cutoffHz, 20.0f, static_cast<float>(sampleRate * 0.45));
        const float g = std::tan(3.14159265f * fc / static_cast<float>(sampleRate));
        const float G = g / (1.0f + g);

        const float drive = 1.0f + std::clamp(overload, 0.0f, 1.0f) * 3.5f;
        const float k = std::clamp(reso, 0.0f, 1.0f) * 3.85f;

        const float fb = std::tanh(x * drive - k * s4);

        const float v1 = (fb - s1) * G; const float y1 = v1 + s1; s1 = y1 + v1;
        const float v2 = (y1 - s2) * G; const float y2 = v2 + s2; s2 = y2 + v2;
        const float v3 = (y2 - s3) * G; const float y3 = v3 + s3; s3 = y3 + v3;
        const float v4 = (y3 - s4) * G; const float y4 = v4 + s4; s4 = y4 + v4;

        switch (std::clamp(poles, 1, 4))
        {
            case 1: return y1;
            case 2: return y2;
            case 3: return y3;
            default: return y4;
        }
    }

private:
    double sampleRate = 44100.0;
    float s1 = 0.0f, s2 = 0.0f, s3 = 0.0f, s4 = 0.0f;
};

/**
 * 3. Digital Lo-Fi Per-Voice Saturation Modes (Bit Reducer, Rate Reducer, Rectifier, WaveShaper)
 */
class DigitalLoFiSaturation
{
public:
    enum class Mode : int { Off = 0, BitReducer, RateReducer, Rectifier, WaveShaper, LPSat, HPSat };

    void reset() noexcept { holdSample = 0.0f; holdCounter = 0.0f; lpState = 0.0f; }

    float processSample(float x, Mode mode, float amount) noexcept
    {
        const float amt = std::clamp(amount, 0.0f, 1.0f);
        if (mode == Mode::Off || amt <= 1.0e-5f)
            return x;

        switch (mode)
        {
            case Mode::BitReducer:
            {
                const float bits = 16.0f - amt * 13.0f; // 16-bit down to 3-bit
                const float steps = std::pow(2.0f, bits);
                return std::round(x * steps) / steps;
            }
            case Mode::RateReducer:
            {
                const float stride = 1.0f + amt * 31.0f;
                holdCounter += 1.0f;
                if (holdCounter >= stride)
                {
                    holdCounter -= stride;
                    holdSample = x;
                }
                return holdSample;
            }
            case Mode::Rectifier:
                return x * (1.0f - amt) + std::abs(x) * amt;

            case Mode::WaveShaper:
                return std::sin(x * (1.0f + amt * 4.5f));

            case Mode::LPSat:
                lpState += (std::tanh(x * (1.0f + amt * 3.0f)) - lpState) * (1.0f - amt * 0.85f);
                return lpState;

            case Mode::HPSat:
                lpState += (x - lpState) * (0.05f + amt * 0.4f);
                return std::tanh((x - lpState) * (1.0f + amt * 3.0f));

            default:
                return x;
        }
    }

private:
    float holdSample = 0.0f;
    float holdCounter = 0.0f;
    float lpState = 0.0f;
};

/**
 * 4. Knob Quantize (Clock-Stepped Parameter S&H)
 */
class KnobQuantizer
{
public:
    void reset() noexcept { sampleCounter = 0; heldValue = 0.0f; initialized = false; }

    float process(float inputValue, int samplesPerStep) noexcept
    {
        if (samplesPerStep <= 1)
            return inputValue;

        if (!initialized)
        {
            heldValue = inputValue;
            initialized = true;
        }

        if (++sampleCounter >= samplesPerStep)
        {
            sampleCounter = 0;
            heldValue = inputValue;
        }
        return heldValue;
    }

private:
    int sampleCounter = 0;
    float heldValue = 0.0f;
    bool initialized = false;
};

} // namespace Redtails::Synth
