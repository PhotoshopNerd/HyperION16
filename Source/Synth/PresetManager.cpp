#include "PresetManager.h"
#include <algorithm>

namespace Redtails::Synth {

PresetManager::PresetManager()
{
    rescanAllBanks();
}

juce::File PresetManager::getPresetsRootDirectory() const
{
    auto docs = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory);
    return docs.getChildFile("Redtails Audio Lab")
               .getChildFile("HyperION16")
               .getChildFile("Presets");
}

juce::File PresetManager::getFavoritesStateFile() const
{
    return getPresetsRootDirectory().getChildFile("_factory_favorites.xml");
}

juce::String PresetManager::sanitizeBankName(const juce::String& rawBank)
{
    juce::String clean = PatchTranslator::sanitizeFileName(rawBank);
    if (clean.equalsIgnoreCase("All Banks") || clean.equalsIgnoreCase("Favorites"))
        clean = "User";
    return clean.isEmpty() ? juce::String("User") : clean;
}

juce::StringArray PresetManager::buildDefaultFactoryTags(const FactoryPreset& preset)
{
    juce::StringArray tags;
    const juce::String lower = preset.name.toLowerCase();

    if (lower.contains("ti ") || lower.contains("virus") || lower.contains("hypersaw"))
        tags.addIfNotAlreadyThere("Virus TI");
    if (lower.contains("jupiter") || lower.contains("jp-8"))
        tags.addIfNotAlreadyThere("Jupiter-8");
    if (lower.contains("oberheim") || lower.contains("sem"))
        tags.addIfNotAlreadyThere("Oberheim");
    if (lower.contains("prophet") || lower.contains("cs-80"))
        tags.addIfNotAlreadyThere("Vintage");
    if (lower.contains("peak"))
        tags.addIfNotAlreadyThere("Novation Peak");
    if (lower.contains("diva"))
        tags.addIfNotAlreadyThere("Diva");
    if (lower.contains("analog") || lower.contains("warm") || lower.contains("silk") || lower.contains("jupiter"))
        tags.addIfNotAlreadyThere("Analog");
    if (lower.contains("cyber") || lower.contains("crystal") || lower.contains("glass") || lower.contains("fm") || lower.contains("vector"))
        tags.addIfNotAlreadyThere("Digital");
    if (lower.contains("acid") || lower.contains("303") || lower.contains("reese") || lower.contains("sync"))
        tags.addIfNotAlreadyThere("Aggressive");
    if (lower.contains("pad") || lower.contains("choir") || lower.contains("nebula") || lower.contains("strings"))
        tags.addIfNotAlreadyThere("Lush");

    if (tags.isEmpty())
        tags.add("Modern");
    return tags;
}

void PresetManager::loadFactoryFavorites()
{
    factoryFavoriteIndices.clear();
    const auto favFile = getFavoritesStateFile();
    if (!favFile.existsAsFile())
        return;

    if (auto xml = juce::XmlDocument::parse(favFile)) {
        for (auto* child : xml->getChildIterator()) {
            if (child->hasTagName("Fav")) {
                const int idx = child->getIntAttribute("index", -1);
                if (idx >= 0)
                    factoryFavoriteIndices.insert(idx);
            }
        }
    }
}

void PresetManager::saveFactoryFavorites() const
{
    const auto rootDir = getPresetsRootDirectory();
    if (!rootDir.exists())
        rootDir.createDirectory();

    auto xml = std::make_unique<juce::XmlElement>("HyperION16FactoryFavorites");
    for (int idx : factoryFavoriteIndices) {
        auto* item = xml->createNewChildElement("Fav");
        item->setAttribute("index", idx);
    }
    xml->writeTo(getFavoritesStateFile());
}

void PresetManager::rescanAllBanks()
{
    const juce::ScopedLock sl(lock);

    const auto rootDir = getPresetsRootDirectory();
    if (!rootDir.exists())
        rootDir.createDirectory();

    const auto userDir = rootDir.getChildFile("User");
    if (!userDir.exists())
        userDir.createDirectory();

    loadFactoryFavorites();

    allEntries.clear();
    discoveredDiskBanks.clear();

    // 1. Built-in Factory presets
    const int numFactory = factoryBank.getNumPresets();
    for (int i = 0; i < numFactory; ++i) {
        const auto& fp = factoryBank.getPreset(i);
        PresetEntry entry;
        entry.id           = "factory::" + juce::String(i);
        entry.name         = fp.name;
        entry.bank         = "Factory";
        entry.category     = fp.category.isNotEmpty() ? fp.category : "Uncategorized";
        entry.author       = fp.author;
        entry.tags         = buildDefaultFactoryTags(fp);
        entry.isFactory    = true;
        entry.isFavorite   = (factoryFavoriteIndices.find(i) != factoryFavoriteIndices.end());
        entry.factoryIndex = i;
        allEntries.push_back(std::move(entry));
    }

    // 2. Disk-backed banks (each immediate subdirectory under Presets/ is a Bank)
    juce::Array<juce::File> bankDirs;
    rootDir.findChildFiles(bankDirs, juce::File::findDirectories, false);
    bankDirs.sort();

    for (const auto& dir : bankDirs) {
        const juce::String bankName = dir.getFileName();
        if (bankName.startsWith(".") || bankName.startsWith("_") || bankName.equalsIgnoreCase("Factory"))
            continue;

        discoveredDiskBanks.addIfNotAlreadyThere(bankName);

        juce::Array<juce::File> presetFiles;
        dir.findChildFiles(presetFiles, juce::File::findFiles, false, "*.h16");
        presetFiles.sort();

        for (const auto& pf : presetFiles) {
            PatchTranslator::PatchMetadata meta;
            if (!PatchTranslator::readNativeH16Metadata(pf, meta))
                continue;

            PresetEntry entry;
            entry.id           = pf.getFullPathName();
            entry.name         = meta.name.isNotEmpty() ? meta.name : pf.getFileNameWithoutExtension();
            entry.bank         = bankName;
            entry.category     = meta.category.isNotEmpty() ? meta.category : "Uncategorized";
            entry.author       = meta.author.isNotEmpty() ? meta.author : "User";
            entry.notes        = meta.notes;
            entry.tags         = meta.tags;
            entry.isFactory    = false;
            entry.isFavorite   = meta.favorite;
            entry.factoryIndex = -1;
            entry.file         = pf;
            allEntries.push_back(std::move(entry));
        }
    }

    // Also pick up any loose .h16 files placed directly in Presets/ root under "User"
    juce::Array<juce::File> rootLooseFiles;
    rootDir.findChildFiles(rootLooseFiles, juce::File::findFiles, false, "*.h16");
    rootLooseFiles.sort();
    for (const auto& pf : rootLooseFiles) {
        PatchTranslator::PatchMetadata meta;
        if (!PatchTranslator::readNativeH16Metadata(pf, meta))
            continue;

        PresetEntry entry;
        entry.id           = pf.getFullPathName();
        entry.name         = meta.name.isNotEmpty() ? meta.name : pf.getFileNameWithoutExtension();
        entry.bank         = "User";
        entry.category     = meta.category.isNotEmpty() ? meta.category : "Uncategorized";
        entry.author       = meta.author.isNotEmpty() ? meta.author : "User";
        entry.notes        = meta.notes;
        entry.tags         = meta.tags;
        entry.isFactory    = false;
        entry.isFavorite   = meta.favorite;
        entry.factoryIndex = -1;
        entry.file         = pf;
        allEntries.push_back(std::move(entry));
    }
}

juce::StringArray PresetManager::getBankNames() const
{
    const juce::ScopedLock sl(lock);
    juce::StringArray banks;
    banks.add("Factory");
    banks.add("User");

    juce::StringArray custom;
    for (const auto& b : discoveredDiskBanks) {
        if (!b.equalsIgnoreCase("Factory") && !b.equalsIgnoreCase("User"))
            custom.addIfNotAlreadyThere(b);
    }
    custom.sort(true);
    banks.addArray(custom);
    return banks;
}

juce::StringArray PresetManager::getAllCategories() const
{
    const juce::ScopedLock sl(lock);
    juce::StringArray cats {
        "Lead", "Bass", "Pad", "Brass", "Pluck", "Keys", "Arp / Seq", "FX / Atmos", "Init", "Uncategorized"
    };
    for (const auto& e : allEntries) {
        if (e.category.isNotEmpty())
            cats.addIfNotAlreadyThere(e.category);
    }
    return cats;
}

juce::StringArray PresetManager::getAllTags() const
{
    const juce::ScopedLock sl(lock);
    juce::StringArray tags {
        "Analog", "Digital", "Warm", "Bright", "Aggressive", "Lush", "Vintage", "Modern",
        "Virus TI", "Jupiter-8", "Oberheim", "Sequential", "Novation Peak", "Diva", "SysEx"
    };
    for (const auto& e : allEntries) {
        for (const auto& t : e.tags) {
            if (t.isNotEmpty())
                tags.addIfNotAlreadyThere(t);
        }
    }
    return tags;
}

bool PresetManager::createBank(const juce::String& bankName)
{
    const juce::String clean = sanitizeBankName(bankName);
    if (clean.equalsIgnoreCase("Factory"))
        return false;

    const auto bankDir = getPresetsRootDirectory().getChildFile(clean);
    const bool ok = bankDir.exists() || bankDir.createDirectory().wasOk();
    if (ok)
        rescanAllBanks();
    return ok;
}

bool PresetManager::deleteBank(const juce::String& bankName)
{
    if (bankName.isEmpty() || bankName.equalsIgnoreCase("Factory") || bankName.equalsIgnoreCase("User"))
        return false;

    const auto bankDir = getPresetsRootDirectory().getChildFile(bankName);
    if (!bankDir.isDirectory())
        return false;

    const bool ok = bankDir.deleteRecursively();
    if (ok) {
        rescanAllBanks();
        const juce::ScopedLock sl(lock);
        if (currentBankName.equalsIgnoreCase(bankName)) {
            currentPresetId   = "factory::0";
            currentPresetName = factoryBank.getPresetName(0);
            currentBankName   = "Factory";
        }
    }
    return ok;
}

std::vector<PresetManager::PresetEntry> PresetManager::getFilteredPresets(const FilterQuery& query) const
{
    const juce::ScopedLock sl(lock);
    std::vector<PresetEntry> results;
    results.reserve(allEntries.size());

    const juce::String bankF = query.bankFilter.trim();
    const juce::String catF  = query.categoryFilter.trim();
    const juce::String searchLower = query.searchText.trim().toLowerCase();

    const bool filterAllBanks = bankF.isEmpty() || bankF.equalsIgnoreCase("All Banks");
    const bool filterFavoritesBank = bankF.equalsIgnoreCase("Favorites");
    const bool filterAllCats = catF.isEmpty() || catF.equalsIgnoreCase("All");

    for (const auto& e : allEntries) {
        if ((query.favoritesOnly || filterFavoritesBank) && !e.isFavorite)
            continue;

        if (!filterAllBanks && !filterFavoritesBank && !e.bank.equalsIgnoreCase(bankF))
            continue;

        if (!filterAllCats && !e.category.equalsIgnoreCase(catF))
            continue;

        bool tagsMatch = true;
        for (const auto& reqTag : query.requiredTags) {
            bool foundTag = false;
            for (const auto& t : e.tags) {
                if (t.equalsIgnoreCase(reqTag)) {
                    foundTag = true;
                    break;
                }
            }
            if (!foundTag) {
                tagsMatch = false;
                break;
            }
        }
        if (!tagsMatch)
            continue;

        if (searchLower.isNotEmpty()) {
            bool matched = e.name.toLowerCase().contains(searchLower)
                        || e.bank.toLowerCase().contains(searchLower)
                        || e.category.toLowerCase().contains(searchLower)
                        || e.author.toLowerCase().contains(searchLower)
                        || e.notes.toLowerCase().contains(searchLower);
            if (!matched) {
                for (const auto& t : e.tags) {
                    if (t.toLowerCase().contains(searchLower)) {
                        matched = true;
                        break;
                    }
                }
            }
            if (!matched)
                continue;
        }

        results.push_back(e);
    }

    return results;
}

bool PresetManager::findPresetById(const juce::String& id, PresetEntry& outEntry) const
{
    const juce::ScopedLock sl(lock);
    for (const auto& e : allEntries) {
        if (e.id == id) {
            outEntry = e;
            return true;
        }
    }
    return false;
}

bool PresetManager::loadPresetById(const juce::String& id, juce::AudioProcessorValueTreeState& apvts)
{
    PresetEntry entry;
    if (!findPresetById(id, entry))
        return false;

    if (entry.isFactory) {
        factoryBank.applyPreset(entry.factoryIndex, apvts);
    } else {
        auto tr = PatchTranslator::importFromFile(entry.file, apvts);
        if (!tr.success)
            return false;
    }

    const juce::ScopedLock sl(lock);
    currentPresetId   = entry.id;
    currentPresetName = entry.name;
    currentBankName   = entry.bank;
    return true;
}

bool PresetManager::loadPresetByIdToTree(const juce::String& id, juce::ValueTree& outTree)
{
    PresetEntry entry;
    if (!findPresetById(id, entry))
        return false;

    const juce::Identifier rootType = outTree.isValid()
        ? outTree.getType()
        : juce::Identifier("PARAMETERS");

    auto setParamInTree = [](juce::ValueTree& tree, const juce::String& paramId, float value) {
        for (int i = 0; i < tree.getNumChildren(); ++i) {
            auto child = tree.getChild(i);
            if (child.hasType("PARAM") && child.getProperty("id").toString() == paramId) {
                child.setProperty("value", value, nullptr);
                return;
            }
        }
        juce::ValueTree node("PARAM");
        node.setProperty("id", paramId, nullptr);
        node.setProperty("value", value, nullptr);
        tree.addChild(node, -1, nullptr);
    };

    if (entry.isFactory) {
        if (factoryBank.getNumPresets() <= 0)
            return false;

        const auto& preset = factoryBank.getPreset(entry.factoryIndex);
        juce::ValueTree freshTree(rootType);

        // Preserve UI theme settings if present on the incoming tree
        if (outTree.isValid()) {
            for (int i = 0; i < outTree.getNumChildren(); ++i) {
                const auto child = outTree.getChild(i);
                const auto pid = child.getProperty("id").toString();
                if (child.hasType("PARAM") && (pid == "uiTheme" || pid == "autoTheme"))
                    freshTree.addChild(child.createCopy(), -1, nullptr);
            }
        }

        for (const auto& kv : preset.params)
            setParamInTree(freshTree, kv.first, kv.second);

        // Legacy/Factory parity (matches FactoryPresetBank::applyPreset):
        // if osc3Mix > 0.001 and osc3_mode is unspecified, enable Wavetable mode (6).
        if (preset.params.find("osc3_mode") == preset.params.end()) {
            const auto mixIt = preset.params.find("osc3Mix");
            if (mixIt != preset.params.end() && mixIt->second > 0.001f)
                setParamInTree(freshTree, "osc3_mode", 6.0f);
        }

        PatchTranslator::migrateStateTree(freshTree);
        outTree = std::move(freshTree);
    } else {
        auto xml = juce::XmlDocument::parse(entry.file);
        if (xml == nullptr)
            return false;

        const juce::String stateTypeStr = rootType.toString();
        juce::ValueTree parsedTree;

        if (auto* paramsXml = xml->getChildByName(stateTypeStr)) {
            parsedTree = juce::ValueTree::fromXml(*paramsXml);
        } else if (xml->hasTagName(stateTypeStr)) {
            parsedTree = juce::ValueTree::fromXml(*xml);
        } else {
            juce::ValueTree fallbackTree(rootType);
            int appliedCount = 0;
            for (auto* child : xml->getChildIterator()) {
                if (child->hasTagName("Param") || child->hasTagName("PARAM")) {
                    const auto paramId = child->getStringAttribute("id");
                    const float val = static_cast<float>(child->getDoubleAttribute("value", 0.0));
                    if (paramId.isNotEmpty()) {
                        setParamInTree(fallbackTree, paramId, val);
                        ++appliedCount;
                    }
                }
            }
            if (appliedCount > 0)
                parsedTree = std::move(fallbackTree);
        }

        if (!parsedTree.isValid())
            return false;

        PatchTranslator::migrateStateTree(parsedTree);
        outTree = std::move(parsedTree);
    }

    const juce::ScopedLock sl(lock);
    currentPresetId   = entry.id;
    currentPresetName = entry.name;
    currentBankName   = entry.bank;
    return true;
}

bool PresetManager::loadFactoryPreset(int factoryIndex, juce::AudioProcessorValueTreeState& apvts)
{
    const int clamped = std::clamp(factoryIndex, 0, std::max(0, factoryBank.getNumPresets() - 1));
    return loadPresetById("factory::" + juce::String(clamped), apvts);
}

bool PresetManager::stepPreset(int delta, const FilterQuery& activeFilter, juce::AudioProcessorValueTreeState& apvts)
{
    auto list = getFilteredPresets(activeFilter);
    if (list.empty()) {
        // Fallback to all presets in current bank if filter is empty
        FilterQuery bankOnly;
        bankOnly.bankFilter = getCurrentBankName();
        list = getFilteredPresets(bankOnly);
    }
    if (list.empty())
        return false;

    const juce::String curId = getCurrentPresetId();
    int curIdx = -1;
    for (size_t i = 0; i < list.size(); ++i) {
        if (list[i].id == curId) {
            curIdx = static_cast<int>(i);
            break;
        }
    }

    const int n = static_cast<int>(list.size());
    int nextIdx = 0;
    if (curIdx < 0) {
        nextIdx = (delta >= 0) ? 0 : (n - 1);
    } else {
        nextIdx = (curIdx + delta) % n;
        if (nextIdx < 0)
            nextIdx += n;
    }

    return loadPresetById(list[static_cast<size_t>(nextIdx)].id, apvts);
}

juce::String PresetManager::getCurrentPresetId() const
{
    const juce::ScopedLock sl(lock);
    return currentPresetId;
}

juce::String PresetManager::getCurrentPresetName() const
{
    const juce::ScopedLock sl(lock);
    return currentPresetName;
}

juce::String PresetManager::getCurrentBankName() const
{
    const juce::ScopedLock sl(lock);
    return currentBankName;
}

bool PresetManager::getCurrentPresetEntry(PresetEntry& outEntry) const
{
    return findPresetById(getCurrentPresetId(), outEntry);
}

bool PresetManager::saveUserPreset(const PresetEntry& desiredMeta,
                                   juce::AudioProcessorValueTreeState& apvts,
                                   bool overwriteExisting)
{
    const juce::String cleanBank = desiredMeta.bank.equalsIgnoreCase("Factory") || desiredMeta.bank.isEmpty()
        ? juce::String("User")
        : sanitizeBankName(desiredMeta.bank);

    const juce::String cleanName = desiredMeta.name.trim().isNotEmpty()
        ? desiredMeta.name.trim()
        : juce::String("Untitled Patch");

    const auto bankDir = getPresetsRootDirectory().getChildFile(cleanBank);
    if (!bankDir.exists())
        bankDir.createDirectory();

    const juce::String fileBase = PatchTranslator::sanitizeFileName(cleanName);
    juce::File targetFile = overwriteExisting
        ? bankDir.getChildFile(fileBase + ".h16")
        : bankDir.getNonexistentChildFile(fileBase, ".h16", false);

    PatchTranslator::PatchMetadata meta;
    meta.name     = cleanName;
    meta.bank     = cleanBank;
    meta.category = desiredMeta.category.isNotEmpty() ? desiredMeta.category : PatchTranslator::inferCategoryFromName(cleanName);
    meta.author   = desiredMeta.author.isNotEmpty() ? desiredMeta.author : "User";
    meta.notes    = desiredMeta.notes;
    meta.tags     = desiredMeta.tags;
    meta.favorite = desiredMeta.isFavorite;

    if (!PatchTranslator::exportNativeH16WithMetadata(targetFile, meta, apvts.copyState()))
        return false;

    const juce::ScopedLock sl(lock);
    if (!discoveredDiskBanks.contains(cleanBank)) {
        discoveredDiskBanks.add(cleanBank);
        discoveredDiskBanks.sort(true);
    }

    PresetEntry newEntry;
    newEntry.id         = targetFile.getFullPathName();
    newEntry.name       = meta.name;
    newEntry.bank       = cleanBank;
    newEntry.category   = meta.category;
    newEntry.author     = meta.author;
    newEntry.notes      = meta.notes;
    newEntry.tags       = meta.tags;
    newEntry.isFactory  = false;
    newEntry.isFavorite = meta.favorite;
    newEntry.file       = targetFile;

    bool replaced = false;
    for (auto& existing : allEntries) {
        if (existing.id == newEntry.id) {
            existing = newEntry;
            replaced = true;
            break;
        }
    }
    if (!replaced)
        allEntries.push_back(std::move(newEntry));

    currentPresetId   = targetFile.getFullPathName();
    currentPresetName = meta.name;
    currentBankName   = cleanBank;
    return true;
}

bool PresetManager::updatePresetMetadata(const juce::String& id,
                                         const juce::String& newCategory,
                                         const juce::StringArray& newTags,
                                         const juce::String& newAuthor,
                                         const juce::String& newNotes)
{
    PresetEntry entry;
    if (!findPresetById(id, entry) || entry.isFactory || !entry.file.existsAsFile())
        return false;

    auto xml = juce::XmlDocument::parse(entry.file);
    if (xml == nullptr)
        return false;

    xml->setAttribute("category", newCategory.isNotEmpty() ? newCategory : "Uncategorized");
    xml->setAttribute("author", newAuthor.isNotEmpty() ? newAuthor : "User");
    xml->setAttribute("notes", newNotes);

    juce::StringArray cleanTags;
    for (const auto& t : newTags) {
        const auto trimmed = t.trim();
        if (trimmed.isNotEmpty())
            cleanTags.addIfNotAlreadyThere(trimmed);
    }
    if (!cleanTags.isEmpty())
        xml->setAttribute("tags", cleanTags.joinIntoString(","));
    else
        xml->removeAttribute("tags");

    if (!xml->writeTo(entry.file))
        return false;

    const juce::ScopedLock sl(lock);
    for (auto& e : allEntries) {
        if (e.id == id) {
            e.category = newCategory.isNotEmpty() ? newCategory : "Uncategorized";
            e.author   = newAuthor.isNotEmpty() ? newAuthor : "User";
            e.notes    = newNotes;
            e.tags     = cleanTags;
            break;
        }
    }
    return true;
}

bool PresetManager::deletePreset(const juce::String& id)
{
    PresetEntry entry;
    if (!findPresetById(id, entry) || entry.isFactory)
        return false;

    if (!entry.file.deleteFile())
        return false;

    const juce::ScopedLock sl(lock);
    allEntries.erase(
        std::remove_if(allEntries.begin(), allEntries.end(),
                       [&](const PresetEntry& e) { return e.id == id; }),
        allEntries.end());

    if (currentPresetId == id) {
        currentPresetId   = "factory::0";
        currentPresetName = factoryBank.getPresetName(0);
        currentBankName   = "Factory";
    }
    return true;
}

bool PresetManager::toggleFavorite(const juce::String& id)
{
    PresetEntry entry;
    if (!findPresetById(id, entry))
        return false;

    const bool newFav = !entry.isFavorite;

    if (entry.isFactory) {
        const juce::ScopedLock sl(lock);
        if (newFav)
            factoryFavoriteIndices.insert(entry.factoryIndex);
        else
            factoryFavoriteIndices.erase(entry.factoryIndex);
        saveFactoryFavorites();
        for (auto& e : allEntries) {
            if (e.id == id) {
                e.isFavorite = newFav;
                break;
            }
        }
        return true;
    }

    if (!entry.file.existsAsFile())
        return false;

    auto xml = juce::XmlDocument::parse(entry.file);
    if (xml == nullptr)
        return false;

    xml->setAttribute("favorite", newFav ? "1" : "0");
    if (!xml->writeTo(entry.file))
        return false;

    const juce::ScopedLock sl(lock);
    for (auto& e : allEntries) {
        if (e.id == id) {
            e.isFavorite = newFav;
            break;
        }
    }
    return true;
}

PresetManager::ImportReport PresetManager::importFileToBank(
    const juce::File& file,
    const juce::String& targetBankOverride,
    juce::AudioProcessorValueTreeState& apvts)
{
    ImportReport report;
    report.totalFiles = 1;

    if (!file.existsAsFile()) {
        report.failedFiles = 1;
        report.message = "File does not exist: " + file.getFileName();
        return report;
    }

    std::vector<PatchTranslator::ExtractedPatch> extracted;
    auto tr = PatchTranslator::extractPatchesFromFile(file, apvts, extracted);
    if (!tr.success || extracted.empty()) {
        report.failedFiles = 1;
        report.message = tr.message.isNotEmpty() ? tr.message : ("Failed to import " + file.getFileName());
        return report;
    }

    // Decide destination bank:
    // - Explicit override wins (unless "Factory")
    // - Multi-patch or .mid/.syx files automatically get their own Bank named after the file
    // - Single .h16/.h2p files go into "User" (or their embedded bank name if non-Factory)
    const juce::String ext = file.getFileExtension().toLowerCase();
    juce::String destBank;
    if (targetBankOverride.isNotEmpty() && !targetBankOverride.equalsIgnoreCase("Factory")) {
        destBank = sanitizeBankName(targetBankOverride);
    } else if (extracted.size() > 1 || ext == ".mid" || ext == ".midi" || ext == ".syx") {
        destBank = sanitizeBankName(file.getFileNameWithoutExtension());
    } else if (extracted.front().metadata.bank.isNotEmpty()
               && !extracted.front().metadata.bank.equalsIgnoreCase("Factory")) {
        destBank = sanitizeBankName(extracted.front().metadata.bank);
    } else {
        destBank = "User";
    }

    const auto bankDir = getPresetsRootDirectory().getChildFile(destBank);
    if (!bankDir.exists())
        bankDir.createDirectory();

    juce::File firstWrittenFile;
    juce::String firstWrittenName;

    for (auto& patch : extracted) {
        patch.metadata.bank = destBank;
        if (patch.metadata.name.isEmpty())
            patch.metadata.name = file.getFileNameWithoutExtension();

        const juce::String baseFileName = PatchTranslator::sanitizeFileName(patch.metadata.name);
        const juce::File outFile = bankDir.getNonexistentChildFile(baseFileName, ".h16", false);
        if (outFile.getFileNameWithoutExtension() != baseFileName)
            patch.metadata.name = outFile.getFileNameWithoutExtension();

        if (PatchTranslator::exportNativeH16WithMetadata(outFile, patch.metadata, patch.stateTree)) {
            ++report.importedPatches;
            if (!firstWrittenFile.existsAsFile()) {
                firstWrittenFile = outFile;
                firstWrittenName = patch.metadata.name;
            }
        }
    }

    rescanAllBanks();

    if (report.importedPatches > 0 && firstWrittenFile.existsAsFile()) {
        loadPresetById(firstWrittenFile.getFullPathName(), apvts);
        report.success = true;
        report.targetBank = destBank;
        report.firstLoadedPresetId = firstWrittenFile.getFullPathName();
        report.firstLoadedPresetName = firstWrittenName;
        report.message = "Imported " + juce::String(report.importedPatches)
                       + " patch(es) into bank '" + destBank + "'";
    } else {
        report.failedFiles = 1;
        report.message = "Failed to write imported patches into bank '" + destBank + "'";
    }

    return report;
}

PresetManager::ImportReport PresetManager::batchImportFilesToBank(
    const juce::Array<juce::File>& files,
    const juce::String& targetBankName,
    juce::AudioProcessorValueTreeState& apvts)
{
    ImportReport report;
    report.totalFiles = files.size();

    if (files.isEmpty()) {
        report.message = "No files selected for batch import.";
        return report;
    }

    const juce::String destBank = (targetBankName.isNotEmpty() && !targetBankName.equalsIgnoreCase("Factory"))
        ? sanitizeBankName(targetBankName)
        : juce::String("Imported");

    const auto bankDir = getPresetsRootDirectory().getChildFile(destBank);
    if (!bankDir.exists())
        bankDir.createDirectory();

    juce::File firstWrittenFile;
    juce::String firstWrittenName;

    for (const auto& srcFile : files) {
        std::vector<PatchTranslator::ExtractedPatch> extracted;
        auto tr = PatchTranslator::extractPatchesFromFile(srcFile, apvts, extracted);
        if (!tr.success || extracted.empty()) {
            ++report.failedFiles;
            continue;
        }

        int fileWritten = 0;
        for (auto& patch : extracted) {
            patch.metadata.bank = destBank;
            if (patch.metadata.name.isEmpty())
                patch.metadata.name = srcFile.getFileNameWithoutExtension();

            const juce::String baseFileName = PatchTranslator::sanitizeFileName(patch.metadata.name);
            const juce::File outFile = bankDir.getNonexistentChildFile(baseFileName, ".h16", false);
            if (outFile.getFileNameWithoutExtension() != baseFileName)
                patch.metadata.name = outFile.getFileNameWithoutExtension();

            if (PatchTranslator::exportNativeH16WithMetadata(outFile, patch.metadata, patch.stateTree)) {
                ++fileWritten;
                ++report.importedPatches;
                if (!firstWrittenFile.existsAsFile()) {
                    firstWrittenFile = outFile;
                    firstWrittenName = patch.metadata.name;
                }
            }
        }

        if (fileWritten == 0)
            ++report.failedFiles;
    }

    rescanAllBanks();

    if (report.importedPatches > 0 && firstWrittenFile.existsAsFile()) {
        loadPresetById(firstWrittenFile.getFullPathName(), apvts);
        report.success = true;
        report.targetBank = destBank;
        report.firstLoadedPresetId = firstWrittenFile.getFullPathName();
        report.firstLoadedPresetName = firstWrittenName;
        report.message = "Batch imported " + juce::String(report.importedPatches)
                       + " patch(es) into bank '" + destBank + "'";
        if (report.failedFiles > 0)
            report.message += " (" + juce::String(report.failedFiles) + " file(s) failed)";
    } else {
        report.message = "Batch import failed: no valid patches could be extracted.";
    }

    return report;
}

} // namespace Redtails::Synth
