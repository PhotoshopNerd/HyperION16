#pragma once
#include <JuceHeader.h>
#include <vector>
#include <array>

namespace Redtails::Synth {

class PatchTranslator {
public:
    struct PatchMetadata {
        juce::String name;
        juce::String bank;
        juce::String category { "Uncategorized" };
        juce::String author   { "User" };
        juce::String notes;
        juce::StringArray tags;
        bool favorite = false;
    };

    struct ExtractedPatch {
        PatchMetadata metadata;
        juce::String sourceFormat;
        juce::ValueTree stateTree;
    };

    struct MultiPartSlot {
        int partIndex = 0;
        bool enabled = false;
        int midiChannel = 1;           // 1..16
        int lowKey = 0;                // 0..127
        int highKey = 127;             // 0..127
        int transposeSemitones = 0;    // -48..+48
        float detuneCents = 0.0f;      // -50..+50
        float volume = 0.85f;          // 0..1
        float pan = 0.0f;              // -1..+1
        int bankNumber = 0;
        int programNumber = 0;
        juce::String partName;
        juce::ValueTree patchState;    // Optional embedded Single Dump APVTS state
    };

    struct ExtractedMultiPerformance {
        juce::String name;
        juce::String sourceFormat;
        std::array<MultiPartSlot, 16> parts;

        // Converts directly into a schema-v2 HyperION16Multi ValueTree (.h16m)
        // compatible with MultiPerformanceSerializer::deserializeMulti()
        juce::ValueTree toMultiValueTree() const;
    };

    struct TranslationResult {
        bool success = false;
        juce::String presetName;
        juce::String sourceFormat;
        juce::String message;
        int extractedCount = 0;
    };

    struct BatchResult {
        int totalFiles = 0;
        int succeeded = 0;
        int failed = 0;
        int totalPatchesExtracted = 0;
        juce::String summary;
    };

    // Imports first patch from .h16, .h2p, .syx, or .mid directly into live APVTS
    static TranslationResult importFromFile(const juce::File& file,
                                            juce::AudioProcessorValueTreeState& apvts);

    // Extracts ALL patches from a single file (supports multi-patch .mid and .syx bank dumps).
    // Non-destructive: restores the original APVTS state before returning.
    static TranslationResult extractPatchesFromFile(const juce::File& file,
                                                    juce::AudioProcessorValueTreeState& apvts,
                                                    std::vector<ExtractedPatch>& outPatches);

    // Extracts ALL 16-part Multi Performances from .h16m, .syx, or .mid files
    // (including Access Virus TI2 Multi Dumps cmd 0x11 + accompanying Edit-Buffer Single Dumps).
    static TranslationResult extractMultiPerformancesFromFile(
        const juce::File& file,
        const juce::AudioProcessorValueTreeState& apvts,
        std::vector<ExtractedMultiPerformance>& outMultis);

    // Exports an ExtractedMultiPerformance to HyperION16 native .h16m XML format
    static bool exportNativeH16M(const juce::File& file,
                                 const ExtractedMultiPerformance& multi);

    // Exports current APVTS state to HyperION16 native .h16 XML preset format (legacy overload)
    static bool exportNativeH16(const juce::File& file,
                                const juce::String& presetName,
                                juce::AudioProcessorValueTreeState& apvts);

    // Exports a ValueTree state + rich metadata to HyperION16 native .h16 XML format
    static bool exportNativeH16WithMetadata(const juce::File& file,
                                            const PatchMetadata& metadata,
                                            const juce::ValueTree& stateTree);

    // Reads metadata header from a .h16 file without modifying APVTS
    static bool readNativeH16Metadata(const juce::File& file, PatchMetadata& outMetadata);

    // Batch-converts an array of external patch files (including multi-patch .mid/.syx banks)
    // into individual .h16 presets inside outputDir
    static BatchResult batchConvertToH16(const juce::Array<juce::File>& files,
                                         const juce::File& outputDir,
                                         juce::AudioProcessorValueTreeState& apvts);

    static juce::String sanitizeFileName(const juce::String& rawName);
    static juce::String inferCategoryFromName(const juce::String& patchName);
    static void migrateStateTree(juce::ValueTree& stateTree);

private:
    static TranslationResult importNativeH16(const juce::File& file,
                                             juce::AudioProcessorValueTreeState& apvts,
                                             PatchMetadata* outMeta = nullptr);
    static TranslationResult importUheH2P(const juce::File& file,
                                          juce::AudioProcessorValueTreeState& apvts,
                                          PatchMetadata* outMeta = nullptr);
    static TranslationResult importSysExBytes(const uint8_t* data,
                                              size_t numBytes,
                                              const juce::String& fallbackName,
                                              const juce::String& formatLabel,
                                              juce::AudioProcessorValueTreeState& apvts,
                                              PatchMetadata* outMeta = nullptr);
    static TranslationResult importSysExFile(const juce::File& file,
                                             juce::AudioProcessorValueTreeState& apvts);
    static TranslationResult importMidiFile(const juce::File& file,
                                            juce::AudioProcessorValueTreeState& apvts);

    static void extractAllSysExFrames(const uint8_t* data,
                                      size_t numBytes,
                                      std::vector<std::vector<uint8_t>>& outFrames);

    static juce::ValueTree createDefaultStateTree(const juce::AudioProcessorValueTreeState& apvts);
    static void setTreeParamPlain(const juce::AudioProcessorValueTreeState& apvts,
                                  juce::ValueTree& stateTree,
                                  const juce::String& paramId,
                                  float plainValue);
    static void setTreeParamNormalized(const juce::AudioProcessorValueTreeState& apvts,
                                       juce::ValueTree& stateTree,
                                       const juce::String& paramId,
                                       float norm0to1);
    static void applyTreePreservingTheme(juce::AudioProcessorValueTreeState& apvts,
                                         juce::ValueTree& stateTree);

    static TranslationResult importNativeH16ToTree(const juce::File& file,
                                                   const juce::AudioProcessorValueTreeState& apvts,
                                                   juce::ValueTree& outTree,
                                                   PatchMetadata* outMeta = nullptr);
    static TranslationResult importUheH2PToTree(const juce::File& file,
                                                const juce::AudioProcessorValueTreeState& apvts,
                                                juce::ValueTree& outTree,
                                                PatchMetadata* outMeta = nullptr);
    static TranslationResult importSysExBytesToTree(const uint8_t* data,
                                                    size_t numBytes,
                                                    const juce::String& fallbackName,
                                                    const juce::String& formatLabel,
                                                    const juce::AudioProcessorValueTreeState& apvts,
                                                    juce::ValueTree& outTree,
                                                    PatchMetadata* outMeta = nullptr);
    static TranslationResult decodeVirusTISingleDumpToTree(
        const uint8_t* payload,
        size_t payloadLen,
        const juce::String& fallbackName,
        const juce::String& formatLabel,
        const juce::AudioProcessorValueTreeState& apvts,
        juce::ValueTree& outTree,
        PatchMetadata* outMeta = nullptr);
    static bool decodeVirusTIMultiDump(
        const uint8_t* payload,
        size_t payloadLen,
        const juce::String& fallbackName,
        const juce::String& formatLabel,
        ExtractedMultiPerformance& outMulti);
    static TranslationResult importMidiCCToTree(const juce::MidiFile& midiFile,
                                                const juce::String& fallbackName,
                                                const juce::AudioProcessorValueTreeState& apvts,
                                                juce::ValueTree& outTree);

    static void setParamPlain(juce::AudioProcessorValueTreeState& apvts,
                              const juce::String& paramId,
                              float plainValue);
    static void setParamNormalized(juce::AudioProcessorValueTreeState& apvts,
                                   const juce::String& paramId,
                                   float norm0to1);
};

} // namespace Redtails::Synth
