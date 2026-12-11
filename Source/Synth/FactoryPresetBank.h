#pragma once
#include <JuceHeader.h>
#include <vector>
#include <map>
#include <algorithm>

namespace Redtails::Synth {

struct FactoryPreset {
    juce::String name;
    juce::String category;
    juce::String author { "Redtails Audio Lab" };
    std::map<juce::String, float> params;
};

class FactoryPresetBank {
public:
    FactoryPresetBank() {
        buildPresets();
    }

    int getNumPresets() const noexcept {
        return static_cast<int>(presets.size());
    }

    const FactoryPreset& getPreset(int index) const noexcept {
        const int clamped = std::clamp(index, 0, std::max(0, getNumPresets() - 1));
        return presets[static_cast<size_t>(clamped)];
    }

    juce::String getPresetName(int index) const {
        if (index < 0 || index >= getNumPresets())
            return {};
        return presets[static_cast<size_t>(index)].name;
    }

    juce::StringArray getAllPresetNames() const {
        juce::StringArray names;
        for (const auto& p : presets)
            names.add(p.name);
        return names;
    }

    static void resetToDefaults(juce::AudioProcessorValueTreeState& apvts) {
        for (auto* param : apvts.processor.getParameters()) {
            if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*>(param)) {
                if (ranged->getParameterID() == "uiTheme" || ranged->getParameterID() == "autoTheme")
                    continue;
                ranged->setValueNotifyingHost(ranged->getDefaultValue());
            }
        }
    }

    void applyPreset(int index, juce::AudioProcessorValueTreeState& apvts) const {
        if (presets.empty())
            return;

        const auto& preset = getPreset(index);
        resetToDefaults(apvts);

        for (const auto& kv : preset.params) {
            if (auto* param = apvts.getParameter(kv.first)) {
                const float norm = std::clamp(param->convertTo0to1(kv.second), 0.0f, 1.0f);
                param->setValueNotifyingHost(norm);
            }
        }
    }

private:
    void buildPresets() {
        presets.clear();

        // 0: TI Cyber HyperSaw (Default Startup Patch)
        presets.push_back({
            "TI Cyber HyperSaw", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "wavePos", 0.25f },
                { "unisonVoices", 3.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.85f },
                { "osc2Mix", 0.35f }, { "osc2Semi", -12.0f }, { "osc2Fine", 14.0f },
                { "osc3Mix", 0.20f }, { "osc3Semi", 7.0f }, { "osc3Fine", -8.0f },
                { "subMix", 0.25f }, { "subShape", 0.0f }, { "noiseLevel", 0.05f },
                { "filter1Model", 0.0f }, { "filterRouting", 0.0f },
                { "filter1Cutoff", 3200.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.35f }, { "filter1Drive", 0.20f },
                { "filter2Mode", 0.0f }, { "filter2Cutoff", 14000.0f }, { "filter2Res", 0.12f },
                { "vintageDrift", 0.30f }, { "voiceSpread", 0.45f },
                { "env1A", 0.008f }, { "env1D", 0.320f }, { "env1S", 0.78f }, { "env1R", 0.400f },
                { "env2A", 0.012f }, { "env2D", 0.450f }, { "env2S", 0.35f }, { "env2R", 0.420f },
                { "phaserMix", 0.0f }, { "chorusMix", 0.35f }, { "delayMix", 0.20f },
                { "reverbMix", 0.22f }, { "reverbDecay", 2.4f }, { "reverbSize", 1.0f }, { "reverbDamp", 6500.0f },
                { "masterGain", 0.80f }, { "glueThresh", -10.0f }, { "glueRatio", 3.0f }, { "glueMakeup", 1.5f }, { "limiterCeiling", -0.3f }
            }
        });

        // 1: Jupiter-8 Brass Ensemble
        presets.push_back({
            "Jupiter-8 Brass Ensemble", "Brass", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "wavePos", 0.18f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.19f }, { "unisonSpread", 0.75f },
                { "osc2Mix", 0.55f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f },
                { "osc3Mix", 0.25f }, { "osc3Semi", -12.0f }, { "osc3Fine", -6.0f },
                { "subMix", 0.30f }, { "subShape", 1.0f },
                { "filter1Model", 0.0f }, { "filterRouting", 1.0f },
                { "filter1Cutoff", 1450.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.52f }, { "filter1Drive", 0.28f },
                { "filter2Mode", 0.0f }, { "filter2Cutoff", 4200.0f }, { "filter2Res", 0.18f }, { "f2EnvAmt", 0.35f },
                { "vintageDrift", 0.58f }, { "voiceSpread", 0.65f },
                { "env1A", 0.045f }, { "env1D", 0.420f }, { "env1S", 0.82f }, { "env1R", 0.480f },
                { "env2A", 0.065f }, { "env2D", 0.520f }, { "env2S", 0.44f }, { "env2R", 0.450f },
                { "chorusMix", 0.48f }, { "chorusRate", 0.52f }, { "chorusDepth", 0.62f },
                { "delayMix", 0.12f }, { "reverbMix", 0.28f }, { "reverbDecay", 2.9f }, { "reverbSize", 1.15f },
                { "glueThresh", -12.0f }, { "glueRatio", 3.5f }, { "glueMakeup", 2.0f }
            }
        });

        // 2: Oberheim SEM Silk Pad
        presets.push_back({
            "Oberheim SEM Silk Pad", "Pad", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 1.0f }, { "wavePos", 0.42f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.90f },
                { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f }, { "osc2Fine", -11.0f },
                { "osc3Mix", 0.32f }, { "osc3Semi", 12.0f }, { "osc3Fine", 7.0f },
                { "subMix", 0.20f }, { "subShape", 0.0f },
                { "filter1Model", 2.0f }, { "filterRouting", 0.0f },
                { "filter1Cutoff", 2400.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.28f }, { "semMorph", 0.18f },
                { "filter2Mode", 0.0f }, { "filter2Cutoff", 7600.0f }, { "f2Spread", 0.55f },
                { "vintageDrift", 0.52f }, { "voiceSpread", 0.80f },
                { "env1A", 0.480f }, { "env1D", 1.200f }, { "env1S", 0.86f }, { "env1R", 1.650f },
                { "env2A", 0.620f }, { "env2D", 1.500f }, { "env2S", 0.55f }, { "env2R", 1.500f },
                { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.24f },
                { "mod5Src", 5.0f }, { "mod5Dst", 12.0f }, { "mod5Amt", 0.32f },
                { "mod6Src", 5.0f }, { "mod6Dst", 21.0f }, { "mod6Amt", 0.18f },
                { "phaserMix", 0.24f }, { "phaserRate", 0.22f }, { "phaserDepth", 0.58f },
                { "chorusMix", 0.44f }, { "reverbMix", 0.42f }, { "reverbDecay", 4.8f }, { "reverbSize", 1.32f }, { "reverbDamp", 5200.0f }
            }
        });

        // 3: Peak Acid Resonator
        presets.push_back({
            "Peak Acid Resonator", "Bass", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 0.0f }, { "wavePos", 0.12f },
                { "unisonVoices", 0.0f }, { "unisonDetune", 0.05f }, { "unisonSpread", 0.20f },
                { "osc2Mix", 0.15f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.0f },
                { "osc3Mix", 0.0f }, { "subMix", 0.45f }, { "subShape", 2.0f },
                { "filter1Model", 0.0f }, { "filterRouting", 0.0f },
                { "filter1Cutoff", 460.0f }, { "filter1Res", 0.78f }, { "filter1EnvAmt", 0.68f }, { "filter1Drive", 0.62f },
                { "filter2Mode", 0.0f }, { "filter2Cutoff", 9500.0f },
                { "vintageDrift", 0.18f }, { "voiceSpread", 0.15f },
                { "env1A", 0.003f }, { "env1D", 0.240f }, { "env1S", 0.45f }, { "env1R", 0.140f },
                { "env2A", 0.004f }, { "env2D", 0.210f }, { "env2S", 0.12f }, { "env2R", 0.150f },
                { "phaserMix", 0.30f }, { "phaserRate", 0.42f }, { "phaserDepth", 0.72f }, { "phaserFeedback", 0.52f },
                { "chorusMix", 0.08f }, { "delayMix", 0.16f }, { "delayTime", 280.0f },
                { "reverbMix", 0.12f }, { "reverbDecay", 1.3f },
                { "glueThresh", -14.0f }, { "glueRatio", 4.5f }, { "glueMakeup", 3.0f }
            }
        });

        // 4: Diva Poly-Mod Bell
        presets.push_back({
            "Diva Poly-Mod Bell", "Pluck", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 2.0f }, { "wavePos", 0.52f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.60f },
                { "osc2Mix", 0.30f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.0f },
                { "osc3Mix", 0.18f }, { "osc3Semi", 19.0f }, { "osc3Fine", 0.0f },
                { "subMix", 0.15f }, { "subShape", 0.0f },
                { "xmodOsc3Pitch", 0.24f }, { "xmodOsc3Wave", 0.18f }, { "xmodOsc3Filt", 0.15f },
                { "filter1Model", 1.0f }, { "filterRouting", 0.0f },
                { "filter1Cutoff", 4800.0f }, { "filter1Res", 0.25f }, { "filter1EnvAmt", 0.40f }, { "filter1Drive", 0.14f },
                { "vintageDrift", 0.36f }, { "voiceSpread", 0.70f },
                { "env1A", 0.002f }, { "env1D", 0.950f }, { "env1S", 0.18f }, { "env1R", 1.100f },
                { "env2A", 0.002f }, { "env2D", 0.420f }, { "env2S", 0.10f }, { "env2R", 0.650f },
                { "chorusMix", 0.28f }, { "delayMix", 0.34f }, { "delayTime", 410.0f }, { "delayFeedback", 0.44f },
                { "reverbMix", 0.36f }, { "reverbDecay", 3.6f }, { "reverbSize", 1.22f }
            }
        });

        // 5: Indigo Trance Pluck
        presets.push_back({
            "Indigo Trance Pluck", "Pluck", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 1.0f }, { "wavePos", 0.34f },
                { "unisonVoices", 3.0f }, { "unisonDetune", 0.31f }, { "unisonSpread", 0.92f },
                { "osc2Mix", 0.42f }, { "osc2Semi", 12.0f }, { "osc2Fine", -10.0f },
                { "osc3Mix", 0.28f }, { "osc3Semi", 0.0f }, { "osc3Fine", 12.0f },
                { "subMix", 0.22f },
                { "filter1Model", 0.0f }, { "filter1Cutoff", 980.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.66f }, { "filter1Drive", 0.24f },
                { "env1A", 0.002f }, { "env1D", 0.280f }, { "env1S", 0.14f }, { "env1R", 0.340f },
                { "env2A", 0.002f }, { "env2D", 0.230f }, { "env2S", 0.05f }, { "env2R", 0.260f },
                { "chorusMix", 0.32f }, { "delayMix", 0.36f }, { "delayTime", 375.0f }, { "delayFeedback", 0.48f },
                { "reverbMix", 0.34f }, { "reverbDecay", 3.8f }, { "reverbSize", 1.25f },
                { "glueThresh", -11.0f }, { "glueRatio", 3.2f }, { "glueMakeup", 2.0f }
            }
        });

        // 6: Blade Runner CS-80 Brass
        presets.push_back({
            "Blade Runner CS-80 Brass", "Brass", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "wavePos", 0.22f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.28f }, { "unisonSpread", 0.88f },
                { "osc2Mix", 0.52f }, { "osc2Semi", 0.0f }, { "osc2Fine", 13.0f },
                { "osc3Mix", 0.30f }, { "osc3Semi", -12.0f }, { "osc3Fine", -9.0f },
                { "subMix", 0.25f },
                { "filter1Model", 1.0f }, { "filterRouting", 0.0f },
                { "filter1Cutoff", 1150.0f }, { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.56f }, { "filter1Drive", 0.32f },
                { "filter2Mode", 2.0f }, { "filter2Cutoff", 140.0f }, { "filter2Res", 0.20f },
                { "vintageDrift", 0.68f }, { "voiceSpread", 0.78f },
                { "env1A", 0.140f }, { "env1D", 0.650f }, { "env1S", 0.84f }, { "env1R", 1.150f },
                { "env2A", 0.190f }, { "env2D", 0.850f }, { "env2S", 0.48f }, { "env2R", 0.900f },
                { "mod8Src", 9.0f }, { "mod8Dst", 9.0f }, { "mod8Amt", 0.45f },
                { "mod9Src", 9.0f }, { "mod9Dst", 1.0f }, { "mod9Amt", 0.04f },
                { "chorusMix", 0.42f }, { "delayMix", 0.26f }, { "delayTime", 480.0f },
                { "reverbMix", 0.52f }, { "reverbDecay", 6.4f }, { "reverbSize", 1.45f }, { "reverbDamp", 4800.0f }
            }
        });

        // 7: Subterranean Reese Bass
        presets.push_back({
            "Subterranean Reese Bass", "Bass", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "wavePos", 0.16f },
                { "unisonVoices", 3.0f }, { "unisonDetune", 0.38f }, { "unisonSpread", 0.65f },
                { "osc2Mix", 0.62f }, { "osc2Semi", -12.0f }, { "osc2Fine", -16.0f },
                { "osc3Mix", 0.35f }, { "osc3Semi", -12.0f }, { "osc3Fine", 15.0f },
                { "subMix", 0.55f }, { "subShape", 0.0f },
                { "filter1Model", 0.0f }, { "filter1Cutoff", 680.0f }, { "filter1Res", 0.30f }, { "filter1EnvAmt", 0.25f }, { "filter1Drive", 0.58f },
                { "vintageDrift", 0.25f }, { "voiceSpread", 0.35f },
                { "env1A", 0.015f }, { "env1D", 0.350f }, { "env1S", 0.92f }, { "env1R", 0.280f },
                { "phaserMix", 0.18f }, { "phaserRate", 0.18f }, { "phaserDepth", 0.48f },
                { "chorusMix", 0.22f }, { "delayMix", 0.0f }, { "reverbMix", 0.10f }, { "reverbDecay", 1.1f },
                { "glueThresh", -15.0f }, { "glueRatio", 5.0f }, { "glueMakeup", 3.5f }, { "limiterCeiling", -0.2f }
            }
        });

        // 8: Solaris Crystal Choir
        presets.push_back({
            "Solaris Crystal Choir", "Pad", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "wavePos", 0.68f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.95f },
                { "osc2Mix", 0.45f }, { "osc2Semi", 12.0f }, { "osc2Fine", 8.0f },
                { "osc3Mix", 0.38f }, { "osc3Semi", 7.0f }, { "osc3Fine", -7.0f },
                { "subMix", 0.18f }, { "noiseLevel", 0.08f }, { "noiseColor", 0.78f },
                { "filter1Model", 2.0f }, { "filterRouting", 2.0f },
                { "filter1Cutoff", 3600.0f }, { "filter1Res", 0.24f }, { "semMorph", 0.22f },
                { "filter2Mode", 1.0f }, { "filter2Cutoff", 2200.0f }, { "filter2Res", 0.35f }, { "f2Spread", 0.65f },
                { "env1A", 0.550f }, { "env1D", 1.400f }, { "env1S", 0.88f }, { "env1R", 1.900f },
                { "phaserMix", 0.22f }, { "phaserRate", 0.16f },
                { "chorusMix", 0.52f }, { "delayMix", 0.28f }, { "delayTime", 520.0f },
                { "reverbMix", 0.54f }, { "reverbDecay", 6.2f }, { "reverbSize", 1.42f }, { "reverbDamp", 7800.0f }
            }
        });

        // 9: Vector Pulse Arp
        presets.push_back({
            "Vector Pulse Arp", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 2.0f }, { "wavePos", 0.48f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.72f },
                { "osc2Mix", 0.40f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
                { "osc3Mix", 0.25f }, { "osc3Semi", -12.0f }, { "osc3Fine", -5.0f },
                { "filter1Model", 0.0f }, { "filter1Cutoff", 1850.0f }, { "filter1Res", 0.42f }, { "filter1EnvAmt", 0.48f }, { "filter1Drive", 0.26f },
                { "lfo1Wave", 5.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 12.0f },
                { "mod5Src", 4.0f }, { "mod5Dst", 2.0f }, { "mod5Amt", 0.42f },
                { "mod6Src", 4.0f }, { "mod6Dst", 9.0f }, { "mod6Amt", 0.26f },
                { "env1A", 0.003f }, { "env1D", 0.220f }, { "env1S", 0.25f }, { "env1R", 0.240f },
                { "delayMix", 0.38f }, { "delayTime", 330.0f }, { "delayFeedback", 0.46f },
                { "reverbMix", 0.26f }, { "reverbDecay", 2.6f }
            }
        });

        // 10: Jupiter Strings 1982
        presets.push_back({
            "Jupiter Strings 1982", "Pad", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "wavePos", 0.14f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.25f }, { "unisonSpread", 0.88f },
                { "osc2Mix", 0.50f }, { "osc2Semi", 12.0f }, { "osc2Fine", 10.0f },
                { "osc3Mix", 0.30f }, { "osc3Semi", 0.0f }, { "osc3Fine", -11.0f },
                { "filter1Model", 1.0f }, { "filter1Cutoff", 4600.0f }, { "filter1Res", 0.16f }, { "filter1EnvAmt", 0.18f },
                { "vintageDrift", 0.55f }, { "voiceSpread", 0.82f },
                { "env1A", 0.380f }, { "env1D", 0.900f }, { "env1S", 0.90f }, { "env1R", 1.350f },
                { "chorusMix", 0.62f }, { "chorusRate", 0.58f }, { "chorusDepth", 0.72f },
                { "delayMix", 0.14f }, { "reverbMix", 0.38f }, { "reverbDecay", 3.9f }, { "reverbSize", 1.25f }
            }
        });

        // 11: Prophet-5 Sync Lead
        presets.push_back({
            "Prophet-5 Sync Lead", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "wavePos", 0.30f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.50f },
                { "osc2Mix", 0.46f }, { "osc2Semi", 7.0f }, { "osc2Fine", 6.0f },
                { "osc3Mix", 0.22f }, { "osc3Semi", 12.0f }, { "osc3Fine", -4.0f },
                { "xmodEnv2Pitch", 0.32f }, { "xmodOsc3Filt", 0.18f },
                { "filter1Model", 0.0f }, { "filter1Cutoff", 2900.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.44f }, { "filter1Drive", 0.45f },
                { "vintageDrift", 0.42f }, { "voiceSpread", 0.40f },
                { "env1A", 0.005f }, { "env1D", 0.340f }, { "env1S", 0.80f }, { "env1R", 0.320f },
                { "env2A", 0.004f }, { "env2D", 0.180f }, { "env2S", 0.0f }, { "env2R", 0.180f },
                { "delayMix", 0.24f }, { "delayTime", 360.0f }, { "reverbMix", 0.22f }, { "reverbDecay", 2.1f },
                { "glueThresh", -12.0f }, { "glueRatio", 3.5f }, { "glueMakeup", 2.0f }
            }
        });

        // 12: Chroma Nebula Drone
        presets.push_back({
            "Chroma Nebula Drone", "FX / Atmos", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 2.0f }, { "wavePos", 0.55f },
                { "unisonVoices", 3.0f }, { "unisonDetune", 0.36f }, { "unisonSpread", 1.0f },
                { "osc2Mix", 0.48f }, { "osc2Semi", -12.0f }, { "osc2Fine", 16.0f },
                { "osc3Mix", 0.42f }, { "osc3Semi", 7.0f }, { "osc3Fine", -14.0f },
                { "subMix", 0.35f }, { "noiseLevel", 0.10f },
                { "filter1Model", 2.0f }, { "filterRouting", 1.0f },
                { "filter1Cutoff", 1900.0f }, { "filter1Res", 0.44f }, { "semMorph", 0.35f },
                { "filter2Mode", 1.0f }, { "filter2Cutoff", 1600.0f }, { "filter2Res", 0.48f }, { "f2Spread", 0.80f },
                { "lfo1Rate", 0.14f }, { "lfo2Rate", 0.09f }, { "lfo3Rate", 0.06f },
                { "mod5Src", 4.0f }, { "mod5Dst", 2.0f }, { "mod5Amt", 0.45f },
                { "mod6Src", 5.0f }, { "mod6Dst", 20.0f }, { "mod6Amt", 0.35f },
                { "mod7Src", 6.0f }, { "mod7Dst", 13.0f }, { "mod7Amt", 0.40f },
                { "env1A", 0.950f }, { "env1D", 1.800f }, { "env1S", 0.92f }, { "env1R", 2.600f },
                { "phaserMix", 0.36f }, { "phaserRate", 0.15f }, { "phaserDepth", 0.78f }, { "phaserFeedback", 0.55f },
                { "chorusMix", 0.46f }, { "delayMix", 0.35f }, { "delayTime", 640.0f }, { "delayFeedback", 0.56f },
                { "reverbMix", 0.62f }, { "reverbDecay", 8.5f }, { "reverbSize", 1.50f }
            }
        });

        // 13: Berlin School Seq Bass
        presets.push_back({
            "Berlin School Seq Bass", "Bass", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 1.0f }, { "wavePos", 0.24f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.45f },
                { "osc2Mix", 0.48f }, { "osc2Semi", -12.0f }, { "osc2Fine", 6.0f },
                { "subMix", 0.42f }, { "subShape", 1.0f },
                { "filter1Model", 0.0f }, { "filter1Cutoff", 540.0f }, { "filter1Res", 0.45f }, { "filter1EnvAmt", 0.62f }, { "filter1Drive", 0.36f },
                { "env1A", 0.002f }, { "env1D", 0.190f }, { "env1S", 0.22f }, { "env1R", 0.160f },
                { "env2A", 0.002f }, { "env2D", 0.175f }, { "env2S", 0.08f }, { "env2R", 0.150f },
                { "phaserMix", 0.20f }, { "phaserRate", 0.32f },
                { "delayMix", 0.24f }, { "delayTime", 250.0f }, { "delayFeedback", 0.35f },
                { "reverbMix", 0.16f }, { "reverbDecay", 1.6f },
                { "glueThresh", -13.0f }, { "glueRatio", 4.0f }, { "glueMakeup", 2.5f }
            }
        });

        // 14: Liquid Glass Keys
        presets.push_back({
            "Liquid Glass Keys", "Pluck", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 3.0f }, { "wavePos", 0.72f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.75f },
                { "osc2Mix", 0.36f }, { "osc2Semi", 12.0f }, { "osc2Fine", -6.0f },
                { "osc3Mix", 0.22f }, { "osc3Semi", 24.0f }, { "osc3Fine", 5.0f },
                { "filter1Model", 1.0f }, { "filter1Cutoff", 5200.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.32f },
                { "env1A", 0.004f }, { "env1D", 0.780f }, { "env1S", 0.32f }, { "env1R", 0.850f },
                { "phaserMix", 0.34f }, { "phaserRate", 0.38f }, { "phaserDepth", 0.68f },
                { "chorusMix", 0.40f }, { "delayMix", 0.26f }, { "delayTime", 440.0f },
                { "reverbMix", 0.38f }, { "reverbDecay", 3.4f }, { "reverbSize", 1.20f }
            }
        });

        // 15: Hyperion Analog Warmth
        presets.push_back({
            "Hyperion Analog Warmth", "Pad", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "wavePos", 0.30f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.80f },
                { "osc2Mix", 0.45f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
                { "osc3Mix", 0.35f }, { "osc3Semi", -12.0f }, { "osc3Fine", -8.0f },
                { "subMix", 0.25f },
                { "filter1Model", 0.0f }, { "filter1Cutoff", 2100.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.24f }, { "filter1Drive", 0.22f },
                { "vintageDrift", 0.60f }, { "voiceSpread", 0.72f },
                { "env1A", 0.320f }, { "env1D", 0.850f }, { "env1S", 0.84f }, { "env1R", 1.200f },
                { "chorusMix", 0.42f }, { "delayMix", 0.22f }, { "reverbMix", 0.36f }, { "reverbDecay", 3.5f },
                { "glueThresh", -11.0f }, { "glueRatio", 2.8f }, { "glueMakeup", 1.8f }
            }
        });

        // 16: Acid Matrix 303 Squelch
        presets.push_back({
            "Acid Matrix 303 Squelch", "Bass", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "wavePos", 0.05f },
                { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f },
                { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f }, { "subMix", 0.20f }, { "subShape", 2.0f },
                { "filter1Model", 0.0f }, { "filter1Cutoff", 380.0f }, { "filter1Res", 0.84f }, { "filter1EnvAmt", 0.76f }, { "filter1Drive", 0.68f },
                { "env1A", 0.002f }, { "env1D", 0.220f }, { "env1S", 0.15f }, { "env1R", 0.120f },
                { "env2A", 0.002f }, { "env2D", 0.190f }, { "env2S", 0.0f }, { "env2R", 0.120f },
                { "phaserMix", 0.26f }, { "phaserRate", 0.55f }, { "phaserDepth", 0.75f },
                { "delayMix", 0.22f }, { "delayTime", 270.0f }, { "reverbMix", 0.14f }, { "reverbDecay", 1.4f },
                { "glueThresh", -14.0f }, { "glueRatio", 4.5f }, { "glueMakeup", 3.0f }
            }
        });

        // 17: Midnight FM Electric Piano
        presets.push_back({
            "Midnight FM Electric Piano", "Pluck", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 1.0f }, { "wavePos", 0.38f },
                { "unisonVoices", 0.0f }, { "unisonDetune", 0.08f }, { "unisonSpread", 0.50f },
                { "osc2Mix", 0.25f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.0f },
                { "osc3Mix", 0.12f }, { "osc3Semi", 12.0f }, { "osc3Fine", 0.0f },
                { "xmodOsc3Pitch", 0.28f }, { "xmodOsc3Wave", 0.14f },
                { "filter1Model", 1.0f }, { "filter1Cutoff", 3800.0f }, { "filter1Res", 0.15f }, { "filter1EnvAmt", 0.38f },
                { "env1A", 0.003f }, { "env1D", 1.150f }, { "env1S", 0.24f }, { "env1R", 0.750f },
                { "env2A", 0.003f }, { "env2D", 0.360f }, { "env2S", 0.12f }, { "env2R", 0.450f },
                { "phaserMix", 0.22f }, { "phaserRate", 0.45f },
                { "chorusMix", 0.46f }, { "chorusRate", 0.60f }, { "chorusDepth", 0.65f },
                { "delayMix", 0.18f }, { "reverbMix", 0.28f }, { "reverbDecay", 2.5f }
            }
        });

        // 18: Event Horizon Dark Pad
        presets.push_back({
            "Event Horizon Dark Pad", "FX / Atmos", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "wavePos", 0.64f },
                { "unisonVoices", 3.0f }, { "unisonDetune", 0.32f }, { "unisonSpread", 0.96f },
                { "osc2Mix", 0.52f }, { "osc2Semi", -12.0f }, { "osc2Fine", -12.0f },
                { "osc3Mix", 0.40f }, { "osc3Semi", -24.0f }, { "osc3Fine", 11.0f },
                { "subMix", 0.48f }, { "subShape", 0.0f }, { "noiseLevel", 0.09f }, { "noiseColor", 0.25f },
                { "filter1Model", 0.0f }, { "filter1Cutoff", 920.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.22f }, { "filter1Drive", 0.35f },
                { "vintageDrift", 0.65f }, { "voiceSpread", 0.88f },
                { "env1A", 0.850f }, { "env1D", 1.600f }, { "env1S", 0.90f }, { "env1R", 2.400f },
                { "phaserMix", 0.28f }, { "phaserRate", 0.12f }, { "phaserDepth", 0.70f },
                { "chorusMix", 0.40f }, { "delayMix", 0.32f }, { "delayTime", 580.0f },
                { "reverbMix", 0.58f }, { "reverbDecay", 8.0f }, { "reverbSize", 1.48f }, { "reverbDamp", 3600.0f }
            }
        });

        // 19: Init Patch (Clean Saw)
        presets.push_back({
            "Init Patch (Clean Saw)", "Init", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "wavePos", 0.0f },
                { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f },
                { "osc2Mix", 0.0f }, { "osc2Semi", 0.0f }, { "osc2Fine", 0.0f },
                { "osc3Mix", 0.0f }, { "osc3Semi", 0.0f }, { "osc3Fine", 0.0f },
                { "subMix", 0.0f }, { "noiseLevel", 0.0f },
                { "filter1Model", 0.0f }, { "filterRouting", 0.0f },
                { "filter1Cutoff", 16000.0f }, { "filter1Res", 0.0f }, { "filter1EnvAmt", 0.0f }, { "filter1Drive", 0.0f },
                { "filter2Cutoff", 18000.0f }, { "filter2Res", 0.0f }, { "f2EnvAmt", 0.0f },
                { "vintageDrift", 0.0f }, { "voiceSpread", 0.0f },
                { "env1A", 0.005f }, { "env1D", 0.250f }, { "env1S", 1.0f }, { "env1R", 0.250f },
                { "phaserMix", 0.0f }, { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f },
                { "masterGain", 0.80f }, { "glueThresh", -6.0f }, { "glueRatio", 2.0f }, { "glueMakeup", 0.0f }, { "limiterCeiling", -0.3f }
            }
        });
    }

    std::vector<FactoryPreset> presets;
};

} // namespace Redtails::Synth
