#ifndef HYPERION16_WAVETABLE_OSCILLATOR_H
#define HYPERION16_WAVETABLE_OSCILLATOR_H

#include "HyperionUnisonEngine.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace hyperion16 {

class WavetableOscillator {
public:
    static constexpr std::size_t kMaxUnisonVoices = 16;
    static constexpr std::size_t kTableSize = 2048;
    static constexpr std::size_t kNumFrames = 8;
    static constexpr std::size_t kNumMipLevels = 10;

    enum class WaveformType {
        Saw = 0,
        Square = 1,
        Pulse = 2,
        Triangle = 3,
        Sine = 4,
        Wavetable = 5
    };

    void prepare(double sampleRate) noexcept {
        sampleRate_ = std::max(1.0, sampleRate);
        preparedSampleRate_ = true;
        buildDefaultTables();
        for (std::size_t v = 0; v < kMaxUnisonVoices; ++v) {
            hpfL_[v].prepare(sampleRate_);
            hpfR_[v].prepare(sampleRate_);
        }
        recomputeUnisonWeights(false);
    }

    void setWaveform(WaveformType wf) noexcept {
        waveform_ = wf;
    }

    void setFramePosition(double framePos) noexcept {
        framePos_ = std::clamp(framePos, 0.0, static_cast<double>(kNumFrames - 1));
    }

    void setPulseWidth(double pw) noexcept {
        pulseWidth_ = std::clamp(pw, 0.05, 0.95);
    }

    void setUnisonParameters(
        int numVoices,
        unison::UnisonMode mode,
        double detuneAmount,
        double mixAmount,
        double stereoWidth,
        bool randomizePhaseOnNote = true,
        bool enableFundamentalHpf = true,
        double hpfCutoffMultiplier = 1.0) noexcept
    {
        const int clampedVoices = std::clamp(numVoices, 1, static_cast<int>(kMaxUnisonVoices));
        numVoices_ = static_cast<std::size_t>(clampedVoices);
        mode_ = mode;
        detuneAmount_ = std::clamp(detuneAmount, 0.0, 1.0);
        mixAmount_ = std::clamp(mixAmount, 0.0, 1.0);
        stereoWidth_ = std::clamp(stereoWidth, 0.0, 1.0);
        randomizePhaseOnNote_ = randomizePhaseOnNote;
        enableFundamentalHpf_ = enableFundamentalHpf;
        hpfCutoffMultiplier_ = std::clamp(hpfCutoffMultiplier, 0.25, 4.0);
        recomputeUnisonWeights(false);
    }

    void startNote(double baseFreqHz, uint32_t noteSeed = 0) noexcept {
        baseFreqHz_ = std::max(0.001, baseFreqHz);
        if (noteSeed != 0) {
            rngState_ = noteSeed;
        } else {
            rngState_ = rngState_ * 1664525u + 1013904223u;
        }
        recomputeUnisonWeights(true);
        for (std::size_t v = 0; v < kMaxUnisonVoices; ++v) {
            phases_[v] = voices_[v].startPhase;
            hpfL_[v].reset();
            hpfR_[v].reset();
        }
    }

    void processSample(double baseFreqHz, double freqMultiplier, double& outL, double& outR) noexcept {
        const double f0 = std::max(0.001, baseFreqHz * freqMultiplier);
        double sumL = 0.0;
        double sumR = 0.0;

        for (std::size_t v = 0; v < numVoices_; ++v) {
            const double voiceFreq = std::clamp(f0 * voices_[v].detuneRatio, 0.001, 0.48 * sampleRate_);
            const double phaseInc = voiceFreq / sampleRate_;
            const double sampleVal = evalVoiceWaveform(v, phases_[v], voiceFreq);

            phases_[v] += phaseInc;
            if (phases_[v] >= 1.0) {
                phases_[v] -= std::floor(phases_[v]);
            }

            double vL = sampleVal * voices_[v].gainL;
            double vR = sampleVal * voices_[v].gainR;

            if (enableFundamentalHpf_ && mode_ == unison::UnisonMode::SzaboSuperSaw) {
                const double cutoff = voiceFreq * hpfCutoffMultiplier_;
                hpfL_[v].setCutoffHz(cutoff);
                hpfR_[v].setCutoffHz(cutoff);
                vL = hpfL_[v].processSample(vL);
                vR = hpfR_[v].processSample(vR);
            }

            sumL += vL;
            sumR += vR;
        }

        outL = sumL;
        outR = sumR;
    }

private:
    double sampleRate_ = 44100.0;
    bool preparedSampleRate_ = false;
    double baseFreqHz_ = 440.0;

    WaveformType waveform_ = WaveformType::Saw;
    double framePos_ = 0.0;
    double pulseWidth_ = 0.5;

    std::size_t numVoices_ = 7;
    unison::UnisonMode mode_ = unison::UnisonMode::SzaboSuperSaw;
    double detuneAmount_ = 0.5;
    double mixAmount_ = 0.65;
    double stereoWidth_ = 0.85;
    bool randomizePhaseOnNote_ = true;
    bool enableFundamentalHpf_ = true;
    double hpfCutoffMultiplier_ = 1.0;

    uint32_t rngState_ = 0x12345678u;
    std::array<unison::VoiceWeights, kMaxUnisonVoices> voices_{};
    std::array<double, kMaxUnisonVoices> phases_{};
    std::array<unison::PitchTrackedHighPass, kMaxUnisonVoices> hpfL_{};
    std::array<unison::PitchTrackedHighPass, kMaxUnisonVoices> hpfR_{};

    std::array<std::array<std::array<double, kTableSize>, kNumFrames>, kNumMipLevels> mipTables_{};

    void recomputeUnisonWeights(bool forcePhaseRefresh) noexcept {
        const bool refreshPhases = forcePhaseRefresh
            ? (randomizePhaseOnNote_ || mode_ == unison::UnisonMode::SzaboSuperSaw)
            : (!preparedSampleRate_);

        std::array<unison::VoiceWeights, kMaxUnisonVoices> updated{};
        unison::computeGeneralizedUnisonVoices(
            static_cast<int>(numVoices_),
            static_cast<int>(kMaxUnisonVoices),
            mode_,
            detuneAmount_,
            mixAmount_,
            stereoWidth_,
            refreshPhases,
            rngState_,
            updated.data());

        for (std::size_t v = 0; v < kMaxUnisonVoices; ++v) {
            if (!refreshPhases && preparedSampleRate_) {
                updated[v].startPhase = voices_[v].startPhase;
            }
            voices_[v] = updated[v];
        }
    }

    double evalVoiceWaveform(std::size_t voiceIdx, double phase, double freqHz) const noexcept {
        (void)voiceIdx;
        const double p = phase - std::floor(phase);
        switch (waveform_) {
            case WaveformType::Saw:
                return polyBlepSaw(p, freqHz / sampleRate_);
            case WaveformType::Square:
                return polyBlepPulse(p, 0.5, freqHz / sampleRate_);
            case WaveformType::Pulse:
                return polyBlepPulse(p, pulseWidth_, freqHz / sampleRate_);
            case WaveformType::Triangle:
                return triangleFromPhase(p);
            case WaveformType::Sine:
                return std::sin(2.0 * 3.14159265358979323846 * p);
            case WaveformType::Wavetable:
            default:
                return sampleWavetableMip(p, freqHz);
        }
    }

    static double polyBlep(double t, double dt) noexcept {
        if (dt <= 1e-12) {
            return 0.0;
        }
        if (t < dt) {
            const double x = t / dt;
            return x + x - x * x - 1.0;
        }
        if (t > 1.0 - dt) {
            const double x = (t - 1.0) / dt;
            return x * x + x + x + 1.0;
        }
        return 0.0;
    }

    static double polyBlepSaw(double p, double dt) noexcept {
        double val = 2.0 * p - 1.0;
        val -= polyBlep(p, dt);
        return val;
    }

    static double polyBlepPulse(double p, double pw, double dt) noexcept {
        double val = (p < pw) ? 1.0 : -1.0;
        val += polyBlep(p, dt);
        val -= polyBlep(std::fmod(p + (1.0 - pw), 1.0), dt);
        return val;
    }

    static double triangleFromPhase(double p) noexcept {
        return 2.0 * std::abs(2.0 * p - 1.0) - 1.0;
    }

    double sampleWavetableMip(double p, double freqHz) const noexcept {
        const double octavesAboveA0 = std::log2(std::max(1.0, freqHz / 27.5));
        const double mipPos = std::clamp(octavesAboveA0, 0.0, static_cast<double>(kNumMipLevels - 1));
        const std::size_t m0 = static_cast<std::size_t>(std::floor(mipPos));
        const std::size_t m1 = std::min<std::size_t>(m0 + 1, kNumMipLevels - 1);
        const double mFrac = mipPos - static_cast<double>(m0);

        const std::size_t f0 = static_cast<std::size_t>(std::floor(framePos_));
        const std::size_t f1 = std::min<std::size_t>(f0 + 1, kNumFrames - 1);
        const double fFrac = framePos_ - static_cast<double>(f0);

        const double s00 = readTableCubic(m0, f0, p);
        const double s01 = readTableCubic(m0, f1, p);
        const double s10 = readTableCubic(m1, f0, p);
        const double s11 = readTableCubic(m1, f1, p);

        const double frameMix0 = s00 + fFrac * (s01 - s00);
        const double frameMix1 = s10 + fFrac * (s11 - s10);
        return frameMix0 + mFrac * (frameMix1 - frameMix0);
    }

    double readTableCubic(std::size_t mip, std::size_t frame, double phase) const noexcept {
        const double pos = phase * static_cast<double>(kTableSize);
        const std::size_t idx1 = static_cast<std::size_t>(std::floor(pos)) % kTableSize;
        const double frac = pos - std::floor(pos);

        const std::size_t idx0 = (idx1 + kTableSize - 1) % kTableSize;
        const std::size_t idx2 = (idx1 + 1) % kTableSize;
        const std::size_t idx3 = (idx1 + 2) % kTableSize;

        const double y0 = mipTables_[mip][frame][idx0];
        const double y1 = mipTables_[mip][frame][idx1];
        const double y2 = mipTables_[mip][frame][idx2];
        const double y3 = mipTables_[mip][frame][idx3];

        const double c0 = y1;
        const double c1 = 0.5 * (y2 - y0);
        const double c2 = y0 - 2.5 * y1 + 2.0 * y2 - 0.5 * y3;
        const double c3 = 0.5 * (y3 - y0) + 1.5 * (y1 - y2);
        return ((c3 * frac + c2) * frac + c1) * frac + c0;
    }

    void buildDefaultTables() noexcept {
        constexpr double kPi = 3.14159265358979323846;
        for (std::size_t m = 0; m < kNumMipLevels; ++m) {
            const int maxHarmonic = std::max(1, 256 >> static_cast<int>(m));
            for (std::size_t f = 0; f < kNumFrames; ++f) {
                const double frameNorm = static_cast<double>(f) / static_cast<double>(std::max<std::size_t>(1, kNumFrames - 1));
                for (std::size_t i = 0; i < kTableSize; ++i) {
                    const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                    double acc = 0.0;
                    for (int h = 1; h <= maxHarmonic; ++h) {
                        const double taper = (h > static_cast<int>(0.85 * maxHarmonic))
                            ? 0.5 * (1.0 + std::cos(kPi * (h - 0.85 * maxHarmonic) / std::max(1.0, 0.15 * maxHarmonic)))
                            : 1.0;
                        const double sawAmp = (2.0 / (kPi * static_cast<double>(h))) * taper;
                        const double harmVal = std::sin(2.0 * kPi * static_cast<double>(h) * t);
                        const double formantWeight = 0.25 + 0.75 * std::exp(-std::pow((static_cast<double>(h) - (4.0 + 36.0 * frameNorm)) / (8.0 + 16.0 * frameNorm), 2.0));
                        acc += sawAmp * harmVal * formantWeight;
                    }
                    mipTables_[m][f][i] = acc;
                }
            }
        }
    }
};

} // namespace hyperion16

#endif
