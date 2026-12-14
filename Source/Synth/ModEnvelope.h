#pragma once
#include <cmath>
#include <algorithm>

namespace Redtails::Synth {

// =========================================================================
// Analog RC-Curved ADSR Envelope Generator
// Models exponential capacitor charge/discharge behavior of Jupiter-8 /
// Prophet-5 / Diva hardware envelopes with per-voice RC time scaling.
// =========================================================================
class AnalogEnvelope {
public:
    enum class Stage {
        Idle = 0,
        Attack,
        Decay,
        Sustain,
        Release
    };

    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(8000.0, newSampleRate);
        coeffsValid = false;
        recalculateCoefficients();
    }

    void setParameters(float attackSec, float decaySec, float sustainLevel, float releaseSec,
                       float rcScale = 1.0f, float newSustainSlope = 0.0f) noexcept {
        const float scale = std::clamp(rcScale, 0.5f, 2.0f);
        const float newAttack  = std::max(0.0005f, attackSec * scale);
        const float newDecay   = std::max(0.0015f, decaySec * scale);
        const float newSustain = std::clamp(sustainLevel, 0.0f, 1.0f);
        const float newRelease = std::max(0.0020f, releaseSec * scale);
        const float newSlope   = std::clamp(newSustainSlope, -1.0f, 1.0f);

        if (coeffsValid
            && std::abs(newAttack  - attackTime)   < 1.0e-6f
            && std::abs(newDecay   - decayTime)    < 1.0e-6f
            && std::abs(newSustain - sustain)      < 1.0e-6f
            && std::abs(newRelease - releaseTime)  < 1.0e-6f
            && std::abs(newSlope   - sustainSlope) < 1.0e-6f)
        {
            return;
        }

        attackTime   = newAttack;
        decayTime    = newDecay;
        sustain      = newSustain;
        releaseTime  = newRelease;
        sustainSlope = newSlope;
        recalculateCoefficients();
    }

    void noteOn() noexcept {
        stage = Stage::Attack;
    }

    void noteOff() noexcept {
        if (stage != Stage::Idle)
            stage = Stage::Release;
    }

    void reset() noexcept {
        stage = Stage::Idle;
        value = 0.0f;
    }

    bool isActive() const noexcept {
        return stage != Stage::Idle;
    }

    float getCurrentValue() const noexcept {
        return value;
    }

    inline float getNextSample() noexcept {
        switch (stage) {
            case Stage::Idle:
                return 0.0f;

            case Stage::Attack:
                // Analog RC charging toward 1.25f so 1.0f threshold is crossed briskly
                value = attackBase + value * attackCoef;
                if (value >= 1.0f) {
                    value = 1.0f;
                    stage = Stage::Decay;
                }
                return value;

            case Stage::Decay:
                value = decayBase + value * decayCoef;
                if (value <= sustain + 1.0e-5f) {
                    value = sustain;
                    stage = Stage::Sustain;
                }
                return value;

            case Stage::Sustain:
                if (std::abs(sustainSlope) > 0.001f) {
                    const float target = (sustainSlope > 0.0f) ? 1.0f : 0.0f;
                    value += (target - value) * sustainSlopeCoef;
                    value = std::clamp(value, 0.0f, 1.0f);
                } else {
                    value = sustain;
                }
                return value;

            case Stage::Release:
                value = releaseBase + value * releaseCoef;
                if (value <= 1.0e-4f) {
                    value = 0.0f;
                    stage = Stage::Idle;
                }
                return value;
        }
        return 0.0f;
    }

private:
    void recalculateCoefficients() noexcept {
        // Compute one-pole exponential coefficients for each stage
        const double attackSamples  = std::max(1.0, static_cast<double>(attackTime)  * sampleRate);
        const double decaySamples   = std::max(1.0, static_cast<double>(decayTime)   * sampleRate);
        const double releaseSamples = std::max(1.0, static_cast<double>(releaseTime) * sampleRate);

        constexpr double kAttackTarget  = 1.25;
        constexpr double kDecayRatio    = 0.001; // -60 dB decay curve
        constexpr double kReleaseRatio  = 0.0005;

        attackCoef = static_cast<float>(std::exp(-std::log((kAttackTarget) / (kAttackTarget - 1.0)) / attackSamples));
        attackBase = static_cast<float>(kAttackTarget * (1.0 - static_cast<double>(attackCoef)));

        decayCoef = static_cast<float>(std::exp(std::log(kDecayRatio) / decaySamples));
        decayBase = sustain * (1.0f - decayCoef);

        releaseCoef = static_cast<float>(std::exp(std::log(kReleaseRatio) / releaseSamples));
        releaseBase = -0.0002f * (1.0f - releaseCoef);

        // Sustain slope time: 0.25s at |slope|=1.0 up to ~12s at small slopes
        const double absSlope = static_cast<double>(std::abs(sustainSlope));
        if (absSlope > 0.001) {
            const double slopeTimeSec = 0.25 + (1.0 - absSlope) * (1.0 - absSlope) * 11.75;
            const double slopeSamples = std::max(1.0, slopeTimeSec * sampleRate);
            sustainSlopeCoef = static_cast<float>(1.0 - std::exp(-3.0 / slopeSamples));
        } else {
            sustainSlopeCoef = 0.0f;
        }

        coeffsValid = true;
    }

    double sampleRate = 48000.0;
    float attackTime   = 0.008f;
    float decayTime    = 0.30f;
    float sustain      = 0.78f;
    float releaseTime  = 0.38f;
    float sustainSlope = 0.0f;
    bool  coeffsValid  = false;

    float attackCoef       = 0.99f, attackBase  = 0.01f;
    float decayCoef        = 0.99f, decayBase   = 0.0f;
    float releaseCoef      = 0.99f, releaseBase = 0.0f;
    float sustainSlopeCoef = 0.0f;

    Stage stage = Stage::Idle;
    float value = 0.0f;
};

} // namespace Redtails::Synth
