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

juce::String PatchTranslator::sanitizeFileName(const juce::String& rawName)
{
    juce::String clean = rawName.trim();
    if (clean.isEmpty())
        clean = "Translated_Patch";

    clean = clean.retainCharacters("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 _-()");
    clean = clean.trim();
    return clean.isEmpty() ? juce::String("Translated_Patch") : clean;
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

bool PatchTranslator::exportNativeH16(const juce::File& file,
                                      const juce::String& presetName,
                                      const juce::AudioProcessorValueTreeState& apvts)
{
    auto root = std::make_unique<juce::XmlElement>("HyperION16Patch");
    root->setAttribute("name", presetName.isNotEmpty() ? presetName : file.getFileNameWithoutExtension());
    root->setAttribute("formatVersion", "0.6.0");

    auto stateTree = apvts.copyState();
    if (auto stateXml = stateTree.createXml())
        root->addChildElement(stateXml.release());

    juce::File target = file;
    if (!target.hasFileExtension(".h16"))
        target = target.withFileExtension(".h16");

    return root->writeTo(target);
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

    const auto savedState = apvts.copyState();

    for (const auto& srcFile : files) {
        auto tr = importFromFile(srcFile, apvts);
        if (!tr.success) {
            ++batch.failed;
            continue;
        }

        const juce::String outName = sanitizeFileName(
            tr.presetName.isNotEmpty() ? tr.presetName : srcFile.getFileNameWithoutExtension());
        const juce::File outFile = outputDir.getNonexistentChildFile(outName, ".h16", false);

        if (exportNativeH16(outFile, tr.presetName, apvts))
            ++batch.succeeded;
        else
            ++batch.failed;
    }

    apvts.replaceState(savedState);

    batch.summary = "Batch converted " + juce::String(batch.succeeded) + " / "
                  + juce::String(batch.totalFiles) + " patches to .h16";
    if (batch.failed > 0)
        batch.summary += " (" + juce::String(batch.failed) + " failed)";

    return batch;
}

PatchTranslator::TranslationResult PatchTranslator::importNativeH16(
    const juce::File& file,
    juce::AudioProcessorValueTreeState& apvts)
{
    TranslationResult res;
    res.sourceFormat = "HyperION16 Native (.h16)";

    auto xml = juce::XmlDocument::parse(file);
    if (xml == nullptr) {
        res.message = "Failed to parse XML in " + file.getFileName();
        return res;
    }

    res.presetName = xml->getStringAttribute("name", file.getFileNameWithoutExtension());

    if (auto* paramsXml = xml->getChildByName(apvts.state.getType().toString())) {
        auto tree = juce::ValueTree::fromXml(*paramsXml);
        if (tree.isValid()) {
            const float currentTheme = apvts.getRawParameterValue("uiTheme")->load();
            const float currentAuto  = apvts.getRawParameterValue("autoTheme")->load();
            apvts.replaceState(tree);
            setParamPlain(apvts, "uiTheme", currentTheme);
            setParamPlain(apvts, "autoTheme", currentAuto);
            res.success = true;
            res.message = "Loaded native preset '" + res.presetName + "'";
            return res;
        }
    }

    if (xml->hasTagName(apvts.state.getType().toString())) {
        auto tree = juce::ValueTree::fromXml(*xml);
        if (tree.isValid()) {
            apvts.replaceState(tree);
            res.success = true;
            res.message = "Loaded preset '" + res.presetName + "'";
            return res;
        }
    }

    FactoryPresetBank::resetToDefaults(apvts);
    int appliedCount = 0;
    for (auto* child : xml->getChildIterator()) {
        if (child->hasTagName("Param")) {
            const auto id = child->getStringAttribute("id");
            const float val = static_cast<float>(child->getDoubleAttribute("value", 0.0));
            if (id.isNotEmpty() && apvts.getParameter(id) != nullptr) {
                setParamPlain(apvts, id, val);
                ++appliedCount;
            }
        }
    }

    if (appliedCount > 0) {
        res.success = true;
        res.message = "Loaded " + juce::String(appliedCount) + " parameters from '" + res.presetName + "'";
    } else {
        res.message = "No valid HyperION16 parameter tree found in " + file.getFileName();
    }
    return res;
}

PatchTranslator::TranslationResult PatchTranslator::importUheH2P(
    const juce::File& file,
    juce::AudioProcessorValueTreeState& apvts)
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

    FactoryPresetBank::resetToDefaults(apvts);

    // Default u-he style character: Diva Circuit + Jupiter LP24 unless overridden
    int detectedBank = 4; // Diva Circuit
    int detectedFilter = 0; // Jupiter LP 24dB
    int mappedCount = 0;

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
            } else if (lower.contains("oberheim") || lower.contains("sem")) {
                detectedBank = 2;
                detectedFilter = 2;
            } else if (lower.contains("prophet") || lower.contains("sequential")) {
                detectedBank = 2;
                detectedFilter = 0;
            } else if (lower.contains("virus")) {
                detectedBank = 0;
            } else if (lower.contains("peak")) {
                detectedBank = 3;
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

        const float rawVal = valStr.getFloatValue();
        const float normVal = normFromUheVal(rawVal);

        // Oscillator & Unison mappings
        if (key == "detune" || key == "unison_detune" || key == "osc_detune") {
            setParamNormalized(apvts, "unisonDetune", normVal);
            ++mappedCount;
        } else if (key == "spread" || key == "pan_spread" || key == "voicespread") {
            setParamNormalized(apvts, "voiceSpread", normVal);
            ++mappedCount;
        } else if (key == "drift" || key == "vintagedrift" || key == "slop") {
            setParamNormalized(apvts, "vintageDrift", normVal);
            ++mappedCount;
        } else if (key == "sub" || key == "submix" || key == "sub_vol") {
            setParamNormalized(apvts, "subMix", normVal);
            ++mappedCount;
        } else if (key == "noise" || key == "noiselevel" || key == "noise_vol") {
            setParamNormalized(apvts, "noiseLevel", normVal);
            ++mappedCount;
        } else if (key == "wavepos" || key == "wavetable" || key == "shape") {
            setParamNormalized(apvts, "wavePos", normVal);
            ++mappedCount;
        }
        // Filter mappings
        else if (key == "cut" || key == "cutoff" || key == "vcf_cutoff" || key == "f1cutoff") {
            if (rawVal > 127.0f)
                setParamPlain(apvts, "filter1Cutoff", std::clamp(rawVal, 20.0f, 18000.0f));
            else
                setParamNormalized(apvts, "filter1Cutoff", normVal);
            ++mappedCount;
        } else if (key == "res" || key == "reso" || key == "resonance" || key == "vcf_res") {
            setParamNormalized(apvts, "filter1Res", normVal);
            ++mappedCount;
        } else if (key == "drive" || key == "vcf_drive" || key == "overload") {
            setParamNormalized(apvts, "filter1Drive", normVal);
            ++mappedCount;
        } else if (key == "envamt" || key == "vcf_env" || key == "f1env") {
            const float bipolar = (rawVal < 0.0f) ? std::clamp(rawVal / 100.0f, -1.0f, 1.0f)
                                                  : std::clamp(normVal, -1.0f, 1.0f);
            setParamPlain(apvts, "filter1EnvAmt", bipolar);
            ++mappedCount;
        }
        // Envelopes
        else if (key == "atk" || key == "attack" || key == "env1_a") {
            setParamNormalized(apvts, "env1A", normVal);
            ++mappedCount;
        } else if (key == "dec" || key == "decay" || key == "env1_d") {
            setParamNormalized(apvts, "env1D", normVal);
            ++mappedCount;
        } else if (key == "sus" || key == "sustain" || key == "env1_s") {
            setParamNormalized(apvts, "env1S", normVal);
            ++mappedCount;
        } else if (key == "rel" || key == "release" || key == "env1_r") {
            setParamNormalized(apvts, "env1R", normVal);
            ++mappedCount;
        }
        // Phase 6C Master FX: Phaser, Chorus, Delay, Reverb, Glue Compressor & Limiter
        else if (key == "phasermix" || key == "phsmix" || key == "phaser" || key == "phaser_mix" || key == "phaserwet") {
            setParamNormalized(apvts, "phaserMix", normVal);
            ++mappedCount;
        } else if (key == "phaserrate" || key == "phsrate" || key == "phaser_rate") {
            setParamNormalized(apvts, "phaserRate", normVal);
            ++mappedCount;
        } else if (key == "phaserdepth" || key == "phsdepth" || key == "phaser_depth") {
            setParamNormalized(apvts, "phaserDepth", normVal);
            ++mappedCount;
        } else if (key == "phaserfb" || key == "phaserfeedback" || key == "phsfb") {
            setParamNormalized(apvts, "phaserFeedback", normVal);
            ++mappedCount;
        } else if (key == "chorusmix" || key == "chmix" || key == "chorus" || key == "chorus_mix") {
            setParamNormalized(apvts, "chorusMix", normVal);
            ++mappedCount;
        } else if (key == "delaymix" || key == "dlymix" || key == "delay" || key == "delay_mix") {
            setParamNormalized(apvts, "delayMix", normVal);
            ++mappedCount;
        } else if (key == "delaytime" || key == "dlytime" || key == "delay_time") {
            if (rawVal >= 40.0f && rawVal <= 1200.0f)
                setParamPlain(apvts, "delayTime", rawVal);
            else
                setParamNormalized(apvts, "delayTime", normVal);
            ++mappedCount;
        } else if (key == "delayfb" || key == "delayfeedback" || key == "dlyfb") {
            setParamNormalized(apvts, "delayFeedback", normVal);
            ++mappedCount;
        } else if (key == "reverbmix" || key == "revmix" || key == "reverb" || key == "reverb_mix" || key == "reverbwet") {
            setParamNormalized(apvts, "reverbMix", normVal);
            ++mappedCount;
        } else if (key == "reverbdecay" || key == "revdecay" || key == "reverbtime" || key == "revtime" || key == "reverb_decay") {
            if (rawVal >= 0.3f && rawVal <= 12.0f)
                setParamPlain(apvts, "reverbDecay", rawVal);
            else
                setParamNormalized(apvts, "reverbDecay", normVal);
            ++mappedCount;
        } else if (key == "reverbsize" || key == "revsize" || key == "reverb_size") {
            setParamNormalized(apvts, "reverbSize", normVal);
            ++mappedCount;
        } else if (key == "reverbdamp" || key == "revdamp" || key == "reverb_damp") {
            if (rawVal >= 1000.0f && rawVal <= 16000.0f)
                setParamPlain(apvts, "reverbDamp", rawVal);
            else
                setParamNormalized(apvts, "reverbDamp", normVal);
            ++mappedCount;
        } else if (key == "gluethresh" || key == "compthresh" || key == "comp_thresh" || key == "compressor" || key == "comp") {
            if (rawVal <= 0.0f && rawVal >= -30.0f)
                setParamPlain(apvts, "glueThresh", rawVal);
            else
                setParamPlain(apvts, "glueThresh", -30.0f * normVal);
            ++mappedCount;
        } else if (key == "glueratio" || key == "compratio" || key == "comp_ratio") {
            if (rawVal >= 1.5f && rawVal <= 10.0f)
                setParamPlain(apvts, "glueRatio", rawVal);
            else
                setParamNormalized(apvts, "glueRatio", normVal);
            ++mappedCount;
        } else if (key == "gluemakeup" || key == "compmakeup" || key == "comp_makeup") {
            if (rawVal >= 0.0f && rawVal <= 12.0f)
                setParamPlain(apvts, "glueMakeup", rawVal);
            else
                setParamNormalized(apvts, "glueMakeup", normVal);
            ++mappedCount;
        } else if (key == "limiterceiling" || key == "ceiling" || key == "lim_ceiling") {
            if (rawVal <= -0.1f && rawVal >= -6.0f)
                setParamPlain(apvts, "limiterCeiling", rawVal);
            else
                setParamNormalized(apvts, "limiterCeiling", normVal);
            ++mappedCount;
        } else if (key == "volume" || key == "master" || key == "mastergain" || key == "outvol") {
            setParamNormalized(apvts, "masterGain", normVal);
            ++mappedCount;
        }
    }

    setParamPlain(apvts, "osc1Bank", static_cast<float>(detectedBank));
    setParamPlain(apvts, "filter1Model", static_cast<float>(detectedFilter));

    res.success = true;
    res.message = "Translated .h2p patch '" + res.presetName + "' (" + juce::String(mappedCount) + " mapped parameters)";
    return res;
}

PatchTranslator::TranslationResult PatchTranslator::importSysExBytes(
    const uint8_t* data,
    size_t numBytes,
    const juce::String& fallbackName,
    const juce::String& formatLabel,
    juce::AudioProcessorValueTreeState& apvts)
{
    TranslationResult res;
    res.sourceFormat = formatLabel;
    res.presetName = fallbackName;

    if (data == nullptr || numBytes < 6) {
        res.message = "SysEx payload too short to decode.";
        return res;
    }

    // Locate 0xF0 start and 0xF7 end if present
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

    FactoryPresetBank::resetToDefaults(apvts);

    // Identify hardware manufacturer ID
    int targetBank = 0; // Default Virus TI
    int targetFilter = 0;
    juce::String synthFamily = "Hardware Synth";

    if (payloadLen >= 3 && payload[0] == 0x00 && payload[1] == 0x20 && payload[2] == 0x33) {
        targetBank = 0; // Access Virus TI
        synthFamily = "Access Virus";
    } else if (payload[0] == 0x41) {
        targetBank = 1; // Roland Jupiter / JX
        synthFamily = "Roland";
    } else if (payload[0] == 0x01) {
        targetBank = 2; // Sequential Prophet
        synthFamily = "Sequential";
    } else if (payload[0] == 0x10) {
        targetBank = 2; // Oberheim
        targetFilter = 2;
        synthFamily = "Oberheim";
    } else if (payloadLen >= 3 && payload[0] == 0x00 && payload[1] == 0x20 && payload[2] == 0x29) {
        targetBank = 3; // Novation Peak / Nova
        synthFamily = "Novation";
    }

    setParamPlain(apvts, "osc1Bank", static_cast<float>(targetBank));
    setParamPlain(apvts, "filter1Model", static_cast<float>(targetFilter));

    // Scan tail or header for an embedded 8..16 char ASCII patch name
    juce::String bestAscii;
    juce::String currentRun;
    for (size_t i = 3; i < payloadLen; ++i) {
        const uint8_t b = payload[i];
        if (b >= 32 && b <= 126) {
            currentRun += static_cast<char>(b);
        } else {
            if (currentRun.trim().length() >= 5 && currentRun.trim().length() <= 24)
                bestAscii = currentRun.trim();
            currentRun.clear();
        }
    }
    if (currentRun.trim().length() >= 5 && currentRun.trim().length() <= 24)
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
        setParamNormalized(apvts, "wavePos",       byteNorm(bodyOffset + 0, 0.25f));
        setParamNormalized(apvts, "unisonDetune",  byteNorm(bodyOffset + 1, 0.24f));
        setParamNormalized(apvts, "osc2Mix",       byteNorm(bodyOffset + 2, 0.35f));
        setParamNormalized(apvts, "subMix",        byteNorm(bodyOffset + 3, 0.22f));
        setParamNormalized(apvts, "filter1Cutoff", byteNorm(bodyOffset + 4, 0.55f));
        setParamNormalized(apvts, "filter1Res",    byteNorm(bodyOffset + 5, 0.24f) * 0.85f);
        setParamNormalized(apvts, "filter1EnvAmt", byteNorm(bodyOffset + 6, 0.65f));
        setParamNormalized(apvts, "filter1Drive",  byteNorm(bodyOffset + 7, 0.22f) * 0.75f);
        setParamNormalized(apvts, "env1A",         byteNorm(bodyOffset + 8, 0.05f) * 0.45f);
        setParamNormalized(apvts, "env1D",         byteNorm(bodyOffset + 9, 0.30f) * 0.60f);
        setParamNormalized(apvts, "env1S",         byteNorm(bodyOffset + 10, 0.78f));
        setParamNormalized(apvts, "env1R",         byteNorm(bodyOffset + 11, 0.32f) * 0.65f);

        // Phase 6C Master FX & Dynamics mappings from SysEx FX block
        setParamNormalized(apvts, "phaserMix",     byteNorm(bodyOffset + 12, 0.0f) * 0.65f);
        setParamNormalized(apvts, "chorusMix",     byteNorm(bodyOffset + 13, 0.32f) * 0.75f);
        setParamNormalized(apvts, "delayMix",      byteNorm(bodyOffset + 14, 0.20f) * 0.65f);
        setParamNormalized(apvts, "reverbMix",     byteNorm(bodyOffset + 15, 0.24f) * 0.70f);
        setParamNormalized(apvts, "reverbDecay",   byteNorm(bodyOffset + 16, 0.35f));

        const float glueNorm = byteNorm(bodyOffset + 17, 0.35f);
        setParamPlain(apvts, "glueThresh", -4.0f - glueNorm * 16.0f);
    }

    res.success = true;
    res.message = "Imported " + synthFamily + " SysEx patch '" + res.presetName + "'";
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

    // First look for embedded SysEx patch dump messages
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

    // Fallback: extract initial MIDI CC snapshot (cutoff, resonance, FX sends, volume)
    FactoryPresetBank::resetToDefaults(apvts);
    int ccMapped = 0;
    for (int t = 0; t < midiFile.getNumTracks(); ++t) {
        if (const auto* track = midiFile.getTrack(t)) {
            for (int i = 0; i < track->getNumEvents(); ++i) {
                const auto& msg = track->getEventPointer(i)->message;
                if (!msg.isController())
                    continue;

                const float norm = static_cast<float>(msg.getControllerValue()) / 127.0f;
                switch (msg.getControllerNumber()) {
                    case 7:  setParamNormalized(apvts, "masterGain", norm); ++ccMapped; break;
                    case 71: setParamNormalized(apvts, "filter1Res", norm * 0.85f); ++ccMapped; break;
                    case 72: setParamNormalized(apvts, "env1R", norm * 0.65f); ++ccMapped; break;
                    case 73: setParamNormalized(apvts, "env1A", norm * 0.45f); ++ccMapped; break;
                    case 74: setParamNormalized(apvts, "filter1Cutoff", norm); ++ccMapped; break;
                    case 91: setParamNormalized(apvts, "reverbMix", norm); ++ccMapped; break;
                    case 93: setParamNormalized(apvts, "chorusMix", norm); ++ccMapped; break;
                    case 94: setParamNormalized(apvts, "delayMix", norm); ++ccMapped; break;
                    case 95: setParamNormalized(apvts, "phaserMix", norm); ++ccMapped; break;
                    default: break;
                }
            }
        }
    }

    if (ccMapped > 0) {
        res.success = true;
        res.message = "Imported MIDI CC snapshot '" + res.presetName + "' (" + juce::String(ccMapped) + " CCs)";
    } else {
        res.message = "No SysEx patch dump or synth CCs found in " + file.getFileName();
    }
    return res;
}

} // namespace Redtails::Synth
