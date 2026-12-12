#pragma once
#include "WavetableData.h"
#include <array>
#include <vector>
#include <memory>

namespace Redtails::Synth {

class WavetableBank {
public:
    static constexpr int kTablesPerBuiltInBank = 16;

    WavetableBank();

    // Thread-safe lookup for audio voices (returns shared_ptr snapshot)
    std::shared_ptr<const WavetableSet> getWavetable(SynthBankId bank, int tableIndex) const noexcept;

    // Thread-safe update when the user loads or drags a raw .wav / .aiff file
    void setUserCustomWavetable(std::shared_ptr<const WavetableSet> customTable) noexcept;
    bool hasUserCustomWavetable() const noexcept;
    juce::String getUserCustomWavetableName() const;

    // UI helper to populate waveform ComboBox for the selected bank
    juce::StringArray getTableNamesForBank(SynthBankId bank) const;

private:
    void buildVirusTIBank(juce::dsp::FFT& fft);
    void buildJupiter8Bank(juce::dsp::FFT& fft);
    void buildSequentialOBBank(juce::dsp::FFT& fft);
    void buildNovationPeakBank(juce::dsp::FFT& fft);
    void buildDivaCircuitBank(juce::dsp::FFT& fft);

    static std::shared_ptr<WavetableSet> createFromFrameGenerators(
        const juce::String& name,
        SynthBankId bank,
        const std::vector<std::array<float, kTableSize>>& rawFrames,
        juce::dsp::FFT& fft);

    // 5 built-in banks x 16 wavetables each (80 total, immutable after construction)
    std::array<std::array<std::shared_ptr<const WavetableSet>, kTablesPerBuiltInBank>, 5> builtInBanks;

    // Atomically swapped custom user wavetable
    std::shared_ptr<const WavetableSet> userCustomTable;
};

} // namespace Redtails::Synth
