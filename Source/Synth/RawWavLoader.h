#pragma once
#include "WavetableData.h"
#include <memory>

namespace Redtails::Synth {

class RawWavLoader {
public:
    struct LoadResult {
        bool success = false;
        juce::String message;
        std::shared_ptr<WavetableSet> wavetable;
    };

    // Loads any single-cycle or multi-frame .wav / .aiff file (AKWF 600, Virus/Serum 2048,
    // Peak 5x512, WaveEdit 64x256, or arbitrary raw synth cycles), resamples to 2048 samples/frame,
    // removes DC offset, normalizes RMS, and generates all 10 FFT MIP-map levels.
    static LoadResult loadFromFile(const juce::File& audioFile);

private:
    static int detectFrameStride(int totalSamples);
    static void resampleFrameCubic(const float* src, int srcLen, std::array<float, kTableSize>& dst);
    static void normalizeAndRemoveDC(std::array<float, kTableSize>& cycle);
};

} // namespace Redtails::Synth
