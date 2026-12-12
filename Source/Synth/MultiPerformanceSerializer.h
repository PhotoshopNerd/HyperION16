#pragma once
#include <JuceHeader.h>
#include "MultiTimbralEngine.h"

namespace Redtails::Synth {

// Serializes/Deserializes:
// - Single Part Patches (.h16p)
// - 16-Part Multi Performances (.h16m)
// - Automatic v0.7.0 Monotimbral XML/ValueTree migration into Part 1
class MultiPerformanceSerializer {
public:
    static constexpr int kCurrentSchemaVersion = 2; // v1 = v0.7.0 monotimbral, v2 = 16-part multi-timbral
    static inline const juce::String kSinglePatchExtension { ".h16p" };
    static inline const juce::String kMultiPerfExtension   { ".h16m" };

    // -------------------------------------------------------------------------
    // 1. Serialize a single SynthPart to ValueTree (.h16p)
    // -------------------------------------------------------------------------
    static juce::ValueTree serializePart(const SynthPart& part) {
        juce::ValueTree tree("HyperION16Part");
        tree.setProperty("schemaVersion", kCurrentSchemaVersion, nullptr);
        tree.setProperty("partIndex", part.getPartIndex(), nullptr);

        // Routing & Mix
        juce::ValueTree routing("Routing");
        const auto& r = part.routing;
        routing.setProperty("name", r.partName, nullptr);
        routing.setProperty("enabled", r.enabled, nullptr);
        routing.setProperty("muted", r.muted, nullptr);
        routing.setProperty("solo", r.solo, nullptr);
        routing.setProperty("midiChannel", r.midiChannel, nullptr);
        routing.setProperty("lowKey", r.lowKey, nullptr);
        routing.setProperty("highKey", r.highKey, nullptr);
        routing.setProperty("lowVelocity", r.lowVelocity, nullptr);
        routing.setProperty("highVelocity", r.highVelocity, nullptr);
        routing.setProperty("transpose", r.transposeSemitones, nullptr);
        routing.setProperty("detuneCents", r.detuneCents, nullptr);
        routing.setProperty("volume", r.volume, nullptr);
        routing.setProperty("pan", r.pan, nullptr);
        routing.setProperty("reverbSend", r.reverbSend, nullptr);
        routing.setProperty("vocoderSend", r.vocoderSend, nullptr);
        routing.setProperty("outputBus", r.outputBusIndex, nullptr);
        routing.setProperty("voiceCap", r.voiceCap, nullptr);
        tree.appendChild(routing, nullptr);

        // Arpeggiator Config + 32-Step Pattern Grid
        juce::ValueTree arpTree("Arpeggiator");
        const auto& ac = part.arpConfig;
        arpTree.setProperty("mode", static_cast<int>(ac.mode), nullptr);
        arpTree.setProperty("rate", static_cast<int>(ac.rate), nullptr);
        arpTree.setProperty("numSteps", ac.numSteps, nullptr);
        arpTree.setProperty("octaveRange", ac.octaveRange, nullptr);
        arpTree.setProperty("swing", ac.swing01, nullptr);
        arpTree.setProperty("holdLatch", ac.holdLatch, nullptr);
        arpTree.setProperty("syncToHost", ac.syncToHost, nullptr);
        arpTree.setProperty("internalBpm", ac.internalBpm, nullptr);

        for (int s = 0; s < ArpeggiatorEngine::kMaxSteps; ++s) {
            const auto& st = part.arpeggiator.getStep(s);
            juce::ValueTree stepNode("Step");
            stepNode.setProperty("idx", s, nullptr);
            stepNode.setProperty("active", st.active, nullptr);
            stepNode.setProperty("tie", st.tie, nullptr);
            stepNode.setProperty("vel", static_cast<int>(st.velocity), nullptr);
            stepNode.setProperty("gate", st.gateLength01, nullptr);
            stepNode.setProperty("mod", st.modValue, nullptr);
            arpTree.appendChild(stepNode, nullptr);
        }
        tree.appendChild(arpTree, nullptr);

        // Soft Knobs
        tree.appendChild(part.softKnobs.toValueTree(), nullptr);

        // Synth APVTS Patch Snapshot
        if (part.patchState.isValid())
            tree.appendChild(part.patchState.createCopy(), nullptr);

        return tree;
    }

    // -------------------------------------------------------------------------
    // 2. Deserialize a single SynthPart from ValueTree (.h16p)
    // -------------------------------------------------------------------------
    static void deserializePart(const juce::ValueTree& tree, SynthPart& part) {
        if (!tree.isValid()) return;

        if (auto routing = tree.getChildWithName("Routing"); routing.isValid()) {
            auto& r = part.routing;
            r.partName           = routing.getProperty("name", r.partName).toString();
            r.enabled            = static_cast<bool>(routing.getProperty("enabled", r.enabled));
            r.muted              = static_cast<bool>(routing.getProperty("muted", false));
            r.solo               = static_cast<bool>(routing.getProperty("solo", false));
            r.midiChannel        = static_cast<int>(routing.getProperty("midiChannel", r.midiChannel));
            r.lowKey             = static_cast<int>(routing.getProperty("lowKey", 0));
            r.highKey            = static_cast<int>(routing.getProperty("highKey", 127));
            r.lowVelocity        = static_cast<int>(routing.getProperty("lowVelocity", 0));
            r.highVelocity       = static_cast<int>(routing.getProperty("highVelocity", 127));
            r.transposeSemitones = static_cast<int>(routing.getProperty("transpose", 0));
            r.detuneCents        = static_cast<float>(routing.getProperty("detuneCents", 0.0f));
            r.volume             = static_cast<float>(routing.getProperty("volume", 0.85f));
            r.pan                = static_cast<float>(routing.getProperty("pan", 0.0f));
            r.reverbSend         = static_cast<float>(routing.getProperty("reverbSend", 0.2f));
            r.vocoderSend        = static_cast<float>(routing.getProperty("vocoderSend", 0.0f));
            r.outputBusIndex     = static_cast<int>(routing.getProperty("outputBus", 0));
            r.voiceCap           = static_cast<int>(routing.getProperty("voiceCap", 32));
        }

        if (auto arpTree = tree.getChildWithName("Arpeggiator"); arpTree.isValid()) {
            auto& ac = part.arpConfig;
            ac.mode        = static_cast<ArpMode>(static_cast<int>(arpTree.getProperty("mode", 0)));
            ac.rate        = static_cast<ArpRateDivision>(static_cast<int>(arpTree.getProperty("rate", 3)));
            ac.numSteps    = static_cast<int>(arpTree.getProperty("numSteps", 16));
            ac.octaveRange = static_cast<int>(arpTree.getProperty("octaveRange", 1));
            ac.swing01     = static_cast<float>(arpTree.getProperty("swing", 0.0f));
            ac.holdLatch   = static_cast<bool>(arpTree.getProperty("holdLatch", false));
            ac.syncToHost  = static_cast<bool>(arpTree.getProperty("syncToHost", true));
            ac.internalBpm = static_cast<double>(arpTree.getProperty("internalBpm", 120.0));

            for (int c = 0; c < arpTree.getNumChildren(); ++c) {
                const auto stNode = arpTree.getChild(c);
                if (!stNode.hasType("Step")) continue;
                const int idx = static_cast<int>(stNode.getProperty("idx", -1));
                if (idx >= 0 && idx < ArpeggiatorEngine::kMaxSteps) {
                    auto& st = part.arpeggiator.getStep(idx);
                    st.active       = static_cast<bool>(stNode.getProperty("active", true));
                    st.tie          = static_cast<bool>(stNode.getProperty("tie", false));
                    st.velocity     = static_cast<uint8_t>(std::clamp(static_cast<int>(stNode.getProperty("vel", 100)), 1, 127));
                    st.gateLength01 = static_cast<float>(stNode.getProperty("gate", 0.65f));
                    st.modValue     = static_cast<float>(stNode.getProperty("mod", 0.5f));
                }
            }
        }

        if (auto skTree = tree.getChildWithName("SoftKnobs"); skTree.isValid())
            part.softKnobs.fromValueTree(skTree);

        if (auto patchTree = tree.getChildWithName("HyperION16Patch"); patchTree.isValid())
            part.patchState = patchTree.createCopy();
    }

    // -------------------------------------------------------------------------
    // 3. Serialize entire 16-Part Multi Performance (.h16m)
    // -------------------------------------------------------------------------
    static juce::ValueTree serializeMultiPerformance(const MultiTimbralEngine& engine,
                                                     const juce::String& multiName,
                                                     const juce::ValueTree& globalFxState = {})
    {
        juce::ValueTree root("HyperION16Multi");
        root.setProperty("schemaVersion", kCurrentSchemaVersion, nullptr);
        root.setProperty("name", multiName, nullptr);
        root.setProperty("activeEditPart", engine.getActiveEditPart(), nullptr);

        if (globalFxState.isValid())
            root.appendChild(globalFxState.createCopy(), nullptr);

        for (int i = 0; i < MultiTimbralEngine::kNumParts; ++i)
            root.appendChild(serializePart(engine.getPart(i)), nullptr);

        return root;
    }

    // -------------------------------------------------------------------------
    // 4. Deserialize Multi Performance (.h16m) OR migrate v0.7.0 single XML
    // -------------------------------------------------------------------------
    static bool deserializeMultiOrMigrateLegacy(const juce::ValueTree& root,
                                                MultiTimbralEngine& engine,
                                                juce::ValueTree* outGlobalFxState = nullptr)
    {
        if (!root.isValid())
            return false;

        // Multi-timbral v2 format (.h16m)
        if (root.hasType("HyperION16Multi")) {
            engine.setActiveEditPart(static_cast<int>(root.getProperty("activeEditPart", 0)));

            for (int c = 0; c < root.getNumChildren(); ++c) {
                const auto child = root.getChild(c);
                if (child.hasType("HyperION16Part")) {
                    const int idx = static_cast<int>(child.getProperty("partIndex", -1));
                    if (idx >= 0 && idx < MultiTimbralEngine::kNumParts)
                        deserializePart(child, engine.getPart(idx));
                } else if (outGlobalFxState != nullptr && child.hasType("GlobalFX")) {
                    *outGlobalFxState = child.createCopy();
                }
            }
            return true;
        }

        // Legacy v0.7.0 monotimbral APVTS ValueTree -> auto-migrate into Part 1 (Omni)
        auto& part0 = engine.getPart(0);
        part0.routing.enabled = true;
        part0.routing.midiChannel = 0; // Omni for backward compatibility
        part0.routing.outputBusIndex = 0;
        part0.patchState = root.createCopy();

        for (int i = 1; i < MultiTimbralEngine::kNumParts; ++i)
            engine.getPart(i).routing.enabled = false;

        engine.setActiveEditPart(0);
        return true;
    }

    // File I/O helpers
    static bool saveToFile(const juce::ValueTree& tree, const juce::File& file) {
        if (auto xml = tree.createXml())
            return xml->writeTo(file);
        return false;
    }

    static juce::ValueTree loadFromFile(const juce::File& file) {
        if (auto xml = juce::XmlDocument::parse(file))
            return juce::ValueTree::fromXml(*xml);
        return {};
    }
};

} // namespace Redtails::Synth
