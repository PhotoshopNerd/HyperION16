#include "PatchTranslator.h"
#include "FactoryPresetBank.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <utility>
#include <vector>

namespace Redtails::Synth {

void PatchTranslator::setParamPlain(juce::AudioProcessorValueTreeState& apvts,
                                    const juce::String& paramId,
                                    float plainValue)
{
    if (auto* param = apvts.getParameter(paramId)) {
        const float norm = std::clamp(param->convertTo0to1(plainValue), 0.0f, 1.0f);
        param->setValueNotifyingHost(norm);
    }
}

void PatchTranslator::setParamNormalized(juce::AudioProcessorValueTreeState& apvts,
                                         const juce::String& paramId,
                                         float norm0to1)
{
    if (auto* param = apvts.getParameter(paramId)) {
        param->setValueNotifyingHost(std::clamp(norm0to1, 0.0f, 1.0f));
    }
}

juce::ValueTree PatchTranslator::createDefaultStateTree(const juce::AudioProcessorValueTreeState& apvts)
{
    juce::ValueTree tree(apvts.state.getType());
    for (auto* param : apvts.processor.getParameters()) {
        if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*>(param)) {
            juce::ValueTree node("PARAM");
            node.setProperty("id", ranged->getParameterID(), nullptr);
            node.setProperty("value", ranged->convertFrom0to1(ranged->getDefaultValue()), nullptr);
            tree.addChild(node, -1, nullptr);
        }
    }
    return tree;
}

void PatchTranslator::setTreeParamPlain(const juce::AudioProcessorValueTreeState& apvts,
                                        juce::ValueTree& stateTree,
                                        const juce::String& paramId,
                                        float plainValue)
{
    if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*>(apvts.getParameter(paramId))) {
        const float clampedPlain = ranged->convertFrom0to1(
            std::clamp(ranged->convertTo0to1(plainValue), 0.0f, 1.0f));
        for (int i = 0; i < stateTree.getNumChildren(); ++i) {
            auto child = stateTree.getChild(i);
            if (child.hasType("PARAM") && child.getProperty("id").toString() == paramId) {
                child.setProperty("value", clampedPlain, nullptr);
                return;
            }
        }
        juce::ValueTree node("PARAM");
        node.setProperty("id", paramId, nullptr);
        node.setProperty("value", clampedPlain, nullptr);
        stateTree.addChild(node, -1, nullptr);
    }
}

void PatchTranslator::setTreeParamNormalized(const juce::AudioProcessorValueTreeState& apvts,
                                             juce::ValueTree& stateTree,
                                             const juce::String& paramId,
                                             float norm0to1)
{
    if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*>(apvts.getParameter(paramId))) {
        const float plain = ranged->convertFrom0to1(std::clamp(norm0to1, 0.0f, 1.0f));
        setTreeParamPlain(apvts, stateTree, paramId, plain);
    }
}

void PatchTranslator::applyTreePreservingTheme(juce::AudioProcessorValueTreeState& apvts,
                                               juce::ValueTree& stateTree)
{
    migrateStateTree(stateTree);
    const auto* themePtr = apvts.getRawParameterValue("uiTheme");
    const auto* autoPtr  = apvts.getRawParameterValue("autoTheme");
    const float currentTheme = themePtr != nullptr ? themePtr->load() : 0.0f;
    const float currentAuto  = autoPtr  != nullptr ? autoPtr->load()  : 0.0f;

    apvts.replaceState(stateTree);
    if (themePtr != nullptr) setParamPlain(apvts, "uiTheme", currentTheme);
    if (autoPtr  != nullptr) setParamPlain(apvts, "autoTheme", currentAuto);
}

juce::String PatchTranslator::sanitizeFileName(const juce::String& rawName)
{
    juce::String clean = rawName.trim();
    if (clean.isEmpty())
        clean = "Translated_Patch";

    clean = clean.retainCharacters("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 _-()");
    clean = clean.trim();
    return clean.isEmpty() ? juce::String("Translated_Patch") : clean;
}

juce::String PatchTranslator::inferCategoryFromName(const juce::String& patchName)
{
    const juce::String lower = patchName.toLowerCase();
    if (lower.contains("init"))                                          return "Init";
    if (lower.contains("bass") || lower.contains("bs ") || lower.startsWith("bs")
        || lower.contains("sub") || lower.contains("303") || lower.contains("reese"))
                                                                         return "Bass";
    if (lower.contains("lead") || lower.contains("ld ") || lower.startsWith("ld")
        || lower.contains("solo") || lower.contains("sync"))
                                                                         return "Lead";
    if (lower.contains("pad") || lower.contains("pd ") || lower.startsWith("pd")
        || lower.contains("string") || lower.contains("choir") || lower.contains("warm"))
                                                                         return "Pad";
    if (lower.contains("brass") || lower.contains("br ") || lower.startsWith("br")
        || lower.contains("horn") || lower.contains("cs-80"))
                                                                         return "Brass";
    if (lower.contains("pluck") || lower.contains("pl ") || lower.startsWith("pl")
        || lower.contains("bell") || lower.contains("mallet") || lower.contains("harp"))
                                                                         return "Pluck";
    if (lower.contains("key") || lower.contains("piano") || lower.contains("organ")
        || lower.contains("ep ") || lower.contains("clav"))
                                                                         return "Keys";
    if (lower.contains("arp") || lower.contains("seq") || lower.contains("gate")
        || lower.contains("step") || lower.contains("pulse"))
                                                                         return "Arp / Seq";
    if (lower.contains("fx") || lower.contains("sfx") || lower.contains("atmos")
        || lower.contains("drone") || lower.contains("sweep") || lower.contains("noise")
        || lower.contains("riser") || lower.contains("hit"))
                                                                         return "FX / Atmos";
    return "Uncategorized";
}

void PatchTranslator::extractAllSysExFrames(const uint8_t* data,
                                            size_t numBytes,
                                            std::vector<std::vector<uint8_t>>& outFrames)
{
    outFrames.clear();
    if (data == nullptr || numBytes < 6)
        return;

    size_t pos = 0;
    while (pos < numBytes) {
        while (pos < numBytes && data[pos] != 0xF0)
            ++pos;
        if (pos >= numBytes)
            break;

        const size_t start = pos;
        ++pos;
        while (pos < numBytes && data[pos] != 0xF7 && data[pos] != 0xF0)
            ++pos;

        if (pos < numBytes && data[pos] == 0xF7) {
            const size_t end = pos;
            if ((end - start) >= 5) {
                outFrames.emplace_back(data + start, data + end + 1);
            }
            ++pos;
        } else {
            // Unterminated SysEx frame (e.g. raw buffer ending without 0xF7)
            if ((pos - start) >= 5) {
                std::vector<uint8_t> framed(data + start, data + pos);
                framed.push_back(0xF7);
                outFrames.push_back(std::move(framed));
            }
        }
    }
}

PatchTranslator::TranslationResult PatchTranslator::importFromFile(
    const juce::File& file,
    juce::AudioProcessorValueTreeState& apvts)
{
    TranslationResult res;
    if (!file.existsAsFile()) {
        res.message = "Patch file does not exist: " + file.getFullPathName();
        return res;
    }

    const juce::String ext = file.getFileExtension().toLowerCase();
    if (ext == ".h16" || ext == ".xml")
        return importNativeH16(file, apvts);
    if (ext == ".h2p")
        return importUheH2P(file, apvts);
    if (ext == ".syx")
        return importSysExFile(file, apvts);
    if (ext == ".mid" || ext == ".midi")
        return importMidiFile(file, apvts);

    res.message = "Unsupported patch extension '" + ext + "'. Supported: .h16, .h2p, .syx, .mid";
    return res;
}

PatchTranslator::TranslationResult PatchTranslator::extractPatchesFromFile(
    const juce::File& file,
    juce::AudioProcessorValueTreeState& apvts,
    std::vector<ExtractedPatch>& outPatches)
{
    outPatches.clear();
    TranslationResult res;

    if (!file.existsAsFile()) {
        res.message = "Patch file does not exist: " + file.getFullPathName();
        return res;
    }

    const juce::String ext = file.getFileExtension().toLowerCase();

    if (ext == ".h16" || ext == ".xml") {
        PatchMetadata meta;
        juce::ValueTree tree;
        res = importNativeH16ToTree(file, apvts, tree, &meta);
        if (res.success) {
            ExtractedPatch ep;
            ep.metadata = meta;
            ep.sourceFormat = res.sourceFormat;
            ep.stateTree = std::move(tree);
            outPatches.push_back(std::move(ep));
            res.extractedCount = 1;
        }
        return res;
    }

    if (ext == ".h2p") {
        PatchMetadata meta;
        juce::ValueTree tree;
        res = importUheH2PToTree(file, apvts, tree, &meta);
        if (res.success) {
            ExtractedPatch ep;
            ep.metadata = meta;
            ep.sourceFormat = res.sourceFormat;
            ep.stateTree = std::move(tree);
            outPatches.push_back(std::move(ep));
            res.extractedCount = 1;
        }
        return res;
    }

    if (ext == ".syx") {
        res.sourceFormat = "MIDI SysEx (.syx)";
        juce::MemoryBlock mb;
        if (!file.loadFileAsData(mb) || mb.getSize() == 0) {
            res.message = "Could not read SysEx bytes from " + file.getFileName();
            return res;
        }

        std::vector<std::vector<uint8_t>> frames;
        extractAllSysExFrames(static_cast<const uint8_t*>(mb.getData()), mb.getSize(), frames);

        const juce::String baseName = file.getFileNameWithoutExtension();
        for (size_t idx = 0; idx < frames.size(); ++idx) {
            const juce::String fallback = (frames.size() == 1)
                ? baseName
                : (baseName + " " + juce::String(static_cast<int>(idx) + 1).paddedLeft('0', 3));

            PatchMetadata meta;
            juce::ValueTree tree;
            auto tr = importSysExBytesToTree(frames[idx].data(), frames[idx].size(),
                                             fallback, "MIDI SysEx (.syx)", apvts, tree, &meta);
            if (tr.success) {
                ExtractedPatch ep;
                ep.metadata = meta;
                ep.sourceFormat = tr.sourceFormat;
                ep.stateTree = std::move(tree);
                outPatches.push_back(std::move(ep));
            }
        }

        if (!outPatches.empty()) {
            res.success = true;
            res.extractedCount = static_cast<int>(outPatches.size());
            res.presetName = outPatches.front().metadata.name;
            res.message = "Extracted " + juce::String(res.extractedCount)
                        + " SysEx patch(es) from " + file.getFileName();
        } else {
            res.message = "No valid SysEx patch frames found in " + file.getFileName();
        }
        return res;
    }

    if (ext == ".mid" || ext == ".midi") {
        res.sourceFormat = "Standard MIDI (.mid)";
        res.presetName = file.getFileNameWithoutExtension();

        juce::FileInputStream stream(file);
        if (!stream.openedOk()) {
            res.message = "Unable to open MIDI file " + file.getFileName();
            return res;
        }

        juce::MidiFile midiFile;
        if (!midiFile.readFrom(stream)) {
            res.message = "Invalid Standard MIDI File: " + file.getFileName();
            return res;
        }

        // Collect ALL SysEx messages across ALL tracks
        std::vector<std::vector<uint8_t>> sysExMessages;
        for (int t = 0; t < midiFile.getNumTracks(); ++t) {
            if (const auto* track = midiFile.getTrack(t)) {
                for (int i = 0; i < track->getNumEvents(); ++i) {
                    const auto& msg = track->getEventPointer(i)->message;
                    if (msg.isSysEx() && msg.getSysExDataSize() >= 5) {
                        std::vector<uint8_t> framed;
                        framed.reserve(static_cast<size_t>(msg.getSysExDataSize()) + 2);
                        framed.push_back(0xF0);
                        const uint8_t* raw = msg.getSysExData();
                        framed.insert(framed.end(), raw, raw + msg.getSysExDataSize());
                        framed.push_back(0xF7);
                        sysExMessages.push_back(std::move(framed));
                    }
                }
            }
        }

        const juce::String baseName = file.getFileNameWithoutExtension();
        if (!sysExMessages.empty()) {
            for (size_t idx = 0; idx < sysExMessages.size(); ++idx) {
                const juce::String fallback = (sysExMessages.size() == 1)
                    ? baseName
                    : (baseName + " " + juce::String(static_cast<int>(idx) + 1).paddedLeft('0', 3));

                PatchMetadata meta;
                juce::ValueTree tree;
                auto tr = importSysExBytesToTree(sysExMessages[idx].data(), sysExMessages[idx].size(),
                                                 fallback, "MIDI SysEx (.mid)", apvts, tree, &meta);
                if (tr.success) {
                    ExtractedPatch ep;
                    ep.metadata = meta;
                    ep.sourceFormat = tr.sourceFormat;
                    ep.stateTree = std::move(tree);
                    outPatches.push_back(std::move(ep));
                }
            }

            if (!outPatches.empty()) {
                res.success = true;
                res.extractedCount = static_cast<int>(outPatches.size());
                res.presetName = outPatches.front().metadata.name;
                res.sourceFormat = "MIDI SysEx (.mid)";
                res.message = "Extracted " + juce::String(res.extractedCount)
                            + " SysEx patch(es) from " + file.getFileName();
                return res;
            }
        }

        // Fallback: extract initial MIDI CC snapshot if no SysEx patches existed
        juce::ValueTree ccTree;
        auto ccRes = importMidiCCToTree(midiFile, baseName, apvts, ccTree);
        if (ccRes.success) {
            ExtractedPatch ep;
            ep.metadata.name = ccRes.presetName;
            ep.metadata.category = inferCategoryFromName(ccRes.presetName);
            ep.metadata.author = "MIDI Import";
            ep.metadata.tags.addIfNotAlreadyThere("MIDI CC");
            ep.sourceFormat = ccRes.sourceFormat;
            ep.stateTree = std::move(ccTree);
            outPatches.push_back(std::move(ep));
            ccRes.extractedCount = 1;
        }
        return ccRes;
    }

    res.message = "Unsupported patch extension '" + ext + "'. Supported: .h16, .h2p, .syx, .mid";
    return res;
}

bool PatchTranslator::exportNativeH16(const juce::File& file,
                                      const juce::String& presetName,
                                      juce::AudioProcessorValueTreeState& apvts)
{
    PatchMetadata meta;
    meta.name = presetName.isNotEmpty() ? presetName : file.getFileNameWithoutExtension();
    meta.bank = "User";
    meta.category = inferCategoryFromName(meta.name);
    meta.author = "User";
    return exportNativeH16WithMetadata(file, meta, apvts.copyState());
}

void PatchTranslator::migrateStateTree(juce::ValueTree& stateTree)
{
    if (!stateTree.isValid())
        return;

    constexpr int kCurrentStateFormatVersion = 2;
    const int stateFormatVersion = static_cast<int>(stateTree.getProperty("stateFormatVersion", 0));
    if (stateFormatVersion < kCurrentStateFormatVersion) {
        for (int i = 0; i < stateTree.getNumChildren(); ++i) {
            auto child = stateTree.getChild(i);
            if (!child.hasType("PARAM") || child.getProperty("id").toString() != "arpMode")
                continue;

            const int legacyMode = static_cast<int>(child.getProperty("value", 0));
            int migratedMode = legacyMode;
            switch (legacyMode) {
                case 4: migratedMode = 5; break;
                case 5: migratedMode = 6; break;
                case 6: migratedMode = 4; break;
                default: break;
            }
            child.setProperty("value", std::clamp(migratedMode, 0, 8), nullptr);
        }
        stateTree.setProperty("stateFormatVersion", kCurrentStateFormatVersion, nullptr);
    }

    static constexpr std::array<std::pair<const char*, const char*>, 6> kParamAliases {{
        { "osc3Mode", "osc3_mode" },
        { "oscFmMode", "osc_fm_mode" },
        { "oscFmAmount", "osc_fm_amount" },
        { "oscPunch", "osc_punch" },
        { "oscPhaseInit", "osc_phase_init" },
        { "wtFormantShift", "wt_formant_shift" }
    }};
    for (const auto& alias : kParamAliases) {
        juce::ValueTree legacyParam;
        juce::ValueTree canonicalParam;
        for (int i = 0; i < stateTree.getNumChildren(); ++i) {
            auto child = stateTree.getChild(i);
            if (!child.hasType("PARAM"))
                continue;
            const auto id = child.getProperty("id").toString();
            if (id == alias.first)
                legacyParam = child;
            else if (id == alias.second)
                canonicalParam = child;
        }
        if (!legacyParam.isValid())
            continue;
        if (canonicalParam.isValid())
            stateTree.removeChild(legacyParam, nullptr);
        else
            legacyParam.setProperty("id", alias.second, nullptr);
    }

    auto findParam = [&](const juce::String& id) -> juce::ValueTree {
        for (int i = 0; i < stateTree.getNumChildren(); ++i) {
            auto child = stateTree.getChild(i);
            if (child.hasType("PARAM") && child.getProperty("id").toString() == id)
                return child;
        }
        return {};
    };

    float osc1WaveVal = 0.0f;
    if (auto p1 = findParam("osc1Wave"); p1.isValid())
        osc1WaveVal = static_cast<float>(p1.getProperty("value", 0.0f));

    auto ensureOscWave = [&](const juce::String& id, float fallbackWave) {
        if (auto existing = findParam(id); existing.isValid()) {
            const float clamped = std::clamp(static_cast<float>(existing.getProperty("value", fallbackWave)), 0.0f, 15.0f);
            existing.setProperty("value", clamped, nullptr);
        } else {
            juce::ValueTree newParam("PARAM");
            newParam.setProperty("id", id, nullptr);
            newParam.setProperty("value", std::clamp(fallbackWave, 0.0f, 15.0f), nullptr);
            stateTree.addChild(newParam, -1, nullptr);
        }
    };

    ensureOscWave("osc2Wave", osc1WaveVal);
    ensureOscWave("osc3Wave", osc1WaveVal);

    // Legacy migration: if a patch mixes in Osc 3 (osc3Mix > 0.001) and no
    // osc3_mode property was saved yet, default osc3_mode to Slave (1.0f).
    if (auto pMix = findParam("osc3Mix"); pMix.isValid()) {
        const float mixVal = static_cast<float>(pMix.getProperty("value", 0.0f));
        if (mixVal > 0.001f && !findParam("osc3_mode").isValid()) {
            juce::ValueTree modeParam("PARAM");
            modeParam.setProperty("id", "osc3_mode", nullptr);
            modeParam.setProperty("value", 1.0f, nullptr);
            stateTree.addChild(modeParam, -1, nullptr);
        }
    }
}

bool PatchTranslator::exportNativeH16WithMetadata(const juce::File& file,
                                                  const PatchMetadata& metadata,
                                                  const juce::ValueTree& stateTree)
{
    auto root = std::make_unique<juce::XmlElement>("HyperION16Patch");
    const juce::String finalName = metadata.name.isNotEmpty()
        ? metadata.name
        : file.getFileNameWithoutExtension();

    root->setAttribute("name", finalName);
    root->setAttribute("formatVersion", "0.8.0");
    root->setAttribute("bank", metadata.bank.isNotEmpty() ? metadata.bank : "User");
    root->setAttribute("category", metadata.category.isNotEmpty() ? metadata.category : "Uncategorized");
    root->setAttribute("author", metadata.author.isNotEmpty() ? metadata.author : "User");
    root->setAttribute("favorite", metadata.favorite ? "1" : "0");
    if (metadata.notes.isNotEmpty())
        root->setAttribute("notes", metadata.notes);

    juce::StringArray cleanTags;
    for (const auto& t : metadata.tags) {
        const auto trimmed = t.trim();
        if (trimmed.isNotEmpty())
            cleanTags.addIfNotAlreadyThere(trimmed);
    }
    if (!cleanTags.isEmpty())
        root->setAttribute("tags", cleanTags.joinIntoString(","));

    juce::ValueTree cleanTree = stateTree.createCopy();
    migrateStateTree(cleanTree);
    if (auto stateXml = cleanTree.createXml())
        root->addChildElement(stateXml.release());

    juce::File target = file;
    if (!target.hasFileExtension(".h16"))
        target = target.withFileExtension(".h16");

    if (!target.getParentDirectory().exists())
        target.getParentDirectory().createDirectory();

    return root->writeTo(target);
}

bool PatchTranslator::readNativeH16Metadata(const juce::File& file, PatchMetadata& outMetadata)
{
    if (!file.existsAsFile())
        return false;

    auto xml = juce::XmlDocument::parse(file);
    if (xml == nullptr)
        return false;

    outMetadata = PatchMetadata{};
    outMetadata.name     = xml->getStringAttribute("name", file.getFileNameWithoutExtension());
    outMetadata.bank     = xml->getStringAttribute("bank", file.getParentDirectory().getFileName());
    outMetadata.category = xml->getStringAttribute("category", inferCategoryFromName(outMetadata.name));
    outMetadata.author   = xml->getStringAttribute("author", "User");
    outMetadata.notes    = xml->getStringAttribute("notes", "");
    outMetadata.favorite = xml->getBoolAttribute("favorite", false);

    const juce::String tagCsv = xml->getStringAttribute("tags", "");
    if (tagCsv.isNotEmpty()) {
        juce::StringArray tokens;
        tokens.addTokens(tagCsv, ",", "\"");
        for (const auto& tok : tokens) {
            const auto trimmed = tok.trim();
            if (trimmed.isNotEmpty())
                outMetadata.tags.addIfNotAlreadyThere(trimmed);
        }
    }
    return true;
}

PatchTranslator::BatchResult PatchTranslator::batchConvertToH16(
    const juce::Array<juce::File>& files,
    const juce::File& outputDir,
    juce::AudioProcessorValueTreeState& apvts)
{
    BatchResult batch;
    batch.totalFiles = files.size();

    if (files.isEmpty()) {
        batch.summary = "No files selected for batch conversion.";
        return batch;
    }

    if (!outputDir.exists())
        outputDir.createDirectory();

    // Detached ValueTree extraction leaves live APVTS untouched during batch conversion.

    for (const auto& srcFile : files) {
        std::vector<ExtractedPatch> extracted;
        auto tr = extractPatchesFromFile(srcFile, apvts, extracted);
        if (!tr.success || extracted.empty()) {
            ++batch.failed;
            continue;
        }

        int writtenForFile = 0;
        for (auto& patch : extracted) {
            if (patch.metadata.bank.isEmpty())
                patch.metadata.bank = outputDir.getFileName();

            const juce::String outName = sanitizeFileName(
                patch.metadata.name.isNotEmpty() ? patch.metadata.name : srcFile.getFileNameWithoutExtension());
            const juce::File outFile = outputDir.getNonexistentChildFile(outName, ".h16", false);
            if (outFile.getFileNameWithoutExtension() != outName)
                patch.metadata.name = outFile.getFileNameWithoutExtension();

            if (exportNativeH16WithMetadata(outFile, patch.metadata, patch.stateTree)) {
                ++writtenForFile;
                ++batch.totalPatchesExtracted;
            }
        }

        if (writtenForFile > 0)
            ++batch.succeeded;
        else
            ++batch.failed;
    }

    batch.summary = "Batch converted " + juce::String(batch.totalPatchesExtracted)
                  + " patch(es) from " + juce::String(batch.succeeded) + " / "
                  + juce::String(batch.totalFiles) + " file(s) to .h16";
    if (batch.failed > 0)
        batch.summary += " (" + juce::String(batch.failed) + " failed)";

    return batch;
}

PatchTranslator::TranslationResult PatchTranslator::importNativeH16ToTree(
    const juce::File& file,
    const juce::AudioProcessorValueTreeState& apvts,
    juce::ValueTree& outTree,
    PatchMetadata* outMeta)
{
    TranslationResult res;
    res.sourceFormat = "HyperION16 Native (.h16)";

    auto xml = juce::XmlDocument::parse(file);
    if (xml == nullptr) {
        res.message = "Failed to parse XML in " + file.getFileName();
        return res;
    }

    res.presetName = xml->getStringAttribute("name", file.getFileNameWithoutExtension());

    if (outMeta != nullptr) {
        readNativeH16Metadata(file, *outMeta);
        outMeta->name = res.presetName;
    }

    if (auto* paramsXml = xml->getChildByName(apvts.state.getType().toString())) {
        auto tree = juce::ValueTree::fromXml(*paramsXml);
        if (tree.isValid()) {
            migrateStateTree(tree);
            outTree = std::move(tree);
            res.success = true;
            res.extractedCount = 1;
            res.message = "Loaded native preset '" + res.presetName + "'";
            return res;
        }
    }

    if (xml->hasTagName(apvts.state.getType().toString())) {
        auto tree = juce::ValueTree::fromXml(*xml);
        if (tree.isValid()) {
            migrateStateTree(tree);
            outTree = std::move(tree);
            res.success = true;
            res.extractedCount = 1;
            res.message = "Loaded preset '" + res.presetName + "'";
            return res;
        }
    }

    juce::ValueTree tree = createDefaultStateTree(apvts);
    int appliedCount = 0;
    for (auto* child : xml->getChildIterator()) {
        if (child->hasTagName("Param")) {
            const auto id = child->getStringAttribute("id");
            const float val = static_cast<float>(child->getDoubleAttribute("value", 0.0));
            if (id.isNotEmpty() && apvts.getParameter(id) != nullptr) {
                setTreeParamPlain(apvts, tree, id, val);
                ++appliedCount;
            }
        }
    }

    if (appliedCount > 0) {
        migrateStateTree(tree);
        outTree = std::move(tree);
        res.success = true;
        res.extractedCount = 1;
        res.message = "Loaded " + juce::String(appliedCount) + " parameters from '" + res.presetName + "'";
    } else {
        res.message = "No valid HyperION16 parameter tree found in " + file.getFileName();
    }
    return res;
}

PatchTranslator::TranslationResult PatchTranslator::importNativeH16(
    const juce::File& file,
    juce::AudioProcessorValueTreeState& apvts,
    PatchMetadata* outMeta)
{
    juce::ValueTree tree;
    auto res = importNativeH16ToTree(file, apvts, tree, outMeta);
    if (res.success && tree.isValid())
        applyTreePreservingTheme(apvts, tree);
    return res;
}

PatchTranslator::TranslationResult PatchTranslator::importUheH2PToTree(
    const juce::File& file,
    const juce::AudioProcessorValueTreeState& apvts,
    juce::ValueTree& outTree,
    PatchMetadata* outMeta)
{
    TranslationResult res;
    res.sourceFormat = "u-he H2P (.h2p)";
    res.presetName = file.getFileNameWithoutExtension();

    juce::StringArray lines;
    file.readLines(lines);
    if (lines.isEmpty()) {
        res.message = "Empty .h2p file: " + file.getFileName();
        return res;
    }

    outTree = createDefaultStateTree(apvts);

    int detectedBank = 4; // Diva Circuit
    int detectedFilter = 0; // Jupiter LP 24dB
    juce::String detectedTag = "Diva";
    juce::String detectedAuthor = "u-he Import";
    int mappedCount = 0;
    int osc1WaveIdx = 0;
    int osc2WaveIdx = -1;
    int osc3WaveIdx = -1;

    auto mapWaveIndex = [](float raw, float norm) noexcept -> int {
        if (raw >= 0.0f && raw <= 15.0f && std::abs(raw - std::round(raw)) < 0.01f)
            return std::clamp(static_cast<int>(std::round(raw)), 0, 15);
        return std::clamp(static_cast<int>(std::round(norm * 15.0f)), 0, 15);
    };

    auto normFromUheVal = [](float v) noexcept -> float {
        if (v >= 0.0f && v <= 1.0f)
            return v;
        if (v >= 0.0f && v <= 100.0f)
            return v * 0.01f;
        if (v >= -100.0f && v <= 100.0f)
            return std::clamp((v + 100.0f) * 0.005f, 0.0f, 1.0f);
        if (v >= 0.0f && v <= 127.0f)
            return v / 127.0f;
        return std::clamp(v, 0.0f, 1.0f);
    };

    for (const auto& rawLine : lines) {
        const juce::String line = rawLine.trim();
        if (line.isEmpty())
            continue;

        if (line.startsWith("#")) {
            const juce::String lower = line.toLowerCase();
            if (lower.contains("jupiter")) {
                detectedBank = 1;
                detectedFilter = 0;
                detectedTag = "Jupiter-8";
            } else if (lower.contains("oberheim") || lower.contains("sem")) {
                detectedBank = 2;
                detectedFilter = 2;
                detectedTag = "Oberheim";
            } else if (lower.contains("prophet") || lower.contains("sequential")) {
                detectedBank = 2;
                detectedFilter = 0;
                detectedTag = "Sequential";
            } else if (lower.contains("virus")) {
                detectedBank = 0;
                detectedTag = "Virus TI";
            } else if (lower.contains("peak")) {
                detectedBank = 3;
                detectedTag = "Novation Peak";
            }
            continue;
        }

        const int eqIdx = line.indexOfChar('=');
        if (eqIdx <= 0)
            continue;

        const juce::String key = line.substring(0, eqIdx).trim().toLowerCase();
        const juce::String valStr = line.substring(eqIdx + 1).trim();

        if (key == "name" || key == "patchname") {
            const juce::String cleaned = valStr.unquoted().trim();
            if (cleaned.isNotEmpty())
                res.presetName = cleaned;
            continue;
        }
        if (key == "author") {
            const juce::String cleaned = valStr.unquoted().trim();
            if (cleaned.isNotEmpty())
                detectedAuthor = cleaned;
            continue;
        }

        const float rawVal = valStr.getFloatValue();
        const float normVal = normFromUheVal(rawVal);

        if (key == "detune" || key == "unison_detune" || key == "osc_detune") {
            setTreeParamNormalized(apvts, outTree, "unisonDetune", normVal);
            ++mappedCount;
        } else if (key == "spread" || key == "pan_spread" || key == "voicespread") {
            setTreeParamNormalized(apvts, outTree, "voiceSpread", normVal);
            ++mappedCount;
        } else if (key == "drift" || key == "vintagedrift" || key == "slop") {
            setTreeParamNormalized(apvts, outTree, "vintageDrift", normVal);
            ++mappedCount;
        } else if (key == "sub" || key == "submix" || key == "sub_vol") {
            setTreeParamNormalized(apvts, outTree, "subMix", normVal);
            ++mappedCount;
        } else if (key == "noise" || key == "noiselevel" || key == "noise_vol") {
            setTreeParamNormalized(apvts, outTree, "noiseLevel", normVal);
            ++mappedCount;
        } else if (key == "wavepos" || key == "wavetable" || key == "shape") {
            setTreeParamNormalized(apvts, outTree, "wavePos", normVal);
            ++mappedCount;
        } else if (key == "cut" || key == "cutoff" || key == "vcf_cutoff" || key == "f1cutoff") {
            if (rawVal > 127.0f)
                setTreeParamPlain(apvts, outTree, "filter1Cutoff", std::clamp(rawVal, 15.0f, 22000.0f));
            else
                setTreeParamNormalized(apvts, outTree, "filter1Cutoff", normVal);
            ++mappedCount;
        } else if (key == "res" || key == "reso" || key == "resonance" || key == "vcf_res") {
            setTreeParamNormalized(apvts, outTree, "filter1Res", normVal);
            ++mappedCount;
        } else if (key == "drive" || key == "vcf_drive" || key == "overload") {
            setTreeParamNormalized(apvts, outTree, "filter1Drive", normVal);
            ++mappedCount;
        } else if (key == "envamt" || key == "vcf_env" || key == "f1env") {
            const float bipolar = (rawVal < 0.0f) ? std::clamp(rawVal / 100.0f, -1.0f, 1.0f)
                                                  : std::clamp(normVal, -1.0f, 1.0f);
            setTreeParamPlain(apvts, outTree, "filter1EnvAmt", bipolar);
            ++mappedCount;
        } else if (key == "atk" || key == "attack" || key == "env1_a") {
            setTreeParamNormalized(apvts, outTree, "env1A", normVal);
            ++mappedCount;
        } else if (key == "dec" || key == "decay" || key == "env1_d") {
            setTreeParamNormalized(apvts, outTree, "env1D", normVal);
            ++mappedCount;
        } else if (key == "sus" || key == "sustain" || key == "env1_s") {
            setTreeParamNormalized(apvts, outTree, "env1S", normVal);
            ++mappedCount;
        } else if (key == "rel" || key == "release" || key == "env1_r") {
            setTreeParamNormalized(apvts, outTree, "env1R", normVal);
            ++mappedCount;
        } else if (key == "phasermix" || key == "phsmix" || key == "phaser" || key == "phaser_mix" || key == "phaserwet") {
            setTreeParamNormalized(apvts, outTree, "phaserMix", normVal);
            ++mappedCount;
        } else if (key == "phaserrate" || key == "phsrate" || key == "phaser_rate") {
            setTreeParamNormalized(apvts, outTree, "phaserRate", normVal);
            ++mappedCount;
        } else if (key == "phaserdepth" || key == "phsdepth" || key == "phaser_depth") {
            setTreeParamNormalized(apvts, outTree, "phaserDepth", normVal);
            ++mappedCount;
        } else if (key == "phaserfb" || key == "phaserfeedback" || key == "phsfb") {
            setTreeParamNormalized(apvts, outTree, "phaserFeedback", normVal);
            ++mappedCount;
        } else if (key == "chorusmix" || key == "chmix" || key == "chorus" || key == "chorus_mix") {
            setTreeParamNormalized(apvts, outTree, "chorusMix", normVal);
            ++mappedCount;
        } else if (key == "delaymix" || key == "dlymix" || key == "delay" || key == "delay_mix") {
            setTreeParamNormalized(apvts, outTree, "delayMix", normVal);
            ++mappedCount;
        } else if (key == "delaytime" || key == "dlytime" || key == "delay_time") {
            if (rawVal >= 1.0f && rawVal <= 2500.0f)
                setTreeParamPlain(apvts, outTree, "delayTime", rawVal);
            else
                setTreeParamNormalized(apvts, outTree, "delayTime", normVal);
            ++mappedCount;
        } else if (key == "delayfb" || key == "delayfeedback" || key == "dlyfb") {
            setTreeParamNormalized(apvts, outTree, "delayFeedback", normVal);
            ++mappedCount;
        } else if (key == "reverbmix" || key == "revmix" || key == "reverb" || key == "reverb_mix" || key == "reverbwet") {
            setTreeParamNormalized(apvts, outTree, "reverbMix", normVal);
            ++mappedCount;
        } else if (key == "reverbdecay" || key == "revdecay" || key == "reverbtime" || key == "revtime" || key == "reverb_decay") {
            if (rawVal >= 0.1f && rawVal <= 30.0f)
                setTreeParamPlain(apvts, outTree, "reverbDecay", rawVal);
            else
                setTreeParamNormalized(apvts, outTree, "reverbDecay", normVal);
            ++mappedCount;
        } else if (key == "reverbsize" || key == "revsize" || key == "reverb_size") {
            setTreeParamNormalized(apvts, outTree, "reverbSize", normVal);
            ++mappedCount;
        } else if (key == "reverbdamp" || key == "revdamp" || key == "reverb_damp") {
            if (rawVal >= 250.0f && rawVal <= 20000.0f)
                setTreeParamPlain(apvts, outTree, "reverbDamp", rawVal);
            else
                setTreeParamNormalized(apvts, outTree, "reverbDamp", normVal);
            ++mappedCount;
        } else if (key == "gluethresh" || key == "compthresh" || key == "comp_thresh" || key == "compressor" || key == "comp") {
            if (rawVal <= 0.0f && rawVal >= -40.0f)
                setTreeParamPlain(apvts, outTree, "glueThresh", rawVal);
            else
                setTreeParamPlain(apvts, outTree, "glueThresh", -40.0f * normVal);
            ++mappedCount;
        } else if (key == "glueratio" || key == "compratio" || key == "comp_ratio") {
            if (rawVal >= 1.0f && rawVal <= 20.0f)
                setTreeParamPlain(apvts, outTree, "glueRatio", rawVal);
            else
                setTreeParamNormalized(apvts, outTree, "glueRatio", normVal);
            ++mappedCount;
        } else if (key == "gluemakeup" || key == "compmakeup" || key == "comp_makeup") {
            if (rawVal >= 0.0f && rawVal <= 24.0f)
                setTreeParamPlain(apvts, outTree, "glueMakeup", rawVal);
            else
                setTreeParamNormalized(apvts, outTree, "glueMakeup", normVal);
            ++mappedCount;
        } else if (key == "limiterceiling" || key == "ceiling" || key == "lim_ceiling") {
            if (rawVal <= 0.0f && rawVal >= -12.0f)
                setTreeParamPlain(apvts, outTree, "limiterCeiling", rawVal);
            else
                setTreeParamNormalized(apvts, outTree, "limiterCeiling", normVal);
            ++mappedCount;
        } else if (key == "volume" || key == "master" || key == "mastergain" || key == "outvol") {
            setTreeParamNormalized(apvts, outTree, "masterGain", normVal);
            ++mappedCount;
        } else if (key == "osc1wave" || key == "osc1_wave" || key == "vco1wave" || key == "vco1_wave" || key == "wave1") {
            osc1WaveIdx = mapWaveIndex(rawVal, normVal);
            ++mappedCount;
        } else if (key == "osc2wave" || key == "osc2_wave" || key == "vco2wave" || key == "vco2_wave" || key == "wave2") {
            osc2WaveIdx = mapWaveIndex(rawVal, normVal);
            ++mappedCount;
        } else if (key == "osc3wave" || key == "osc3_wave" || key == "vco3wave" || key == "vco3_wave" || key == "wave3") {
            osc3WaveIdx = mapWaveIndex(rawVal, normVal);
            ++mappedCount;
        }
    }

    setTreeParamPlain(apvts, outTree, "osc1Bank", static_cast<float>(detectedBank));
    setTreeParamPlain(apvts, outTree, "osc1Wave", static_cast<float>(osc1WaveIdx));
    setTreeParamPlain(apvts, outTree, "osc2Wave", static_cast<float>(osc2WaveIdx >= 0 ? osc2WaveIdx : osc1WaveIdx));
    setTreeParamPlain(apvts, outTree, "osc3Wave", static_cast<float>(osc3WaveIdx >= 0 ? osc3WaveIdx : osc1WaveIdx));
    setTreeParamPlain(apvts, outTree, "filter1Model", static_cast<float>(detectedFilter));

    if (outMeta != nullptr) {
        outMeta->name     = res.presetName;
        outMeta->category = inferCategoryFromName(res.presetName);
        outMeta->author   = detectedAuthor;
        outMeta->tags.addIfNotAlreadyThere(detectedTag);
        outMeta->tags.addIfNotAlreadyThere("H2P Import");
    }

    migrateStateTree(outTree);
    res.success = true;
    res.extractedCount = 1;
    res.message = "Translated .h2p patch '" + res.presetName + "' (" + juce::String(mappedCount) + " mapped parameters)";
    return res;
}

PatchTranslator::TranslationResult PatchTranslator::importUheH2P(
    const juce::File& file,
    juce::AudioProcessorValueTreeState& apvts,
    PatchMetadata* outMeta)
{
    juce::ValueTree tree;
    auto res = importUheH2PToTree(file, apvts, tree, outMeta);
    if (res.success && tree.isValid())
        applyTreePreservingTheme(apvts, tree);
    return res;
}

PatchTranslator::TranslationResult PatchTranslator::importSysExBytesToTree(
    const uint8_t* data,
    size_t numBytes,
    const juce::String& fallbackName,
    const juce::String& formatLabel,
    const juce::AudioProcessorValueTreeState& apvts,
    juce::ValueTree& outTree,
    PatchMetadata* outMeta)
{
    TranslationResult res;
    res.sourceFormat = formatLabel;
    res.presetName = fallbackName;

    if (data == nullptr || numBytes < 6) {
        res.message = "SysEx payload too short to decode.";
        return res;
    }

    size_t start = 0;
    while (start < numBytes && data[start] != 0xF0)
        ++start;

    size_t end = numBytes;
    for (size_t i = start + 1; i < numBytes; ++i) {
        if (data[i] == 0xF7) {
            end = i;
            break;
        }
    }

    if (start >= end || (end - start) < 5) {
        res.message = "No valid F0..F7 SysEx frame found.";
        return res;
    }

    const uint8_t* payload = data + start + 1;
    const size_t payloadLen = end - start - 1;

    // Access Music Virus A/B/C/TI/TI2 (Manufacturer ID: 00 20 33, Product ID: 01)
    if (payloadLen >= 9 && payload[0] == 0x00 && payload[1] == 0x20 && payload[2] == 0x33 && payload[3] == 0x01) {
        return decodeVirusTISingleDumpToTree(payload, payloadLen, fallbackName, formatLabel, apvts, outTree, outMeta);
    }

    outTree = createDefaultStateTree(apvts);

    int targetBank = 0; // Default Virus TI
    int targetFilter = 0;
    juce::String synthFamily = "Hardware Synth";
    juce::String synthTag = "SysEx";

    if (payloadLen >= 3 && payload[0] == 0x00 && payload[1] == 0x20 && payload[2] == 0x33) {
        targetBank = 0;
        synthFamily = "Access Virus";
        synthTag = "Virus TI";
    } else if (payload[0] == 0x41) {
        targetBank = 1;
        synthFamily = "Roland";
        synthTag = "Jupiter-8";
    } else if (payload[0] == 0x01) {
        targetBank = 2;
        targetFilter = 3;
        synthFamily = "Sequential";
        synthTag = "Sequential";
    } else if (payload[0] == 0x10) {
        targetBank = 2;
        targetFilter = 2;
        synthFamily = "Oberheim";
        synthTag = "Oberheim";
    } else if (payloadLen >= 3 && payload[0] == 0x00 && payload[1] == 0x20 && payload[2] == 0x29) {
        targetBank = 3;
        targetFilter = 9;
        synthFamily = "Novation";
        synthTag = "Novation Peak";
    }

    setTreeParamPlain(apvts, outTree, "osc1Bank", static_cast<float>(targetBank));
    setTreeParamPlain(apvts, outTree, "filter1Model", static_cast<float>(targetFilter));

    // Scan for an embedded readable ASCII patch name (prefer alphanumeric runs)
    juce::String bestAscii;
    int bestScore = -1;
    juce::String currentRun;

    auto scoreCandidate = [](const juce::String& cand) -> int {
        const juce::String trimmed = cand.trim();
        const int len = trimmed.length();
        if (len < 4 || len > 24)
            return -1;
        int alphaNum = 0;
        for (int i = 0; i < len; ++i) {
            const auto ch = trimmed[i];
            if (juce::CharacterFunctions::isLetterOrDigit(ch))
                ++alphaNum;
        }
        if (alphaNum < 3)
            return -1;
        return alphaNum * 4 + len;
    };

    for (size_t i = 6; i < payloadLen; ++i) {
        const uint8_t b = payload[i];
        if (b >= 32 && b <= 126) {
            currentRun += static_cast<char>(b);
        } else {
            const int sc = scoreCandidate(currentRun);
            if (sc >= bestScore) {
                bestScore = sc;
                bestAscii = currentRun.trim();
            }
            currentRun.clear();
        }
    }
    if (scoreCandidate(currentRun) >= bestScore)
        bestAscii = currentRun.trim();

    if (bestAscii.isNotEmpty())
        res.presetName = bestAscii;

    auto byteNorm = [&](size_t offset, float fallback) noexcept -> float {
        if (offset >= payloadLen)
            return fallback;
        return static_cast<float>(payload[offset] & 0x7F) / 127.0f;
    };

    const size_t bodyOffset = (payload[0] == 0x00 && payloadLen > 6) ? 6 : 4;
    if (payloadLen > bodyOffset + 4) {
        setTreeParamNormalized(apvts, outTree, "wavePos",       byteNorm(bodyOffset + 0, 0.25f));
        setTreeParamNormalized(apvts, outTree, "unisonDetune",  byteNorm(bodyOffset + 1, 0.24f));
        setTreeParamNormalized(apvts, outTree, "osc2Mix",       byteNorm(bodyOffset + 2, 0.35f));
        setTreeParamNormalized(apvts, outTree, "subMix",        byteNorm(bodyOffset + 3, 0.22f));
        setTreeParamNormalized(apvts, outTree, "filter1Cutoff", byteNorm(bodyOffset + 4, 0.55f));
        setTreeParamNormalized(apvts, outTree, "filter1Res",    byteNorm(bodyOffset + 5, 0.24f) * 0.85f);
        setTreeParamNormalized(apvts, outTree, "filter1EnvAmt", byteNorm(bodyOffset + 6, 0.65f));
        setTreeParamNormalized(apvts, outTree, "filter1Drive",  byteNorm(bodyOffset + 7, 0.22f) * 0.75f);
        setTreeParamNormalized(apvts, outTree, "env1A",         byteNorm(bodyOffset + 8, 0.05f) * 0.45f);
        setTreeParamNormalized(apvts, outTree, "env1D",         byteNorm(bodyOffset + 9, 0.30f) * 0.60f);
        setTreeParamNormalized(apvts, outTree, "env1S",         byteNorm(bodyOffset + 10, 0.78f));
        setTreeParamNormalized(apvts, outTree, "env1R",         byteNorm(bodyOffset + 11, 0.32f) * 0.65f);

        setTreeParamNormalized(apvts, outTree, "phaserMix",     byteNorm(bodyOffset + 12, 0.0f) * 0.65f);
        setTreeParamNormalized(apvts, outTree, "chorusMix",     byteNorm(bodyOffset + 13, 0.32f) * 0.75f);
        setTreeParamNormalized(apvts, outTree, "delayMix",      byteNorm(bodyOffset + 14, 0.20f) * 0.65f);
        setTreeParamNormalized(apvts, outTree, "reverbMix",     byteNorm(bodyOffset + 15, 0.24f) * 0.70f);
        setTreeParamNormalized(apvts, outTree, "reverbDecay",   byteNorm(bodyOffset + 16, 0.35f));

        const float glueNorm = byteNorm(bodyOffset + 17, 0.35f);
        setTreeParamPlain(apvts, outTree, "glueThresh", -4.0f - glueNorm * 16.0f);

        const int w1 = static_cast<int>(std::round(byteNorm(bodyOffset + 18, 0.0f) * 15.0f));
        const int w2 = static_cast<int>(std::round(byteNorm(bodyOffset + 19, static_cast<float>(w1) / 15.0f) * 15.0f));
        const int w3 = static_cast<int>(std::round(byteNorm(bodyOffset + 20, static_cast<float>((w1 + 2) % 16) / 15.0f) * 15.0f));
        setTreeParamPlain(apvts, outTree, "osc1Wave", static_cast<float>(std::clamp(w1, 0, 15)));
        setTreeParamPlain(apvts, outTree, "osc2Wave", static_cast<float>(std::clamp(w2, 0, 15)));
        setTreeParamPlain(apvts, outTree, "osc3Wave", static_cast<float>(std::clamp(w3, 0, 15)));
    }

    if (outMeta != nullptr) {
        outMeta->name     = res.presetName;
        outMeta->category = inferCategoryFromName(res.presetName);
        outMeta->author   = synthFamily + " Import";
        outMeta->tags.addIfNotAlreadyThere(synthTag);
        outMeta->tags.addIfNotAlreadyThere("SysEx");
    }

    migrateStateTree(outTree);
    res.success = true;
    res.extractedCount = 1;
    res.message = "Imported " + synthFamily + " SysEx patch '" + res.presetName + "'";
    return res;
}

PatchTranslator::TranslationResult PatchTranslator::importSysExBytes(
    const uint8_t* data,
    size_t numBytes,
    const juce::String& fallbackName,
    const juce::String& formatLabel,
    juce::AudioProcessorValueTreeState& apvts,
    PatchMetadata* outMeta)
{
    juce::ValueTree tree;
    auto res = importSysExBytesToTree(data, numBytes, fallbackName, formatLabel, apvts, tree, outMeta);
    if (res.success && tree.isValid())
        applyTreePreservingTheme(apvts, tree);
    return res;
}

PatchTranslator::TranslationResult PatchTranslator::importSysExFile(
    const juce::File& file,
    juce::AudioProcessorValueTreeState& apvts)
{
    juce::MemoryBlock mb;
    if (!file.loadFileAsData(mb) || mb.getSize() == 0) {
        TranslationResult res;
        res.sourceFormat = "MIDI SysEx (.syx)";
        res.message = "Could not read SysEx bytes from " + file.getFileName();
        return res;
    }

    return importSysExBytes(static_cast<const uint8_t*>(mb.getData()),
                            mb.getSize(),
                            file.getFileNameWithoutExtension(),
                            "MIDI SysEx (.syx)",
                            apvts);
}

PatchTranslator::TranslationResult PatchTranslator::importMidiCCToTree(
    const juce::MidiFile& midiFile,
    const juce::String& fallbackName,
    const juce::AudioProcessorValueTreeState& apvts,
    juce::ValueTree& outTree)
{
    TranslationResult res;
    res.sourceFormat = "Standard MIDI (.mid)";
    res.presetName = fallbackName;

    outTree = createDefaultStateTree(apvts);
    int ccMapped = 0;
    for (int t = 0; t < midiFile.getNumTracks(); ++t) {
        if (const auto* track = midiFile.getTrack(t)) {
            for (int i = 0; i < track->getNumEvents(); ++i) {
                const auto& msg = track->getEventPointer(i)->message;
                if (!msg.isController())
                    continue;

                const float norm = static_cast<float>(msg.getControllerValue()) / 127.0f;
                switch (msg.getControllerNumber()) {
                    case 7:  setTreeParamNormalized(apvts, outTree, "masterGain", norm); ++ccMapped; break;
                    case 71: setTreeParamNormalized(apvts, outTree, "filter1Res", norm * 0.85f); ++ccMapped; break;
                    case 72: setTreeParamNormalized(apvts, outTree, "env1R", norm * 0.65f); ++ccMapped; break;
                    case 73: setTreeParamNormalized(apvts, outTree, "env1A", norm * 0.45f); ++ccMapped; break;
                    case 74: setTreeParamNormalized(apvts, outTree, "filter1Cutoff", norm); ++ccMapped; break;
                    case 91: setTreeParamNormalized(apvts, outTree, "reverbMix", norm); ++ccMapped; break;
                    case 93: setTreeParamNormalized(apvts, outTree, "chorusMix", norm); ++ccMapped; break;
                    case 94: setTreeParamNormalized(apvts, outTree, "delayMix", norm); ++ccMapped; break;
                    case 95: setTreeParamNormalized(apvts, outTree, "phaserMix", norm); ++ccMapped; break;
                    default: break;
                }
            }
        }
    }

    if (ccMapped > 0) {
        migrateStateTree(outTree);
        res.success = true;
        res.extractedCount = 1;
        res.message = "Imported MIDI CC snapshot '" + res.presetName + "' (" + juce::String(ccMapped) + " CCs)";
    } else {
        res.message = "No SysEx patch dump or synth CCs found in " + fallbackName;
    }
    return res;
}

PatchTranslator::TranslationResult PatchTranslator::importMidiFile(
    const juce::File& file,
    juce::AudioProcessorValueTreeState& apvts)
{
    TranslationResult res;
    res.sourceFormat = "Standard MIDI (.mid)";
    res.presetName = file.getFileNameWithoutExtension();

    juce::FileInputStream stream(file);
    if (!stream.openedOk()) {
        res.message = "Unable to open MIDI file " + file.getFileName();
        return res;
    }

    juce::MidiFile midiFile;
    if (!midiFile.readFrom(stream)) {
        res.message = "Invalid Standard MIDI File: " + file.getFileName();
        return res;
    }

    // Look for embedded SysEx patch dump messages
    for (int t = 0; t < midiFile.getNumTracks(); ++t) {
        if (const auto* track = midiFile.getTrack(t)) {
            for (int i = 0; i < track->getNumEvents(); ++i) {
                const auto& msg = track->getEventPointer(i)->message;
                if (msg.isSysEx() && msg.getSysExDataSize() >= 5) {
                    std::vector<uint8_t> framed;
                    framed.reserve(static_cast<size_t>(msg.getSysExDataSize()) + 2);
                    framed.push_back(0xF0);
                    const uint8_t* raw = msg.getSysExData();
                    framed.insert(framed.end(), raw, raw + msg.getSysExDataSize());
                    framed.push_back(0xF7);
                    return importSysExBytes(framed.data(), framed.size(), res.presetName, "MIDI SysEx (.mid)", apvts);
                }
            }
        }
    }

    juce::ValueTree ccTree;
    auto ccRes = importMidiCCToTree(midiFile, res.presetName, apvts, ccTree);
    if (ccRes.success && ccTree.isValid())
        applyTreePreservingTheme(apvts, ccTree);
    return ccRes;
}

juce::ValueTree PatchTranslator::ExtractedMultiPerformance::toMultiValueTree() const
{
    juce::ValueTree multiTree("HyperION16Multi");
    multiTree.setProperty("schemaVersion", 2, nullptr);
    multiTree.setProperty("name", name.isNotEmpty() ? name : "Imported Multi", nullptr);

    for (int i = 0; i < 16; ++i) {
        const auto& slot = parts[static_cast<size_t>(i)];
        juce::ValueTree partTree("HyperION16Part");
        partTree.setProperty("schemaVersion", 2, nullptr);
        partTree.setProperty("partIndex", i, nullptr);

        juce::ValueTree routing("Routing");
        routing.setProperty("name", slot.partName.isNotEmpty()
            ? slot.partName
            : ("Part " + juce::String(i + 1)), nullptr);
        routing.setProperty("enabled", slot.enabled, nullptr);
        routing.setProperty("muted", false, nullptr);
        routing.setProperty("solo", false, nullptr);
        routing.setProperty("midiChannel", std::clamp(slot.midiChannel, 1, 16), nullptr);
        routing.setProperty("lowKey", std::clamp(slot.lowKey, 0, 127), nullptr);
        routing.setProperty("highKey", std::clamp(slot.highKey, 0, 127), nullptr);
        routing.setProperty("lowVelocity", 0, nullptr);
        routing.setProperty("highVelocity", 127, nullptr);
        routing.setProperty("transpose", std::clamp(slot.transposeSemitones, -48, 48), nullptr);
        routing.setProperty("detuneCents", std::clamp(slot.detuneCents, -100.0f, 100.0f), nullptr);
        routing.setProperty("volume", std::clamp(slot.volume, 0.0f, 1.0f), nullptr);
        routing.setProperty("pan", std::clamp(slot.pan, -1.0f, 1.0f), nullptr);
        routing.setProperty("reverbSend", 0.0f, nullptr);
        routing.setProperty("vocoderSend", 0.0f, nullptr);
        routing.setProperty("outputBus", 0, nullptr);
        routing.setProperty("voiceCap", 16, nullptr);
        partTree.appendChild(routing, nullptr);

        if (slot.patchState.isValid())
            partTree.appendChild(slot.patchState.createCopy(), nullptr);

        multiTree.appendChild(partTree, nullptr);
    }

    return multiTree;
}

bool PatchTranslator::exportNativeH16M(const juce::File& file,
                                       const ExtractedMultiPerformance& multi)
{
    auto tree = multi.toMultiValueTree();
    auto xml = tree.createXml();
    if (xml == nullptr)
        return false;

    juce::File target = file;
    if (!target.hasFileExtension(".h16m"))
        target = target.withFileExtension(".h16m");
    if (!target.getParentDirectory().exists())
        target.getParentDirectory().createDirectory();

    return xml->writeTo(target);
}

PatchTranslator::TranslationResult PatchTranslator::decodeVirusTISingleDumpToTree(
    const uint8_t* payload,
    size_t payloadLen,
    const juce::String& fallbackName,
    const juce::String& formatLabel,
    const juce::AudioProcessorValueTreeState& apvts,
    juce::ValueTree& outTree,
    PatchMetadata* outMeta)
{
    TranslationResult res;
    res.sourceFormat = formatLabel;
    res.presetName   = fallbackName;

    // Payload (between F0 and F7):
    // [0..2] = 00 20 33 (Access Music), [3] = 01 (Virus), [4] = Device ID,
    // [5] = Cmd (0x10 = Single Dump), [6] = Bank, [7] = Slot,
    // [8..] = 256 bytes (Virus A/B/C: Page A+B) or 512 bytes (Virus TI/TI2: Page A..D)
    const uint8_t cmd = payload[5];
    if (cmd != 0x10) {
        res.message = "Skipped non-Single Access Virus SysEx frame (cmd 0x"
                    + juce::String::toHexString(static_cast<int>(cmd)) + ").";
        return res;
    }

    const size_t dataStart = 8;
    const size_t availData = (payloadLen > dataStart) ? (payloadLen - dataStart) : 0;
    const bool isTI = (availData >= 512);
    if (availData < 256) {
        res.message = "Access Virus Single Dump too short (" + juce::String(static_cast<int>(availData)) + " bytes).";
        return res;
    }

    const uint8_t* pageA = payload + dataStart;
    const uint8_t* pageB = payload + dataStart + 128;
    const uint8_t* pageC = isTI ? (payload + dataStart + 256) : nullptr;

    outTree = createDefaultStateTree(apvts);

    auto norm7   = [](uint8_t v) noexcept -> float { return static_cast<float>(v & 0x7F) / 127.0f; };
    auto bip7    = [](uint8_t v) noexcept -> float { return std::clamp((static_cast<float>(v & 0x7F) - 64.0f) / 63.0f, -1.0f, 1.0f); };
    auto signed7 = [](uint8_t v) noexcept -> int   { return static_cast<int>(v & 0x7F) - 64; };

    // 1. Patch Name (Page B bytes 112..121) & Category (B 123)
    juce::String patchName;
    for (int i = 0; i < 10; ++i) {
        const uint8_t ch = pageB[112 + i] & 0x7F;
        if (ch >= 32 && ch <= 126)
            patchName += static_cast<char>(ch);
    }
    patchName = patchName.trim();
    if (patchName.isNotEmpty())
        res.presetName = patchName;

    auto mapVirusCategory = [&](uint8_t catByte) -> juce::String {
        switch (catByte & 0x7F) {
            case 1:  return "Lead";
            case 2:  return "Bass";
            case 3:  return "Pad";
            case 4:  return "Pluck";
            case 5:  return "Pluck";
            case 6:  return "Bass";
            case 7:  return "Lead";
            case 8:  return "Arp / Seq";
            case 9:  return "FX / Atmos";
            case 10: return "FX / Atmos";
            case 11: return "FX / Atmos";
            case 12: return "Keys";
            case 13: return "Pad";
            case 14: return "Keys";
            case 15: return "Keys";
            case 16: return "Brass";
            case 17: return "Pad";
            default: return inferCategoryFromName(res.presetName);
        }
    };

    // 2. Oscillators & Mixer
    setTreeParamPlain(apvts, outTree, "osc1Bank", 0.0f); // Virus TI Bank

    const uint8_t osc1Shape = pageA[17] & 0x7F;
    const uint8_t osc1Wave  = pageA[19] & 0x7F;
    const int mappedWave1 = (osc1Shape < 48)
        ? std::clamp(static_cast<int>(osc1Wave) % 16, 0, 15)
        : ((osc1Shape > 90) ? 4 : 0);
    setTreeParamPlain(apvts, outTree, "osc1Wave", static_cast<float>(mappedWave1));
    setTreeParamNormalized(apvts, outTree, "wavePos", norm7(osc1Shape));

    const uint8_t osc2Shape = pageA[22] & 0x7F;
    const uint8_t osc2Wave  = pageA[24] & 0x7F;
    const int mappedWave2 = (osc2Shape < 48)
        ? std::clamp(static_cast<int>(osc2Wave) % 16, 0, 15)
        : ((osc2Shape > 90) ? 4 : 0);
    setTreeParamPlain(apvts, outTree, "osc2Wave", static_cast<float>(mappedWave2));
    setTreeParamPlain(apvts, outTree, "osc2Semi", static_cast<float>(std::clamp(signed7(pageA[25]), -48, 48)));
    setTreeParamPlain(apvts, outTree, "osc2Fine", std::clamp(norm7(pageA[26]) * 100.0f, -100.0f, 100.0f));

    const float oscBal = bip7(pageA[33]);
    setTreeParamPlain(apvts, outTree, "osc_balance", oscBal);
    setTreeParamNormalized(apvts, outTree, "osc2Mix", std::clamp((oscBal + 1.0f) * 0.5f, 0.0f, 1.0f));

    setTreeParamPlain(apvts, outTree, "osc_fm_mode", static_cast<float>(std::clamp(static_cast<int>(pageB[35] & 0x03), 0, 3)));
    setTreeParamNormalized(apvts, outTree, "osc_fm_amount", norm7(pageA[27]));

    setTreeParamNormalized(apvts, outTree, "subMix", norm7(pageA[34]));
    setTreeParamPlain(apvts, outTree, "subShape", (pageA[35] & 0x01) ? 1.0f : 2.0f);
    setTreeParamNormalized(apvts, outTree, "noiseLevel", norm7(pageA[37]));
    setTreeParamNormalized(apvts, outTree, "noiseColor", norm7(pageA[39]));
    setTreeParamNormalized(apvts, outTree, "ringModMix", norm7(pageA[38]));

    setTreeParamNormalized(apvts, outTree, "osc_phase_init", norm7(pageB[41]));
    setTreeParamNormalized(apvts, outTree, "osc_punch", norm7(pageB[47]));

    // Osc 3 (Page B: 71=Mode, 72=Vol, 73=Semi, 74=Fine)
    const int osc3ModeRaw = static_cast<int>(pageB[71] & 0x7F);
    const int mappedOsc3Mode = (osc3ModeRaw <= 5) ? osc3ModeRaw : 1;
    setTreeParamPlain(apvts, outTree, "osc3_mode", static_cast<float>(mappedOsc3Mode));
    setTreeParamNormalized(apvts, outTree, "osc3Mix", norm7(pageB[72]));
    setTreeParamPlain(apvts, outTree, "osc3Semi", static_cast<float>(std::clamp(signed7(pageB[73]), -48, 48)));
    setTreeParamPlain(apvts, outTree, "osc3Fine", std::clamp(bip7(pageB[74]) * 100.0f, -100.0f, 100.0f));

    // Unison (Page B: 97=Mode, 98=Detune, 99=Pan Spread)
    const int uniMode = static_cast<int>(pageB[97] & 0x7F);
    int mappedUniIdx = 0;
    if      (uniMode >= 8) mappedUniIdx = 4;
    else if (uniMode >= 6) mappedUniIdx = 3;
    else if (uniMode >= 4) mappedUniIdx = 2;
    else if (uniMode >= 1) mappedUniIdx = 1;
    setTreeParamPlain(apvts, outTree, "unisonVoices", static_cast<float>(mappedUniIdx));
    setTreeParamNormalized(apvts, outTree, "unisonDetune", norm7(pageB[98]));
    setTreeParamNormalized(apvts, outTree, "unisonSpread", norm7(pageB[99]));

    // TI HyperSaw & Wavetable extensions (Page C)
    if (isTI && pageC != nullptr) {
        const int tiOsc1Mode = static_cast<int>(pageC[9] & 0x7F);
        const bool isHyperSaw = (tiOsc1Mode == 1);
        setTreeParamPlain(apvts, outTree, "hypersaw_enable", isHyperSaw ? 1.0f : 0.0f);
        if (isHyperSaw) {
            const int density = std::clamp(1 + static_cast<int>(std::round(norm7(osc1Shape) * 8.0f)), 1, 9);
            setTreeParamPlain(apvts, outTree, "hypersaw_density", static_cast<float>(density));
            setTreeParamNormalized(apvts, outTree, "hypersaw_detune", norm7(pageA[18]));
        }
        setTreeParamNormalized(apvts, outTree, "wt_interpolation", norm7(pageC[12]));
        setTreeParamPlain(apvts, outTree, "wt_formant_shift", bip7(pageC[13]));
    }

    // 3. Dual Filters & Saturation
    setTreeParamNormalized(apvts, outTree, "filter1Cutoff", norm7(pageA[40]));
    setTreeParamNormalized(apvts, outTree, "filter1Res",    norm7(pageA[42]) * 0.92f);
    setTreeParamPlain(apvts, outTree, "filter1EnvAmt",      bip7(pageA[44]));

    const float f2CutNorm = std::clamp(norm7(pageA[40]) + bip7(pageA[41]) * 0.5f, 0.0f, 1.0f);
    setTreeParamNormalized(apvts, outTree, "filter2Cutoff", f2CutNorm);
    setTreeParamNormalized(apvts, outTree, "filter2Res",    norm7(pageA[43]) * 0.92f);
    setTreeParamPlain(apvts, outTree, "f2EnvAmt",           bip7(pageA[45]));

    setTreeParamPlain(apvts, outTree, "keyTrack", std::clamp(bip7(pageA[46]), -1.0f, 1.0f));
    setTreeParamPlain(apvts, outTree, "flt_key_base_note", static_cast<float>(pageB[36] & 0x7F));

    const int f1Mode = static_cast<int>(pageA[51] & 0x03);
    const int f1Model = (f1Mode == 3) ? 8 : ((f1Mode == 2) ? 7 : 6);
    setTreeParamPlain(apvts, outTree, "filter1Model", static_cast<float>(f1Model));

    const int f2ModeRaw = static_cast<int>(pageA[52] & 0x03);
    const int f2Model = (f2ModeRaw == 0) ? 0 : (f2ModeRaw == 1) ? 2 : (f2ModeRaw == 2) ? 1 : 7;
    setTreeParamPlain(apvts, outTree, "filter2Mode", static_cast<float>(f2Model));

    const int fRouteRaw = static_cast<int>(pageA[53] & 0x03);
    const int fRoute = (fRouteRaw <= 1) ? 0 : (fRouteRaw == 2) ? 1 : 2;
    setTreeParamPlain(apvts, outTree, "filterRouting", static_cast<float>(fRoute));

    const int satCurve = static_cast<int>(pageA[49] & 0x7F);
    setTreeParamNormalized(apvts, outTree, "filter1Drive", satCurve > 0 ? std::clamp(static_cast<float>(satCurve) * 0.14f, 0.15f, 0.90f) : 0.0f);
    if (satCurve >= 5) {
        setTreeParamPlain(apvts, outTree, "sat_lofi_mode", static_cast<float>(std::clamp(satCurve - 4, 1, 6)));
        setTreeParamNormalized(apvts, outTree, "sat_lofi_amount", 0.35f);
    }

    // 4. Envelopes (Filter Env = A54..58 -> env2, Amp Env = A59..63 -> env1)
    setTreeParamNormalized(apvts, outTree, "env2A", norm7(pageA[54]));
    setTreeParamNormalized(apvts, outTree, "env2D", norm7(pageA[55]));
    setTreeParamNormalized(apvts, outTree, "env2S", norm7(pageA[56]));
    setTreeParamPlain(apvts, outTree, "flt_sustain_slope", bip7(pageA[57]));
    setTreeParamNormalized(apvts, outTree, "env2R", norm7(pageA[58]));

    setTreeParamNormalized(apvts, outTree, "env1A", norm7(pageA[59]));
    setTreeParamNormalized(apvts, outTree, "env1D", norm7(pageA[60]));
    setTreeParamNormalized(apvts, outTree, "env1S", norm7(pageA[61]));
    setTreeParamPlain(apvts, outTree, "amp_sustain_slope", bip7(pageA[62]));
    setTreeParamNormalized(apvts, outTree, "env1R", norm7(pageA[63]));

    // 5. LFO 1-3
    auto mapVirusLfoWave = [](uint8_t w) noexcept -> float {
        switch (w & 0x07) {
            case 0: return 0.0f;
            case 1: return 1.0f;
            case 2: return 2.0f;
            case 3: return 4.0f;
            case 4: return 5.0f;
            case 5: return 6.0f;
            default: return 0.0f;
        }
    };
    setTreeParamNormalized(apvts, outTree, "lfo1Rate", norm7(pageA[67]));
    setTreeParamPlain(apvts, outTree, "lfo1Wave",      mapVirusLfoWave(pageA[68]));
    setTreeParamPlain(apvts, outTree, "lfo1_mode",     static_cast<float>(std::clamp(static_cast<int>(pageA[70] & 0x03), 0, 2)));
    setTreeParamPlain(apvts, outTree, "lfo1_contour",  bip7(pageA[72]));
    setTreeParamNormalized(apvts, outTree, "lfo1_keyfollow", norm7(pageA[73]));
    setTreeParamPlain(apvts, outTree, "lfo1Sync",      (pageB[18] & 0x7F) > 0 ? 1.0f : 0.0f);

    setTreeParamNormalized(apvts, outTree, "lfo2Rate", norm7(pageA[79]));
    setTreeParamPlain(apvts, outTree, "lfo2Wave",      mapVirusLfoWave(pageA[80]));
    setTreeParamPlain(apvts, outTree, "lfo2_mode",     static_cast<float>(std::clamp(static_cast<int>(pageA[82] & 0x03), 0, 2)));
    setTreeParamPlain(apvts, outTree, "lfo2_contour",  bip7(pageA[84]));
    setTreeParamNormalized(apvts, outTree, "lfo2_keyfollow", norm7(pageA[85]));
    setTreeParamPlain(apvts, outTree, "lfo2Sync",      (pageB[19] & 0x7F) > 0 ? 1.0f : 0.0f);

    // LFO 3 (Virus Page B offsets 7..13, 21)
    const uint8_t lfo3RateRaw = pageB[7]  & 0x7F;
    const uint8_t lfo3WaveRaw = pageB[8]  & 0x7F;
    const uint8_t lfo3DestRaw = pageB[11] & 0x7F;
    const uint8_t lfo3AmtRaw  = pageB[12] & 0x7F;
    const uint8_t lfo3ClkRaw  = pageB[21] & 0x7F;
    setTreeParamNormalized(apvts, outTree, "lfo3Rate", norm7(lfo3RateRaw));
    setTreeParamPlain(apvts, outTree, "lfo3Wave",      mapVirusLfoWave(lfo3WaveRaw));
    setTreeParamPlain(apvts, outTree, "lfo3Sync",      lfo3ClkRaw > 0 ? 1.0f : 0.0f);

    // 6. FX Section
    setTreeParamNormalized(apvts, outTree, "chorusMix",   norm7(pageA[105]));
    setTreeParamNormalized(apvts, outTree, "chorusRate",  norm7(pageA[106]));
    setTreeParamNormalized(apvts, outTree, "chorusDepth", norm7(pageA[107]));

    setTreeParamNormalized(apvts, outTree, "phaserMix",      norm7(pageB[61]));
    setTreeParamNormalized(apvts, outTree, "phaserRate",     norm7(pageB[62]));
    setTreeParamNormalized(apvts, outTree, "phaserDepth",    norm7(pageB[63]));
    setTreeParamPlain(apvts, outTree, "phaserFeedback",      bip7(pageB[65]) * 0.9f);

    const int dlyRevMode = static_cast<int>(pageA[112] & 0x7F);
    const float fxSend   = norm7(pageA[113]);
    if (dlyRevMode == 1 || dlyRevMode >= 5) {
        setTreeParamNormalized(apvts, outTree, "delayMix",      fxSend);
        setTreeParamNormalized(apvts, outTree, "delayTime",     norm7(pageA[114]));
        setTreeParamNormalized(apvts, outTree, "delayFeedback", norm7(pageA[115]) * 0.90f);
        if (dlyRevMode >= 5)
            setTreeParamPlain(apvts, outTree, "fx_delay_tape_mode", 1.0f);
        setTreeParamNormalized(apvts, outTree, "reverbMix", 0.0f);
    } else if (dlyRevMode >= 2 && dlyRevMode <= 4) {
        setTreeParamNormalized(apvts, outTree, "reverbMix",   fxSend);
        setTreeParamNormalized(apvts, outTree, "reverbDecay", norm7(pageA[115]));
        setTreeParamNormalized(apvts, outTree, "reverbDamp",  norm7(pageA[118]));
        setTreeParamNormalized(apvts, outTree, "delayMix",    0.0f);
    } else {
        setTreeParamNormalized(apvts, outTree, "delayMix",  0.0f);
        setTreeParamNormalized(apvts, outTree, "reverbMix", 0.0f);
    }

    setTreeParamNormalized(apvts, outTree, "masterGain", std::clamp(norm7(pageA[91]) * 0.85f, 0.15f, 0.90f));

    // Clear all 32 mod matrix slots so default Animate slots never bleed into Virus patches
    for (int s = 1; s <= 32; ++s) {
        setTreeParamPlain(apvts, outTree, "mod" + juce::String(s) + "Src", 0.0f);
        setTreeParamPlain(apvts, outTree, "mod" + juce::String(s) + "Dst", 0.0f);
        setTreeParamPlain(apvts, outTree, "mod" + juce::String(s) + "Amt", 0.0f);
    }

    int nextModSlot = 1;
    auto pushModRouting = [&](int src, int dst, float amt) {
        if (nextModSlot > 32 || src <= 0 || dst <= 0 || std::abs(amt) <= 0.01f)
            return;
        const juce::String prefix = "mod" + juce::String(nextModSlot++);
        setTreeParamPlain(apvts, outTree, prefix + "Src", static_cast<float>(src));
        setTreeParamPlain(apvts, outTree, prefix + "Dst", static_cast<float>(dst));
        setTreeParamPlain(apvts, outTree, prefix + "Amt", std::clamp(amt, -1.0f, 1.0f));
    };

    auto mapVirusModSrc = [](uint8_t s) noexcept -> int {
        switch (s & 0x7F) {
            case 1:  return 8;  // Mod Wheel (CC1)
            case 2:  return 9;  // Channel Pressure / Aftertouch
            case 3:  return 8;  // Breath -> Mod Wheel
            case 4:  return 8;  // Foot -> Mod Wheel
            case 12: return 7;  // Velocity On
            case 13: return 10; // Keyfollow
            case 14: return 4;  // LFO 1
            case 15: return 5;  // LFO 2
            case 16: return 6;  // LFO 3
            case 17: return 2;  // Filter Env (Env 2)
            case 18: return 1;  // Amp Env (Env 1)
            case 19: return 3;  // Env 3 (TI)
            case 20: return 13; // Env 4 (TI) -> Env4Mod
            default: return 0;
        }
    };
    auto mapVirusModDst = [](uint8_t d) noexcept -> int {
        switch (d & 0x7F) {
            case 1:  return 1;  // Osc 1 Pitch
            case 2:  return 2;  // Osc 1 Wave / Shape
            case 3:  return 2;  // Osc 1 PW -> Wave Pos
            case 4:  return 3;  // Osc 2 Pitch
            case 5:  return 2;  // Osc 2 Wave / Shape
            case 7:  return 4;  // Osc 3 Pitch
            case 10: return 6;  // Osc Balance / Osc 2 Mix
            case 11: return 8;  // Sub Osc Vol
            case 12: return 7;  // Osc 3 Vol
            case 14: return 9;  // Filter 1 Cutoff
            case 15: return 10; // Filter 1 Res
            case 16: return 13; // Filter 2 Cutoff
            case 17: return 14; // Filter 2 Res
            case 18: return 11; // Filter 1 Drive / Saturation
            case 20: return 15; // Panorama / Voice Spread
            case 21: return 22; // Patch Volume / Master Gain
            case 24: return 16; // LFO 1 Rate
            case 26: return 17; // LFO 2 Rate
            case 29: return 18; // Chorus Mix
            case 30: return 19; // Delay Mix
            case 31: return 21; // Reverb Mix
            case 32: return 20; // Phaser Mix
            case 36: return 5;  // Unison Detune
            default: return 0;
        }
    };

    // -------------------------------------------------------------------------
    // 6a. Full Virus Mod Matrix: Assign 1 (1 dst), Assign 2 (2 dsts),
    //     Assign 3 (3 dsts), Assign 4-6 (1 dst each) = 9 Matrix Routings
    // -------------------------------------------------------------------------
    // Mod Matrix Assign 1-3 (Virus Page B offsets 64..78)
    const uint8_t assign1Src  = pageB[64] & 0x7F;
    const uint8_t assign1Dst  = pageB[65] & 0x7F;
    const uint8_t assign1Amt  = pageB[66] & 0x7F;
    pushModRouting(mapVirusModSrc(assign1Src), mapVirusModDst(assign1Dst), bip7(assign1Amt));

    const uint8_t assign2Src  = pageB[67] & 0x7F;
    const uint8_t assign2Dst1 = pageB[68] & 0x7F;
    const uint8_t assign2Amt1 = pageB[69] & 0x7F;
    const uint8_t assign2Dst2 = pageB[70] & 0x7F;
    const uint8_t assign2Amt2 = pageB[71] & 0x7F;
    const int src2 = mapVirusModSrc(assign2Src);
    pushModRouting(src2, mapVirusModDst(assign2Dst1), bip7(assign2Amt1));
    pushModRouting(src2, mapVirusModDst(assign2Dst2), bip7(assign2Amt2));

    const uint8_t assign3Src  = pageB[72] & 0x7F;
    const uint8_t assign3Dst1 = pageB[73] & 0x7F;
    const uint8_t assign3Amt1 = pageB[74] & 0x7F;
    const uint8_t assign3Dst2 = pageB[75] & 0x7F;
    const uint8_t assign3Amt2 = pageB[76] & 0x7F;
    const uint8_t assign3Dst3 = pageB[77] & 0x7F;
    const uint8_t assign3Amt3 = pageB[78] & 0x7F;
    const int src3 = mapVirusModSrc(assign3Src);
    pushModRouting(src3, mapVirusModDst(assign3Dst1), bip7(assign3Amt1));
    pushModRouting(src3, mapVirusModDst(assign3Dst2), bip7(assign3Amt2));
    pushModRouting(src3, mapVirusModDst(assign3Dst3), bip7(assign3Amt3));

    // Assign 4, 5, 6 (Virus C / TI / TI2): Page B bytes 101..109
    pushModRouting(mapVirusModSrc(pageB[101]), mapVirusModDst(pageB[102]), bip7(pageB[103]));
    pushModRouting(mapVirusModSrc(pageB[104]), mapVirusModDst(pageB[105]), bip7(pageB[106]));
    pushModRouting(mapVirusModSrc(pageB[107]), mapVirusModDst(pageB[108]), bip7(pageB[109]));

    // -------------------------------------------------------------------------
    // 6b. Hardwired LFO 1 & LFO 2 Destinations (Page A: 74..78, 86..90) + LFO 3
    // -------------------------------------------------------------------------
    // LFO 1 (src = 4): Osc1 Pitch, Osc2 Pitch, PW/WavePos, Reso 1+2, Filter Drive
    pushModRouting(4,  1, bip7(pageA[74]));
    pushModRouting(4,  3, bip7(pageA[75]));
    pushModRouting(4,  2, bip7(pageA[76]));
    pushModRouting(4, 10, bip7(pageA[77]));
    pushModRouting(4, 11, bip7(pageA[78]));

    // LFO 2 (src = 5): Osc Shape/WavePos, Filter 1 Cutoff, Filter 2 Cutoff, Pan/Spread
    pushModRouting(5,  2, bip7(pageA[86]));
    pushModRouting(5,  9, bip7(pageA[88]));
    pushModRouting(5, 13, bip7(pageA[89]));
    pushModRouting(5, 15, bip7(pageA[90]));

    // LFO 3 (src = 6): Assignable Destination (B[11]) & Amount (B[12])
    pushModRouting(6, mapVirusModDst(lfo3DestRaw), bip7(lfo3AmtRaw));

    // -------------------------------------------------------------------------
    // 7. Full Virus TI2 Parity: Portamento, Key Mode, Sync, Pitch, LFO Clocks,
    //    3-Band EQ, Character/Analog Boost, Env 3 & 4, Arp, Soft Knobs, FX
    // -------------------------------------------------------------------------
    // Portamento (A5), Key/Mono Mode (A94), Osc Sync (A29), Pitch Bend Up/Down (A97/98), Osc1 Semi/Fine (A20/21)
    setTreeParamNormalized(apvts, outTree, "portamentoTime", norm7(pageA[5]));
    setTreeParamPlain(apvts, outTree, "monoMode", static_cast<float>(std::clamp(static_cast<int>(pageA[94] & 0x07), 0, 4)));
    setTreeParamPlain(apvts, outTree, "oscSync", (pageA[29] & 0x01) ? 1.0f : 0.0f);
    setTreeParamPlain(apvts, outTree, "osc1Semi", static_cast<float>(std::clamp(signed7(pageA[20]), -48, 48)));
    setTreeParamPlain(apvts, outTree, "osc1Fine", std::clamp(bip7(pageA[21]) * 100.0f, -100.0f, 100.0f));
    setTreeParamPlain(apvts, outTree, "pitchBendUp",   static_cast<float>(std::clamp(static_cast<int>(pageA[97] & 0x1F), 0, 24)));
    setTreeParamPlain(apvts, outTree, "pitchBendDown", static_cast<float>(std::clamp(static_cast<int>(pageA[98] & 0x1F), 0, 24)));

    // LFO 1-3 Clock Divisions (B18, B19, B21) & Retrig (A71, A83)
    auto mapVirusClockDiv = [](uint8_t c) noexcept -> float {
        const int v = static_cast<int>(c & 0x7F);
        if (v <= 0) return 7.0f; // 1/4 default
        return static_cast<float>(std::clamp(v - 1, 0, 13));
    };
    setTreeParamPlain(apvts, outTree, "lfo1Div", mapVirusClockDiv(pageB[18]));
    setTreeParamPlain(apvts, outTree, "lfo2Div", mapVirusClockDiv(pageB[19]));
    setTreeParamPlain(apvts, outTree, "lfo3Div", mapVirusClockDiv(pageB[21]));
    setTreeParamPlain(apvts, outTree, "lfo1Retrig", (pageA[71] & 0x7F) > 0 ? 1.0f : 0.0f);
    setTreeParamPlain(apvts, outTree, "lfo2Retrig", (pageA[83] & 0x7F) > 0 ? 1.0f : 0.0f);

    // 3-Band EQ (Page B: 84=LowGain, 85=LowFreq, 86=MidGain, 87=MidFreq, 88=MidQ, 89=HighGain, 90=HighFreq)
    setTreeParamPlain(apvts, outTree, "eqLowGain",  bip7(pageB[84]) * 16.0f);
    setTreeParamNormalized(apvts, outTree, "eqLowFreq",  norm7(pageB[85]));
    setTreeParamPlain(apvts, outTree, "eqMidGain",  bip7(pageB[86]) * 16.0f);
    setTreeParamNormalized(apvts, outTree, "eqMidFreq",  norm7(pageB[87]));
    setTreeParamNormalized(apvts, outTree, "eqMidQ",     norm7(pageB[88]));
    setTreeParamPlain(apvts, outTree, "eqHighGain", bip7(pageB[89]) * 16.0f);
    setTreeParamNormalized(apvts, outTree, "eqHighFreq", norm7(pageB[90]));

    // Character / Analog Boost (Page B: 54=Intensity, 55=Tune)
    setTreeParamNormalized(apvts, outTree, "analogBoost",     norm7(pageB[54]));
    setTreeParamNormalized(apvts, outTree, "analogBoostTune", norm7(pageB[55]));
    setTreeParamPlain(apvts, outTree, "characterMode", (pageB[54] & 0x7F) > 0 ? 1.0f : 0.0f);

    // Arpeggiator (Page B: 16=Mode, 17=Pattern, 20=Clock, 22=Octaves, 23=NoteLength, 24=Swing, 25=Hold)
    setTreeParamPlain(apvts, outTree, "arpMode",       static_cast<float>(std::clamp(static_cast<int>(pageB[16] & 0x07), 0, 6)));
    setTreeParamPlain(apvts, outTree, "arpRate",       static_cast<float>(std::clamp(static_cast<int>(pageB[20] & 0x07), 0, 7)));
    setTreeParamPlain(apvts, outTree, "arpOctaves",    static_cast<float>(std::clamp(1 + static_cast<int>(pageB[22] & 0x03), 1, 4)));
    setTreeParamNormalized(apvts, outTree, "arpNoteLength", norm7(pageB[23]));
    setTreeParamNormalized(apvts, outTree, "arpSwing",      norm7(pageB[24]));
    setTreeParamPlain(apvts, outTree, "arpHold",       (pageB[25] & 0x01) ? 1.0f : 0.0f);

    // Soft Knobs 1-3 Assignments (Page B: 30, 31, 32)
    setTreeParamPlain(apvts, outTree, "softKnob1Func", static_cast<float>(pageB[30] & 0x7F));
    setTreeParamPlain(apvts, outTree, "softKnob2Func", static_cast<float>(pageB[31] & 0x7F));
    setTreeParamPlain(apvts, outTree, "softKnob3Func", static_cast<float>(pageB[32] & 0x7F));

    // FX Extras: Distortion Type/Intensity (A49/B56), Reverb Type (A116), Delay Clock (B20)
    setTreeParamPlain(apvts, outTree, "distortionType", static_cast<float>(std::clamp(satCurve, 0, 9)));
    setTreeParamNormalized(apvts, outTree, "distortionIntensity", norm7(pageB[56]));
    setTreeParamPlain(apvts, outTree, "reverbType", static_cast<float>(std::clamp(static_cast<int>(pageA[116] & 0x03), 0, 3)));
    setTreeParamPlain(apvts, outTree, "delayClockDiv", static_cast<float>(std::clamp(static_cast<int>(pageB[116] & 0x0F), 0, 8)));

    // Virus TI2 Page C Extended Envelopes (Env 3 & Env 4)
    if (isTI && pageC != nullptr) {
        setTreeParamNormalized(apvts, outTree, "env3A", norm7(pageC[74]));
        setTreeParamNormalized(apvts, outTree, "env3D", norm7(pageC[75]));
        setTreeParamNormalized(apvts, outTree, "env3S", norm7(pageC[76]));
        setTreeParamNormalized(apvts, outTree, "env3R", norm7(pageC[78]));

        setTreeParamNormalized(apvts, outTree, "env4A", norm7(pageC[80]));
        setTreeParamNormalized(apvts, outTree, "env4D", norm7(pageC[81]));
        setTreeParamNormalized(apvts, outTree, "env4S", norm7(pageC[82]));
        setTreeParamNormalized(apvts, outTree, "env4R", norm7(pageC[84]));
    }

    migrateStateTree(outTree);

    if (outMeta != nullptr) {
        outMeta->name     = res.presetName;
        outMeta->category = mapVirusCategory(pageB[123]);
        outMeta->author   = isTI ? "Access Virus TI2" : "Access Virus";
        outMeta->tags.addIfNotAlreadyThere(isTI ? "Virus TI2" : "Virus C");
        outMeta->tags.addIfNotAlreadyThere("SysEx");
    }

    res.success = true;
    res.extractedCount = 1;
    res.message = juce::String("Decoded Access Virus ") + (isTI ? "TI/TI2" : "A/B/C")
                + " Single Dump '" + res.presetName + "'";
    return res;
}

bool PatchTranslator::decodeVirusTIMultiDump(
    const uint8_t* payload,
    size_t payloadLen,
    const juce::String& fallbackName,
    const juce::String& formatLabel,
    ExtractedMultiPerformance& outMulti)
{
    // Access Virus Multi Dump:
    // [0..2] = 00 20 33, [3] = 01, [4] = dev, [5] = 0x11 (Multi Dump),
    // [6] = bank, [7] = slot, [8..263] = 256-byte Multi Parameter Block
    if (payload == nullptr || payloadLen < 264)
        return false;
    if (payload[0] != 0x00 || payload[1] != 0x20 || payload[2] != 0x33 || payload[3] != 0x01 || payload[5] != 0x11)
        return false;

    const uint8_t* m = payload + 8;

    juce::String multiName;
    for (int i = 0; i < 10; ++i) {
        const uint8_t ch = m[4 + i] & 0x7F;
        if (ch >= 32 && ch <= 126)
            multiName += static_cast<char>(ch);
    }
    multiName = multiName.trim();
    outMulti.name = multiName.isNotEmpty() ? multiName : fallbackName;
    outMulti.sourceFormat = formatLabel;

    for (int p = 0; p < 16; ++p) {
        auto& slot = outMulti.parts[static_cast<size_t>(p)];
        slot.partIndex          = p;
        slot.bankNumber         = static_cast<int>(m[32 + p] & 0x7F);
        slot.programNumber      = static_cast<int>(m[48 + p] & 0x7F);
        slot.midiChannel        = std::clamp(static_cast<int>(m[64 + p] & 0x0F) + 1, 1, 16);
        slot.lowKey             = static_cast<int>(m[80 + p] & 0x7F);
        slot.highKey            = static_cast<int>(m[96 + p] & 0x7F);
        if (slot.highKey < slot.lowKey)
            slot.highKey = 127;
        slot.transposeSemitones = std::clamp(static_cast<int>(m[112 + p] & 0x7F) - 64, -48, 48);
        slot.detuneCents        = std::clamp((static_cast<float>(m[128 + p] & 0x7F) - 64.0f) * (50.0f / 63.0f), -50.0f, 50.0f);
        slot.volume             = static_cast<float>(m[144 + p] & 0x7F) / 127.0f;
        slot.pan                = std::clamp((static_cast<float>(m[176 + p] & 0x7F) - 64.0f) / 63.0f, -1.0f, 1.0f);
        slot.enabled            = (m[192 + p] & 0x01) != 0;
        slot.partName           = "Part " + juce::String(p + 1)
                                + " (B" + juce::String(slot.bankNumber)
                                + ":P" + juce::String(slot.programNumber + 1) + ")";
    }

    return true;
}

PatchTranslator::TranslationResult PatchTranslator::extractMultiPerformancesFromFile(
    const juce::File& file,
    const juce::AudioProcessorValueTreeState& apvts,
    std::vector<ExtractedMultiPerformance>& outMultis)
{
    outMultis.clear();
    TranslationResult res;

    if (!file.existsAsFile()) {
        res.message = "File does not exist: " + file.getFullPathName();
        return res;
    }

    const juce::String ext = file.getFileExtension().toLowerCase();
    const juce::String baseName = file.getFileNameWithoutExtension();

    // Native HyperION16 .h16m Multi Performance
    if (ext == ".h16m") {
        auto xml = juce::XmlDocument::parse(file);
        if (xml == nullptr || !xml->hasTagName("HyperION16Multi")) {
            res.message = "Invalid .h16m Multi Performance file: " + file.getFileName();
            return res;
        }
        auto tree = juce::ValueTree::fromXml(*xml);
        ExtractedMultiPerformance mp;
        mp.name = tree.getProperty("name", baseName).toString();
        mp.sourceFormat = "HyperION16 Multi (.h16m)";
        for (int i = 0; i < tree.getNumChildren(); ++i) {
            auto partTree = tree.getChild(i);
            if (!partTree.hasType("HyperION16Part")) continue;
            const int idx = std::clamp(static_cast<int>(partTree.getProperty("partIndex", i)), 0, 15);
            auto& slot = mp.parts[static_cast<size_t>(idx)];
            slot.partIndex = idx;
            if (auto r = partTree.getChildWithName("Routing"); r.isValid()) {
                slot.partName           = r.getProperty("name", "").toString();
                slot.enabled            = static_cast<bool>(r.getProperty("enabled", false));
                slot.midiChannel        = static_cast<int>(r.getProperty("midiChannel", idx + 1));
                slot.lowKey             = static_cast<int>(r.getProperty("lowKey", 0));
                slot.highKey            = static_cast<int>(r.getProperty("highKey", 127));
                slot.transposeSemitones = static_cast<int>(r.getProperty("transpose", 0));
                slot.detuneCents        = static_cast<float>(r.getProperty("detuneCents", 0.0f));
                slot.volume             = static_cast<float>(r.getProperty("volume", 0.85f));
                slot.pan                = static_cast<float>(r.getProperty("pan", 0.0f));
            }
            if (auto ps = partTree.getChildWithName(apvts.state.getType()); ps.isValid())
                slot.patchState = ps.createCopy();
        }
        outMultis.push_back(std::move(mp));
        res.success = true;
        res.extractedCount = 1;
        res.presetName = outMultis.front().name;
        res.sourceFormat = "HyperION16 Multi (.h16m)";
        res.message = "Loaded Multi Performance '" + res.presetName + "'";
        return res;
    }

    // Collect SysEx frames from .syx or .mid
    std::vector<std::vector<uint8_t>> frames;
    if (ext == ".syx") {
        juce::MemoryBlock mb;
        if (!file.loadFileAsData(mb) || mb.getSize() == 0) {
            res.message = "Could not read SysEx bytes from " + file.getFileName();
            return res;
        }
        extractAllSysExFrames(static_cast<const uint8_t*>(mb.getData()), mb.getSize(), frames);
    } else if (ext == ".mid" || ext == ".midi") {
        juce::FileInputStream stream(file);
        juce::MidiFile midiFile;
        if (!stream.openedOk() || !midiFile.readFrom(stream)) {
            res.message = "Invalid Standard MIDI File: " + file.getFileName();
            return res;
        }
        for (int t = 0; t < midiFile.getNumTracks(); ++t) {
            if (const auto* track = midiFile.getTrack(t)) {
                for (int i = 0; i < track->getNumEvents(); ++i) {
                    const auto& msg = track->getEventPointer(i)->message;
                    if (msg.isSysEx() && msg.getSysExDataSize() >= 5) {
                        std::vector<uint8_t> framed;
                        framed.reserve(static_cast<size_t>(msg.getSysExDataSize()) + 2);
                        framed.push_back(0xF0);
                        const uint8_t* raw = msg.getSysExData();
                        framed.insert(framed.end(), raw, raw + msg.getSysExDataSize());
                        framed.push_back(0xF7);
                        frames.push_back(std::move(framed));
                    }
                }
            }
        }
    } else {
        res.message = "Unsupported Multi file extension '" + ext + "'. Supported: .h16m, .syx, .mid";
        return res;
    }

    const juce::String fmtLabel = (ext == ".syx") ? "Virus TI Multi (.syx)" : "Virus TI Multi (.mid)";

    for (size_t i = 0; i < frames.size(); ++i) {
        const auto& f = frames[i];
        if (f.size() < 11) continue;
        const uint8_t* payload = f.data() + 1;
        const size_t payloadLen = f.size() - 2;

        if (payload[0] == 0x00 && payload[1] == 0x20 && payload[2] == 0x33 && payload[3] == 0x01) {
            const uint8_t cmd = payload[5];
            if (cmd == 0x11) {
                ExtractedMultiPerformance mp;
                const juce::String fallback = baseName + " Multi " + juce::String(static_cast<int>(outMultis.size()) + 1);
                if (decodeVirusTIMultiDump(payload, payloadLen, fallback, fmtLabel, mp))
                    outMultis.push_back(std::move(mp));
            } else if (cmd == 0x10 && !outMultis.empty()) {
                // Attach Edit-Buffer Single Dumps (bank 0x00, slot 0..15) directly into the most recent Multi
                const uint8_t bank = payload[6];
                const uint8_t slot = payload[7];
                if (bank == 0x00 && slot < 16) {
                    juce::ValueTree partTree;
                    PatchMetadata partMeta;
                    auto tr = decodeVirusTISingleDumpToTree(payload, payloadLen,
                                                            "Part " + juce::String(slot + 1),
                                                            fmtLabel, apvts, partTree, &partMeta);
                    if (tr.success && partTree.isValid()) {
                        auto& targetSlot = outMultis.back().parts[static_cast<size_t>(slot)];
                        targetSlot.patchState = std::move(partTree);
                        if (partMeta.name.isNotEmpty())
                            targetSlot.partName = partMeta.name;
                    }
                }
            }
        }
    }

    if (!outMultis.empty()) {
        res.success = true;
        res.extractedCount = static_cast<int>(outMultis.size());
        res.presetName = outMultis.front().name;
        res.sourceFormat = fmtLabel;
        res.message = "Extracted " + juce::String(res.extractedCount)
                    + " Multi Performance(s) from " + file.getFileName();
    } else {
        res.message = "No Access Virus Multi Dumps (cmd 0x11) found in " + file.getFileName();
    }
    return res;
}

} // namespace Redtails::Synth
