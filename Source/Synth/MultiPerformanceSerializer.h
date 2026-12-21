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
    static constexpr int kCurrentSchemaVersion = 4; // v3 = canonical arp modes, v4 = split legacy/extended modes
    static inline const juce::String kSinglePatchExtension { ".h16p" };
    static inline const juce::String kMultiPerfExtension   { ".h16m" };

    static int migrateLegacyArpMode(int mode) noexcept {
        switch (mode) {
            case 4: return static_cast<int>(ArpMode::Random);
            case 5: return static_cast<int>(ArpMode::Chord);
            case 6: return static_cast<int>(ArpMode::DownUp);
            case 7: return static_cast<int>(ArpMode::Converge);
            case 8: return static_cast<int>(ArpMode::Diverge);
            default: return std::clamp(mode, 0, 8);
        }
    }

    static int migrateCanonicalArpMode(int mode) noexcept {
        switch (mode) {
            case 4: return static_cast<int>(ArpMode::DownUp);
            case 5: return static_cast<int>(ArpMode::Random);
            case 6: return static_cast<int>(ArpMode::Chord);
            case 7: return static_cast<int>(ArpMode::Converge);
            case 8: return static_cast<int>(ArpMode::Diverge);
            default: return std::clamp(mode, 0, 3);
        }
    }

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

        // Arpeggiator Config + 7 Polymetric Lanes + 32-Step Pattern Grid
        juce::ValueTree arpTree("Arpeggiator");
        const auto arpState = part.getArpeggiatorStateSnapshot();
        const auto& ac = arpState.config;
        arpTree.setProperty("mode", static_cast<int>(ac.mode), nullptr);
        arpTree.setProperty("rate", static_cast<int>(ac.rate), nullptr);
        arpTree.setProperty("numSteps", ac.numSteps, nullptr);
        arpTree.setProperty("octaveRange", ac.octaveRange, nullptr);
        arpTree.setProperty("swing", ac.swing01, nullptr);
        arpTree.setProperty("holdLatch", ac.holdLatch, nullptr);
        arpTree.setProperty("syncToHost", ac.syncToHost, nullptr);
        arpTree.setProperty("internalBpm", ac.internalBpm, nullptr);
        arpTree.setProperty("globalGate", ac.globalGate01, nullptr);
        arpTree.setProperty("scaleType", static_cast<int>(ac.scaleType), nullptr);
        arpTree.setProperty("scaleRoot", ac.scaleRoot, nullptr);
        arpTree.setProperty("activePattern", ac.activePatternIndex, nullptr);

        for (int l = 0; l < ArpeggiatorEngine::kNumLanes; ++l) {
            const auto& lc = ac.lanes[static_cast<size_t>(l)];
            juce::ValueTree laneNode("Lane");
            laneNode.setProperty("idx", l, nullptr);
            laneNode.setProperty("length", lc.length, nullptr);
            laneNode.setProperty("direction", static_cast<int>(lc.direction), nullptr);
            laneNode.setProperty("enabled", lc.enabled, nullptr);
            arpTree.appendChild(laneNode, nullptr);
        }

        for (int p = 0; p < ArpeggiatorEngine::kNumParamLanes; ++p) {
            const auto& pc = ac.paramLanes[static_cast<size_t>(p)];
            juce::ValueTree pNode("ParamLane");
            pNode.setProperty("idx", p, nullptr);
            pNode.setProperty("destIndex", pc.destIndex, nullptr);
            pNode.setProperty("depth", pc.depth, nullptr);
            pNode.setProperty("bipolar", pc.bipolar, nullptr);
            arpTree.appendChild(pNode, nullptr);
        }

        for (int s = 0; s < ArpeggiatorEngine::kMaxSteps; ++s) {
            const auto& st = arpState.steps[static_cast<size_t>(s)];
            juce::ValueTree stepNode("Step");
            stepNode.setProperty("idx", s, nullptr);
            stepNode.setProperty("active", st.active, nullptr);
            stepNode.setProperty("tie", st.tie, nullptr);
            stepNode.setProperty("vel", static_cast<int>(st.velocity), nullptr);
            stepNode.setProperty("gate", st.gateLength01, nullptr);
            stepNode.setProperty("mod", st.modValue, nullptr);
            stepNode.setProperty("oct", static_cast<int>(st.octaveOffset), nullptr);
            stepNode.setProperty("p0", st.paramValues[0], nullptr);
            stepNode.setProperty("p1", st.paramValues[1], nullptr);
            stepNode.setProperty("p2", st.paramValues[2], nullptr);
            int lockMask = 0;
            for (int l = 0; l < ArpeggiatorEngine::kNumLanes; ++l)
                if (st.stepLocked[static_cast<size_t>(l)])
                    lockMask |= (1 << l);
            stepNode.setProperty("lockMask", lockMask, nullptr);
            arpTree.appendChild(stepNode, nullptr);
        }
        tree.appendChild(arpTree, nullptr);

        // Soft Knobs
        tree.appendChild(part.softKnobs.toValueTree(), nullptr);

        // Synth APVTS Patch Snapshot
        if (part.patchState.isValid()) {
            auto patchState = part.patchState.createCopy();
            migrateArpModeParameterState(patchState);
            tree.appendChild(patchState, nullptr);
        }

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
            part.updateArpeggiatorState([&](auto& ac, auto& arpeggiator) {
                int mode = static_cast<int>(arpTree.getProperty("mode", 0));
                const int schemaVersion = static_cast<int>(tree.getProperty("schemaVersion", 1));
                if (schemaVersion < 3)
                    mode = migrateLegacyArpMode(mode);
                else if (schemaVersion == 3)
                    mode = migrateCanonicalArpMode(mode);
                ac.mode               = static_cast<ArpMode>(std::clamp(mode, 0, 9));
                ac.rate               = static_cast<ArpRateDivision>(static_cast<int>(arpTree.getProperty("rate", 3)));
                ac.numSteps           = static_cast<int>(arpTree.getProperty("numSteps", 16));
                ac.octaveRange        = static_cast<int>(arpTree.getProperty("octaveRange", 1));
                ac.swing01            = static_cast<float>(arpTree.getProperty("swing", 0.0f));
                ac.holdLatch          = static_cast<bool>(arpTree.getProperty("holdLatch", false));
                ac.syncToHost         = static_cast<bool>(arpTree.getProperty("syncToHost", true));
                ac.internalBpm        = static_cast<double>(arpTree.getProperty("internalBpm", 120.0));
                ac.globalGate01       = static_cast<float>(arpTree.getProperty("globalGate", 0.65f));
                ac.scaleType          = static_cast<ArpScaleType>(std::clamp(static_cast<int>(arpTree.getProperty("scaleType", 0)), 0, 10));
                ac.scaleRoot          = std::clamp(static_cast<int>(arpTree.getProperty("scaleRoot", 0)), 0, 11);
                ac.activePatternIndex = std::clamp(static_cast<int>(arpTree.getProperty("activePattern", 0)), 0, ArpeggiatorEngine::kNumFactoryPatterns - 1);

                for (int c = 0; c < arpTree.getNumChildren(); ++c) {
                    const auto child = arpTree.getChild(c);
                    if (child.hasType("Lane")) {
                        const int idx = static_cast<int>(child.getProperty("idx", -1));
                        if (idx >= 0 && idx < ArpeggiatorEngine::kNumLanes) {
                            auto& lc = ac.lanes[static_cast<size_t>(idx)];
                            lc.length    = std::clamp(static_cast<int>(child.getProperty("length", ac.numSteps)), 1, ArpeggiatorEngine::kMaxSteps);
                            lc.direction = static_cast<ArpLaneDirection>(std::clamp(static_cast<int>(child.getProperty("direction", 0)), 0, 3));
                            lc.enabled   = static_cast<bool>(child.getProperty("enabled", true));
                        }
                    } else if (child.hasType("ParamLane")) {
                        const int idx = static_cast<int>(child.getProperty("idx", -1));
                        if (idx >= 0 && idx < ArpeggiatorEngine::kNumParamLanes) {
                            auto& pc = ac.paramLanes[static_cast<size_t>(idx)];
                            pc.destIndex = std::clamp(static_cast<int>(child.getProperty("destIndex", 0)), 0, ArpeggiatorEngine::kNumModDests - 1);
                            pc.depth     = std::clamp(static_cast<float>(child.getProperty("depth", 0.5f)), -1.0f, 1.0f);
                            pc.bipolar   = static_cast<bool>(child.getProperty("bipolar", true));
                        }
                    } else if (child.hasType("Step")) {
                        const int idx = static_cast<int>(child.getProperty("idx", -1));
                        if (idx >= 0 && idx < ArpeggiatorEngine::kMaxSteps) {
                            auto& st = arpeggiator.getStep(idx);
                            st.active       = static_cast<bool>(child.getProperty("active", true));
                            st.tie          = static_cast<bool>(child.getProperty("tie", false));
                            st.velocity     = static_cast<uint8_t>(std::clamp(static_cast<int>(child.getProperty("vel", 100)), 1, 127));
                            st.gateLength01 = static_cast<float>(child.getProperty("gate", 0.65f));
                            st.modValue     = static_cast<float>(child.getProperty("mod", 0.5f));
                            st.octaveOffset = static_cast<int8_t>(std::clamp(static_cast<int>(child.getProperty("oct", 0)), -2, 2));
                            st.paramValues[0] = static_cast<float>(child.getProperty("p0", st.modValue));
                            st.paramValues[1] = static_cast<float>(child.getProperty("p1", 0.5f));
                            st.paramValues[2] = static_cast<float>(child.getProperty("p2", 0.5f));
                            const int lockMask = static_cast<int>(child.getProperty("lockMask", 0));
                            for (int l = 0; l < ArpeggiatorEngine::kNumLanes; ++l)
                                st.stepLocked[static_cast<size_t>(l)] = ((lockMask & (1 << l)) != 0);
                        }
                    }
                }
            });
        }

        if (auto skTree = tree.getChildWithName("SoftKnobs"); skTree.isValid())
            part.softKnobs.fromValueTree(skTree);

        auto patchTree = tree.getChildWithName("PARAMETERS");
        if (!patchTree.isValid())
            patchTree = tree.getChildWithName("HyperION16Patch");
        if (patchTree.isValid()) {
            part.patchState = patchTree.createCopy();
            migrateArpModeParameterState(part.patchState);
        }

        part.syncRoutingToAudio();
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
        migrateArpModeParameterState(part0.patchState);

        for (int i = 1; i < MultiTimbralEngine::kNumParts; ++i)
            engine.getPart(i).routing.enabled = false;

        engine.setActiveEditPart(0);
        engine.syncAllRoutingToAudio();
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
