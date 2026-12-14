#pragma once
#include <JuceHeader.h>
#include <array>
#include <algorithm>

namespace Redtails::Synth {

struct SoftKnobAssignment {
    juce::String customLabel { "Soft Knob" };
    juce::String targetParamId {};
    float minNormalized = 0.0f;
    float maxNormalized = 1.0f;
    float curve = 1.0f; // 1.0 = linear
};

// Virus TI2-style 3 per-patch Soft Knobs with custom UI labels & patch serialization
class SoftKnobBank {
public:
    static constexpr int kNumSoftKnobs = 3;

    SoftKnobBank() {
        assignments[0].customLabel = "Soft 1";
        assignments[1].customLabel = "Soft 2";
        assignments[2].customLabel = "Soft 3";
    }

    SoftKnobAssignment& getAssignment(int index) noexcept {
        return assignments[static_cast<size_t>(std::clamp(index, 0, kNumSoftKnobs - 1))];
    }

    const SoftKnobAssignment& getAssignment(int index) const noexcept {
        return assignments[static_cast<size_t>(std::clamp(index, 0, kNumSoftKnobs - 1))];
    }

    // Apply knob value (0..1) to its assigned APVTS parameter
    void applyKnobToAPVTS(int index, float knobValue01, juce::AudioProcessorValueTreeState& apvts) const {
        const auto& a = assignments[static_cast<size_t>(std::clamp(index, 0, kNumSoftKnobs - 1))];
        if (a.targetParamId.isEmpty())
            return;

        if (auto* param = apvts.getParameter(a.targetParamId)) {
            const float shaped = std::pow(std::clamp(knobValue01, 0.0f, 1.0f), std::max(0.1f, a.curve));
            const float mapped = a.minNormalized + shaped * (a.maxNormalized - a.minNormalized);
            param->setValueNotifyingHost(std::clamp(mapped, 0.0f, 1.0f));
        }
    }

    // Serialize into PatchTranslator ValueTree
    juce::ValueTree toValueTree() const {
        juce::ValueTree tree("SoftKnobs");
        for (int i = 0; i < kNumSoftKnobs; ++i) {
            const auto idx = static_cast<size_t>(i);
            juce::ValueTree child("Knob");
            child.setProperty("index", i, nullptr);
            child.setProperty("label", assignments[idx].customLabel, nullptr);
            child.setProperty("target", assignments[idx].targetParamId, nullptr);
            child.setProperty("min", assignments[idx].minNormalized, nullptr);
            child.setProperty("max", assignments[idx].maxNormalized, nullptr);
            child.setProperty("curve", assignments[idx].curve, nullptr);
            tree.appendChild(child, nullptr);
        }
        return tree;
    }

    void fromValueTree(const juce::ValueTree& tree) {
        if (!tree.hasType("SoftKnobs")) return;
        for (int c = 0; c < tree.getNumChildren(); ++c) {
            const auto child = tree.getChild(c);
            const int idx = static_cast<int>(child.getProperty("index", -1));
            if (idx >= 0 && idx < kNumSoftKnobs) {
                const auto uIdx = static_cast<size_t>(idx);
                assignments[uIdx].customLabel   = child.getProperty("label", "Soft Knob").toString();
                assignments[uIdx].targetParamId = child.getProperty("target", "").toString();
                assignments[uIdx].minNormalized = static_cast<float>(child.getProperty("min", 0.0f));
                assignments[uIdx].maxNormalized = static_cast<float>(child.getProperty("max", 1.0f));
                assignments[uIdx].curve         = static_cast<float>(child.getProperty("curve", 1.0f));
            }
        }
    }

private:
    std::array<SoftKnobAssignment, kNumSoftKnobs> assignments {};
};

} // namespace Redtails::Synth
