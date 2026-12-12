#pragma once
#include <JuceHeader.h>
#include <array>
#include <vector>
#include <memory>
#include <cmath>
#include <algorithm>

namespace Redtails::Synth {

constexpr int kTableOrder   = 11;
constexpr int kTableSize    = 1 << kTableOrder; // 2048 samples per cycle
constexpr int kTableMask    = kTableSize - 1;
constexpr int kGuardSamples = 4;                // Wrap-around guard samples for branchless cubic read
constexpr int kPaddedSize   = kTableSize + kGuardSamples;
constexpr int kNumMipLevels = 10;               // Mip 0 (1023 harmonics) down to Mip 9 (fundamental only)

enum class SynthBankId : int {
    VirusTI = 0,
    Jupiter8 = 1,
    SequentialOB = 2,
    NovationPeak = 3,
    DivaCircuit = 4,
    UserCustom = 5,
    NumBanks = 6
};

inline juce::String getBankDisplayName(SynthBankId bank) {
    switch (bank) {
        case SynthBankId::VirusTI:      return "Virus TI";
        case SynthBankId::Jupiter8:     return "Jupiter-8";
        case SynthBankId::SequentialOB: return "Sequential / OB";
        case SynthBankId::NovationPeak: return "Novation Peak";
        case SynthBankId::DivaCircuit:  return "Diva Circuit";
        case SynthBankId::UserCustom:   return "User Custom WAV";
        case SynthBankId::NumBanks:
        default:                        return "Unknown";
    }
}

struct WavetableFrame {
    // mipLevels[m] holds 2048 band-limited samples + 4 wrap-around guard samples
    std::array<std::array<float, kPaddedSize>, kNumMipLevels> mipLevels{};

    void buildMipMapsFromTimeDomain(const std::array<float, kTableSize>& rawCycle) {
        juce::dsp::FFT fft(kTableOrder);
        buildMipMapsFromTimeDomain(rawCycle, fft);
    }

    void buildMipMapsFromTimeDomain(const std::array<float, kTableSize>& rawCycle,
                                    juce::dsp::FFT& fft)
    {
        std::array<float, kTableSize * 2> forwardSpec{};
        std::array<float, kTableSize * 2> workSpec{};

        for (int i = 0; i < kTableSize; ++i)
            forwardSpec[static_cast<size_t>(i)] = rawCycle[static_cast<size_t>(i)];

        fft.performRealOnlyForwardTransform(forwardSpec.data(), false);

        // Harmonic cutoffs per octave MIP level (half Nyquist safety margin for cubic interpolation)
        static constexpr int kMaxHarmonics[kNumMipLevels] = {
            1023, 512, 256, 128, 64, 32, 16, 8, 4, 1
        };

        for (int mip = 0; mip < kNumMipLevels; ++mip) {
            workSpec.fill(0.0f);
            const int maxH = kMaxHarmonics[mip];
            const int taperStart = std::max(1, static_cast<int>(static_cast<float>(maxH) * 0.85f));

            // Bin 0 (DC) remains 0.0f
            for (int k = 1; k <= maxH; ++k) {
                float window = 1.0f;
                if (maxH >= 8 && k > taperStart) {
                    const float t = static_cast<float>(k - taperStart)
                                  / static_cast<float>(std::max(1, maxH - taperStart + 1));
                    window = 0.5f * (1.0f + std::cos(t * juce::MathConstants<float>::pi));
                }

                const float re = forwardSpec[static_cast<size_t>(2 * k)] * window;
                const float im = forwardSpec[static_cast<size_t>(2 * k + 1)] * window;

                workSpec[static_cast<size_t>(2 * k)] = re;
                workSpec[static_cast<size_t>(2 * k + 1)] = im;

                const int mirror = kTableSize - k;
                workSpec[static_cast<size_t>(2 * mirror)] = re;
                workSpec[static_cast<size_t>(2 * mirror + 1)] = -im;
            }

            fft.performRealOnlyInverseTransform(workSpec.data());

            auto& dst = mipLevels[static_cast<size_t>(mip)];
            for (int i = 0; i < kTableSize; ++i)
                dst[static_cast<size_t>(i)] = workSpec[static_cast<size_t>(i)];

            // Fill wrap-around guard samples [2048..2051] -> [0..3]
            for (int g = 0; g < kGuardSamples; ++g)
                dst[static_cast<size_t>(kTableSize + g)] = dst[static_cast<size_t>(g)];
        }
    }
};

struct WavetableSet {
    juce::String name;
    SynthBankId bank = SynthBankId::VirusTI;
    std::vector<WavetableFrame> frames;

    int getNumFrames() const noexcept {
        return static_cast<int>(frames.size());
    }

    // Computes a clean 256-sample preview curve at normalized morph position [0..1] for UI rendering
    void renderPreviewCurve(float morphPos, std::array<float, 256>& outPreview) const noexcept {
        if (frames.empty()) {
            outPreview.fill(0.0f);
            return;
        }

        const int numFrames = static_cast<int>(frames.size());
        const float scaled = std::clamp(morphPos, 0.0f, 1.0f) * static_cast<float>(std::max(0, numFrames - 1));
        const int idxA = std::clamp(static_cast<int>(scaled), 0, numFrames - 1);
        const int idxB = std::min(idxA + 1, numFrames - 1);
        const float frac = scaled - static_cast<float>(idxA);

        const auto& mipA = frames[static_cast<size_t>(idxA)].mipLevels[2]; // Mip 2 (256 harmonics) is crisp & clean for UI
        const auto& mipB = frames[static_cast<size_t>(idxB)].mipLevels[2];

        constexpr int step = kTableSize / 256;
        for (int i = 0; i < 256; ++i) {
            const size_t idx = static_cast<size_t>(i * step);
            outPreview[static_cast<size_t>(i)] = mipA[idx] + (mipB[idx] - mipA[idx]) * frac;
        }
    }
};

} // namespace Redtails::Synth
