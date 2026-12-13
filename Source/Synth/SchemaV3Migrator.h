#pragma once
#include <JuceHeader.h>
#include <cmath>
#include "AllPhaseParameterLayout.h"

namespace Redtails::Synth {

/**
 * Phase 5: Backward-Compatible Schema v3 Migration Engine
 *
 * Handles deterministic, non-destructive upgrades for:
 *  - v1 (v0.7.0 Monotimbral APVTS ValueTree / XML) -> v3 Single (.h16p) or v3 Multi (.h16m Part 1)
 *  - v2 (Phase 4 16-Part Multi-Timbral .h16p / .h16m) -> v3
 *  - Injects neutral defaults for all missing Phase 2-4 parameters and 32-dest ModMatrix slots
 *  - Sanitizes NaN / Inf values to safe finite defaults
 */
class SchemaV3Migrator
{
public:
    static constexpr int kSchemaV1 = 1;
    static constexpr int kSchemaV2 = 2;
    static constexpr int kSchemaV3 = 3;

    static constexpr const char* kSchemaAttr     = "schemaVersion";
    static constexpr const char* kMultiRootType  = "HyperION16Multi";
    static constexpr const char* kSingleRootType = "HyperION16Patch";
    static constexpr const char* kPartNodeType   = "Part";
    static constexpr const char* kParamNodeType  = "PARAM";

    struct MigrationReport
    {
        int sourceVersion = 0;
        int targetVersion = kSchemaV3;
        int injectedDefaultsCount = 0;
        int sanitizedNonFiniteCount = 0;
        bool migratedFromMonotimbralV1 = false;
        bool succeeded = false;
    };

    /**
     * Migrates a Single Part Patch (.h16p) or legacy v0.7.0 APVTS ValueTree in-place to Schema v3.
     */
    static MigrationReport migrateSinglePatchToV3(juce::ValueTree& state)
    {
        MigrationReport report;
        if (!state.isValid())
            return report;

        report.sourceVersion = static_cast<int>(state.getProperty(kSchemaAttr, kSchemaV1));
        if (report.sourceVersion <= kSchemaV1)
            report.migratedFromMonotimbralV1 = true;

        sanitizeAndInjectPartParams(state, report);
        state.setProperty(kSchemaAttr, kSchemaV3, nullptr);
        report.succeeded = true;
        return report;
    }

    /**
     * Migrates a 16-Part Multi Performance (.h16m) — or wraps a legacy v1 monotimbral state
     * into Part 0 of a fresh 16-Part Multi — in-place to Schema v3.
     */
    static MigrationReport migrateMultiPerformanceToV3(juce::ValueTree& state)
    {
        MigrationReport report;
        if (!state.isValid())
            return report;

        report.sourceVersion = static_cast<int>(state.getProperty(kSchemaAttr, kSchemaV1));

        // Wrap legacy v0.7.0 monotimbral APVTS tree into Part 0 of a 16-part Multi
        if (!state.hasType(kMultiRootType))
        {
            report.migratedFromMonotimbralV1 = true;
            juce::ValueTree legacyCopy = state.createCopy();

            juce::ValueTree multiRoot(kMultiRootType);
            multiRoot.setProperty(kSchemaAttr, kSchemaV3, nullptr);

            for (int p = 0; p < 16; ++p)
            {
                juce::ValueTree partNode(kPartNodeType);
                partNode.setProperty("partIndex", p, nullptr);
                partNode.setProperty("midiChannel", p + 1, nullptr);

                if (p == 0)
                {
                    // Transfer legacy PARAM children into Part 0
                    for (int i = 0; i < legacyCopy.getNumChildren(); ++i)
                        partNode.addChild(legacyCopy.getChild(i).createCopy(), -1, nullptr);
                }

                sanitizeAndInjectPartParams(partNode, report);
                multiRoot.addChild(partNode, -1, nullptr);
            }

            state = multiRoot;
            report.succeeded = true;
            return report;
        }

        // Upgrade existing v2/v3 Multi: ensure all 16 Part nodes exist and are migrated
        for (int p = 0; p < 16; ++p)
        {
            juce::ValueTree partNode = findPartNode(state, p);
            if (!partNode.isValid())
            {
                partNode = juce::ValueTree(kPartNodeType);
                partNode.setProperty("partIndex", p, nullptr);
                partNode.setProperty("midiChannel", p + 1, nullptr);
                state.addChild(partNode, -1, nullptr);
            }
            sanitizeAndInjectPartParams(partNode, report);
        }

        state.setProperty(kSchemaAttr, kSchemaV3, nullptr);
        report.succeeded = true;
        return report;
    }

    /**
     * Convenience helper to parse an XML string (.h16p or .h16m), migrate it to v3,
     * and return the upgraded ValueTree.
     */
    static juce::ValueTree parseAndMigrateXmlToV3(const juce::String& xmlText,
                                                  bool expectMulti,
                                                  MigrationReport* outReport = nullptr)
    {
        auto xml = juce::XmlDocument::parse(xmlText);
        if (xml == nullptr)
            return {};

        auto tree = juce::ValueTree::fromXml(*xml);
        if (!tree.isValid())
            return {};

        auto rep = expectMulti ? migrateMultiPerformanceToV3(tree)
                               : migrateSinglePatchToV3(tree);
        if (outReport != nullptr)
            *outReport = rep;

        return tree;
    }

    /**
     * Reads a parameter value from a JUCE APVTS-style ValueTree (<PARAM id="..." value="..."/>).
     */
    static float getParamValue(const juce::ValueTree& parent, const juce::String& paramId, float fallback = 0.0f)
    {
        for (int i = 0; i < parent.getNumChildren(); ++i)
        {
            const auto child = parent.getChild(i);
            if (child.hasType(kParamNodeType) && child.getProperty("id").toString() == paramId)
                return static_cast<float>(child.getProperty("value", fallback));
        }
        return fallback;
    }

private:
    static juce::ValueTree findPartNode(const juce::ValueTree& multiRoot, int partIndex)
    {
        for (int i = 0; i < multiRoot.getNumChildren(); ++i)
        {
            auto child = multiRoot.getChild(i);
            if (child.hasType(kPartNodeType) && static_cast<int>(child.getProperty("partIndex", -1)) == partIndex)
                return child;
        }
        return {};
    }

    static bool hasParamNode(const juce::ValueTree& parent, const juce::String& paramId)
    {
        for (int i = 0; i < parent.getNumChildren(); ++i)
        {
            const auto child = parent.getChild(i);
            if (child.hasType(kParamNodeType) && child.getProperty("id").toString() == paramId)
                return true;
        }
        return false;
    }

    static void setOrInsertParam(juce::ValueTree& parent, const juce::String& paramId, float defaultVal, MigrationReport& report)
    {
        if (!hasParamNode(parent, paramId))
        {
            juce::ValueTree node(kParamNodeType);
            node.setProperty("id", paramId, nullptr);
            node.setProperty("value", defaultVal, nullptr);
            parent.addChild(node, -1, nullptr);
            ++report.injectedDefaultsCount;
        }
    }

    static void sanitizeAndInjectPartParams(juce::ValueTree& partTree, MigrationReport& report)
    {
        const auto& defaults = ParamIDs::getNeutralLegacyDefaultsV3();

        // 1. Sanitize existing PARAM nodes for NaN / Inf
        for (int i = 0; i < partTree.getNumChildren(); ++i)
        {
            auto child = partTree.getChild(i);
            if (!child.hasType(kParamNodeType))
                continue;

            const auto id = child.getProperty("id").toString();
            const double val = static_cast<double>(child.getProperty("value", 0.0));
            if (!std::isfinite(val))
            {
                const auto it = defaults.find(id);
                const float safeVal = (it != defaults.end()) ? it->second : 0.0f;
                child.setProperty("value", safeVal, nullptr);
                ++report.sanitizedNonFiniteCount;
            }
        }

        // 2. Inject neutral defaults for any missing Phase 2-4 parameters
        for (const auto& kv : defaults)
            setOrInsertParam(partTree, kv.first, kv.second, report);

        // 3. Inject neutral (Off / 0.0) defaults for all 6 x 3 = 18 ModMatrix32 routes
        for (int s = 0; s < ParamIDs::kModMatrixSlots; ++s)
        {
            setOrInsertParam(partTree, ParamIDs::modSlotSourceId(s), 0.0f, report);
            setOrInsertParam(partTree, ParamIDs::modSlotMuteId(s),   0.0f, report);
            for (int t = 0; t < ParamIDs::kModTargetsPerSlot; ++t)
            {
                setOrInsertParam(partTree, ParamIDs::modSlotDestId(s, t), 0.0f, report);
                setOrInsertParam(partTree, ParamIDs::modSlotAmtId(s, t),  0.0f, report);
            }
        }
    }
};

} // namespace Redtails::Synth
