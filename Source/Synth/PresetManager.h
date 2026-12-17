#pragma once
#include <JuceHeader.h>
#include <vector>
#include <set>
#include "FactoryPresetBank.h"
#include "PatchTranslator.h"

namespace Redtails::Synth {

class PresetManager {
public:
    struct PresetEntry {
        juce::String id;            // "factory::0" or full canonical path for disk presets
        juce::String name;
        juce::String bank;          // "Factory", "User", or custom/imported bank name
        juce::String category { "Uncategorized" };
        juce::String author   { "Redtails Audio Lab" };
        juce::String notes;
        juce::StringArray tags;
        bool isFactory  = false;
        bool isFavorite = false;
        int  factoryIndex = -1;
        juce::File file;
    };

    struct FilterQuery {
        juce::String bankFilter;        // "" or "All Banks" = all; "Favorites" = favorites only
        juce::String categoryFilter;    // "" or "All" = all
        juce::StringArray requiredTags; // All listed tags must be present on the entry
        juce::String searchText;        // Case-insensitive substring across name/bank/category/author/tags/notes
        bool favoritesOnly = false;
    };

    struct ImportReport {
        bool success = false;
        juce::String targetBank;
        juce::String firstLoadedPresetId;
        juce::String firstLoadedPresetName;
        int totalFiles = 0;
        int importedPatches = 0;
        int failedFiles = 0;
        juce::String message;
    };

    PresetManager();

    // Scans Factory + all disk banks under Documents/Redtails Audio Lab/HyperION16/Presets
    void rescanAllBanks();

    juce::File getPresetsRootDirectory() const;
    const FactoryPresetBank& getFactoryBank() const noexcept { return factoryBank; }

    // Discovery helpers for the 3-column browser
    juce::StringArray getBankNames() const;
    juce::StringArray getAllCategories() const;
    juce::StringArray getAllTags() const;

    // Bank management
    bool createBank(const juce::String& bankName);
    bool deleteBank(const juce::String& bankName);

    // Query & lookup
    std::vector<PresetEntry> getFilteredPresets(const FilterQuery& query) const;
    bool findPresetById(const juce::String& id, PresetEntry& outEntry) const;

    // Active preset state & bank-aware navigation
    bool loadPresetById(const juce::String& id, juce::AudioProcessorValueTreeState& apvts);
    bool loadPresetByIdToTree(const juce::String& id, juce::ValueTree& outTree);
    bool loadFactoryPreset(int factoryIndex, juce::AudioProcessorValueTreeState& apvts);
    bool stepPreset(int delta, const FilterQuery& activeFilter, juce::AudioProcessorValueTreeState& apvts);

    juce::String getCurrentPresetId() const;
    juce::String getCurrentPresetName() const;
    juce::String getCurrentBankName() const;
    bool getCurrentPresetEntry(PresetEntry& outEntry) const;

    // User preset creation, metadata editing, deletion & favorites
    bool saveUserPreset(const PresetEntry& desiredMeta,
                        juce::AudioProcessorValueTreeState& apvts,
                        bool overwriteExisting = true);
    bool updatePresetMetadata(const juce::String& id,
                              const juce::String& newCategory,
                              const juce::StringArray& newTags,
                              const juce::String& newAuthor,
                              const juce::String& newNotes);
    bool deletePreset(const juce::String& id);
    bool toggleFavorite(const juce::String& id);

    // Bank-integrated Import & Batch Import (handles multi-patch .mid and .syx bank dumps)
    ImportReport importFileToBank(const juce::File& file,
                                  const juce::String& targetBankOverride,
                                  juce::AudioProcessorValueTreeState& apvts);

    ImportReport batchImportFilesToBank(const juce::Array<juce::File>& files,
                                        const juce::String& targetBankName,
                                        juce::AudioProcessorValueTreeState& apvts);

private:
    juce::File getFavoritesStateFile() const;
    void loadFactoryFavorites();
    void saveFactoryFavorites() const;
    static juce::StringArray buildDefaultFactoryTags(const FactoryPreset& preset);
    static juce::String sanitizeBankName(const juce::String& rawBank);

    FactoryPresetBank factoryBank;
    mutable juce::CriticalSection lock;

    std::vector<PresetEntry> allEntries;
    juce::StringArray discoveredDiskBanks;
    std::set<int> factoryFavoriteIndices;

    juce::String currentPresetId   { "factory::0" };
    juce::String currentPresetName { "TI Cyber HyperSaw" };
    juce::String currentBankName   { "Factory" };
};

} // namespace Redtails::Synth
