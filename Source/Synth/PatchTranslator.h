#pragma once
#include <JuceHeader.h>

namespace Redtails::Synth {

class PatchTranslator {
public:
    struct TranslationResult {
        bool success = false;
        juce::String presetName;
        juce::String sourceFormat;
        juce::String message;
    };

    struct BatchResult {
        int totalFiles = 0;
        int succeeded = 0;
        int failed = 0;
        juce::String summary;
    };

    // Imports .h16 (native), .h2p (u-he), .syx (MIDI SysEx), or .mid (SMF SysEx/CC) into APVTS
    static TranslationResult importFromFile(const juce::File& file,
                                            juce::AudioProcessorValueTreeState& apvts);

    // Exports current APVTS state to HyperION16 native .h16 XML preset format
    static bool exportNativeH16(const juce::File& file,
                                const juce::String& presetName,
                                const juce::AudioProcessorValueTreeState& apvts);

    // Batch-converts an array of external patch files into .h16 presets inside outputDir
    static BatchResult batchConvertToH16(const juce::Array<juce::File>& files,
                                         const juce::File& outputDir,
                                         juce::AudioProcessorValueTreeState& apvts);

private:
    static TranslationResult importNativeH16(const juce::File& file,
                                             juce::AudioProcessorValueTreeState& apvts);
    static TranslationResult importUheH2P(const juce::File& file,
                                          juce::AudioProcessorValueTreeState& apvts);
    static TranslationResult importSysExBytes(const uint8_t* data,
                                              size_t numBytes,
                                              const juce::String& fallbackName,
                                              const juce::String& formatLabel,
                                              juce::AudioProcessorValueTreeState& apvts);
    static TranslationResult importSysExFile(const juce::File& file,
                                             juce::AudioProcessorValueTreeState& apvts);
    static TranslationResult importMidiFile(const juce::File& file,
                                            juce::AudioProcessorValueTreeState& apvts);

    static void setParamPlain(juce::AudioProcessorValueTreeState& apvts,
                              const juce::String& paramId,
                              float plainValue);
    static void setParamNormalized(juce::AudioProcessorValueTreeState& apvts,
                                   const juce::String& paramId,
                                   float norm0to1);
    static juce::String sanitizeFileName(const juce::String& rawName);
};

} // namespace Redtails::Synth
