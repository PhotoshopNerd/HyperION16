#include "PatchTranslator.h"
#include "FactoryPresetBank.h"
#include <algorithm>
#include <cmath>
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

} // namespace Redtails::Synth
