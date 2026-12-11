#include "RawWavLoader.h"

namespace Redtails::Synth {

int RawWavLoader::detectFrameStride(int totalSamples) {
    // Check exact multiples of well-known hardware & wavetable standards
    static constexpr int kKnownFrameSizes[] = { 2048, 1024, 600, 512, 256 };
    for (int stride : kKnownFrameSizes) {
        if (totalSamples >= stride && (totalSamples % stride) == 0) {
            const int numFrames = totalSamples / stride;
            if (numFrames >= 1 && numFrames <= 64)
                return stride;
        }
    }

    // Otherwise treat files <= 8192 samples as a single raw cycle capture
    if (totalSamples <= 8192)
        return totalSamples;

    // For longer raw hardware captures, slice into up to 16 evenly spaced cycles
    return std::max(256, totalSamples / 16);
}

void RawWavLoader::resampleFrameCubic(const float* src, int srcLen, std::array<float, kTableSize>& dst) {
    if (srcLen <= 0) {
        dst.fill(0.0f);
        return;
    }

    if (srcLen == kTableSize) {
        for (int i = 0; i < kTableSize; ++i)
            dst[static_cast<size_t>(i)] = src[i];
        return;
    }

    const double ratio = static_cast<double>(srcLen) / static_cast<double>(kTableSize);
    for (int i = 0; i < kTableSize; ++i) {
        const double srcPos = static_cast<double>(i) * ratio;
        const int i1 = static_cast<int>(srcPos) % srcLen;
        const float frac = static_cast<float>(srcPos - std::floor(srcPos));

        const int i0 = (i1 - 1 + srcLen) % srcLen;
        const int i2 = (i1 + 1) % srcLen;
        const int i3 = (i1 + 2) % srcLen;

        const float y0 = src[i0];
        const float y1 = src[i1];
        const float y2 = src[i2];
        const float y3 = src[i3];

        const float c0 = y1;
        const float c1 = 0.5f * (y2 - y0);
        const float c2 = y0 - 2.5f * y1 + 2.0f * y2 - 0.5f * y3;
        const float c3 = 0.5f * (y3 - y0) + 1.5f * (y1 - y2);

        dst[static_cast<size_t>(i)] = ((c3 * frac + c2) * frac + c1) * frac + c0;
    }
}

void RawWavLoader::normalizeAndRemoveDC(std::array<float, kTableSize>& cycle) {
    double mean = 0.0;
    for (float s : cycle)
        mean += static_cast<double>(s);
    mean /= static_cast<double>(kTableSize);

    double sumSq = 0.0;
    float peak = 0.0f;
    for (float& s : cycle) {
        s = static_cast<float>(static_cast<double>(s) - mean);
        sumSq += static_cast<double>(s) * static_cast<double>(s);
        peak = std::max(peak, std::abs(s));
    }

    const float rms = static_cast<float>(std::sqrt(sumSq / static_cast<double>(kTableSize)));
    if (rms > 1.0e-6f) {
        float scale = 0.48f / rms;
        if (peak * scale > 0.96f)
            scale = 0.96f / peak;
        for (float& s : cycle)
            s *= scale;
    }
}

RawWavLoader::LoadResult RawWavLoader::loadFromFile(const juce::File& audioFile) {
    LoadResult result;
    if (!audioFile.existsAsFile()) {
        result.message = "File does not exist.";
        return result;
    }

    juce::AudioFormatManager formatManager;
    formatManager.registerBasicFormats();

    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(audioFile));
    if (reader == nullptr) {
        result.message = "Unsupported audio format (use WAV or AIFF).";
        return result;
    }

    const int totalSamples = static_cast<int>(std::min<juce::int64>(reader->lengthInSamples, 262144));
    if (totalSamples < 32) {
        result.message = "Waveform file is too short (< 32 samples).";
        return result;
    }

    juce::AudioBuffer<float> tempBuffer(static_cast<int>(reader->numChannels), totalSamples);
    reader->read(&tempBuffer, 0, totalSamples, 0, true, true);

    // Sum to mono if stereo raw recording was provided
    std::vector<float> mono(static_cast<size_t>(totalSamples), 0.0f);
    const int numCh = tempBuffer.getNumChannels();
    for (int ch = 0; ch < numCh; ++ch) {
        const float* ptr = tempBuffer.getReadPointer(ch);
        for (int i = 0; i < totalSamples; ++i)
            mono[static_cast<size_t>(i)] += ptr[i] / static_cast<float>(numCh);
    }

    const int stride = detectFrameStride(totalSamples);
    const int numFrames = std::clamp(totalSamples / stride, 1, 64);

    auto table = std::make_shared<WavetableSet>();
    table->name = audioFile.getFileNameWithoutExtension();
    table->bank = SynthBankId::UserCustom;
    table->frames.resize(static_cast<size_t>(numFrames));

    std::array<float, kTableSize> resampledCycle{};
    for (int f = 0; f < numFrames; ++f) {
        const float* frameStart = mono.data() + static_cast<size_t>(f * stride);
        resampleFrameCubic(frameStart, stride, resampledCycle);
        normalizeAndRemoveDC(resampledCycle);
        table->frames[static_cast<size_t>(f)].buildMipMapsFromTimeDomain(resampledCycle);
    }

    result.success = true;
    result.wavetable = std::move(table);
    result.message = "Loaded " + audioFile.getFileName()
                   + " (" + juce::String(numFrames) + (numFrames == 1 ? " frame)" : " frames)");
    return result;
}

} // namespace Redtails::Synth
