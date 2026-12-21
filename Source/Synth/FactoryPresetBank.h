#pragma once
#include <JuceHeader.h>
#include <vector>
#include <map>
#include <algorithm>
#include "ArpeggiatorEngine.h"

namespace Redtails::Synth {

struct FactoryPreset {
    juce::String name;
    juce::String category;
    juce::String author { "Redtails Audio Lab" };
    std::map<juce::String, float> params;
};

} // namespace Redtails::Synth

#include "ExpandedFactoryPresets2.h"
#include "ExpandedFactoryPresets3.h"
#include "ExpandedFactoryPresets.h"
#include "MegaFactoryPresets.h"

namespace Redtails::Synth {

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

        // Legacy/Factory parity: if a preset mixes in Osc 3 without explicitly
        // specifying osc3_mode, enable Wavetable mode (6) so Osc 3 plays osc3Wave with independent tuning.
        if (preset.params.find("osc3_mode") == preset.params.end()) {
            const auto mixIt = preset.params.find("osc3Mix");
            if (mixIt != preset.params.end() && mixIt->second > 0.001f) {
                if (auto* modeParam = apvts.getParameter("osc3_mode")) {
                    const float norm = std::clamp(modeParam->convertTo0to1(6.0f), 0.0f, 1.0f);
                    modeParam->setValueNotifyingHost(norm);
                }
            }
        }
    }

private:
    void buildPresets() {
        presets.clear();
        presets.reserve(250);

        // =========================================================================
        // ORIGINAL 20 FACTORY PRESETS (Updated with per-osc waves & authentic mixes)
        // =========================================================================

        // 0: TI Cyber HyperSaw (Virus TI 3-Osc: HyperSaw + Classic Saw-Pulse + Fifth Chord)
        presets.push_back({
            "TI Cyber HyperSaw", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 14.0f }, { "wavePos", 0.25f },
                { "unisonVoices", 3.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.85f },
                { "osc2Mix", 0.35f }, { "osc2Semi", -12.0f }, { "osc2Fine", 14.0f },
                { "osc3Mix", 0.20f }, { "osc3Semi", 7.0f }, { "osc3Fine", -8.0f },
                { "subMix", 0.25f }, { "subShape", 0.0f }, { "noiseLevel", 0.05f },
                { "filter1Model", 6.0f }, { "filterRouting", 0.0f },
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

        // 1: Jupiter-8 Brass Ensemble (Authentic 2-VCO JP-8: Classic Saw + Brass Stack, Osc 3 muted)
        presets.push_back({
            "Jupiter-8 Brass Ensemble", "Brass", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.18f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.19f }, { "unisonSpread", 0.75f },
                { "osc2Mix", 0.62f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f },
                { "osc3Mix", 0.0f }, { "osc3Semi", -12.0f }, { "osc3Fine", -6.0f },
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

        // 2: Oberheim SEM Silk Pad (Authentic 2-VCO SEM: OB-6 Tri-Saw-Pulse + OB-Xa Warm Saw, Osc 3 muted)
        presets.push_back({
            "Oberheim SEM Silk Pad", "Pad", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 1.0f }, { "wavePos", 0.42f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.90f },
                { "osc2Mix", 0.56f }, { "osc2Semi", 0.0f }, { "osc2Fine", -11.0f },
                { "osc3Mix", 0.0f }, { "osc3Semi", 12.0f }, { "osc3Fine", 7.0f },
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

        // 3: Peak Acid Resonator (Peak Acid Squelch + Grit-Saw 5F, Osc 3 muted for tight mono acid)
        presets.push_back({
            "Peak Acid Resonator", "Bass", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 15.0f }, { "wavePos", 0.18f },
                { "unisonVoices", 0.0f }, { "unisonDetune", 0.05f }, { "unisonSpread", 0.20f },
                { "osc2Mix", 0.20f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.0f },
                { "osc3Mix", 0.0f }, { "subMix", 0.45f }, { "subShape", 2.0f },
                { "filter1Model", 9.0f }, { "filterRouting", 0.0f },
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

        // 4: Diva Poly-Mod Bell (Diva 3-Osc: Feedback Saw + JP8K Tri-Mod + Warm Sub-Tri X-Mod)
        presets.push_back({
            "Diva Poly-Mod Bell", "Pluck", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.52f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.60f },
                { "osc2Mix", 0.30f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.0f },
                { "osc3Mix", 0.18f }, { "osc3Semi", 19.0f }, { "osc3Fine", 0.0f },
                { "subMix", 0.15f }, { "subShape", 0.0f },
                { "xmodOsc3Pitch", 0.24f }, { "xmodOsc3Wave", 0.18f }, { "xmodOsc3Filt", 0.15f },
                { "filter1Model", 14.0f }, { "filterRouting", 0.0f },
                { "filter1Cutoff", 4800.0f }, { "filter1Res", 0.25f }, { "filter1EnvAmt", 0.40f }, { "filter1Drive", 0.14f },
                { "vintageDrift", 0.36f }, { "voiceSpread", 0.70f },
                { "env1A", 0.002f }, { "env1D", 0.950f }, { "env1S", 0.18f }, { "env1R", 1.100f },
                { "env2A", 0.002f }, { "env2D", 0.420f }, { "env2S", 0.10f }, { "env2R", 0.650f },
                { "chorusMix", 0.28f }, { "delayMix", 0.34f }, { "delayTime", 410.0f }, { "delayFeedback", 0.44f },
                { "reverbMix", 0.36f }, { "reverbDecay", 3.6f }, { "reverbSize", 1.22f }
            }
        });

        // 5: Indigo Trance Pluck (Virus TI 3-Osc: HyperSaw + Classic Saw-Pulse + Cyber Glass)
        presets.push_back({
            "Indigo Trance Pluck", "Pluck", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 15.0f }, { "wavePos", 0.34f },
                { "unisonVoices", 3.0f }, { "unisonDetune", 0.31f }, { "unisonSpread", 0.92f },
                { "osc2Mix", 0.42f }, { "osc2Semi", 12.0f }, { "osc2Fine", -10.0f },
                { "osc3Mix", 0.28f }, { "osc3Semi", 0.0f }, { "osc3Fine", 12.0f },
                { "subMix", 0.22f },
                { "filter1Model", 6.0f }, { "filter1Cutoff", 980.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.66f }, { "filter1Drive", 0.24f },
                { "env1A", 0.002f }, { "env1D", 0.280f }, { "env1S", 0.14f }, { "env1R", 0.340f },
                { "env2A", 0.002f }, { "env2D", 0.230f }, { "env2S", 0.05f }, { "env2R", 0.260f },
                { "chorusMix", 0.32f }, { "delayMix", 0.36f }, { "delayTime", 375.0f }, { "delayFeedback", 0.48f },
                { "reverbMix", 0.34f }, { "reverbDecay", 3.8f }, { "reverbSize", 1.25f },
                { "glueThresh", -11.0f }, { "glueRatio", 3.2f }, { "glueMakeup", 2.0f }
            }
        });

        // 6: Blade Runner CS-80 Brass (Authentic 2-Layer CS-80: OB-Xa Warm Saw + OB Brassy Pulse, Osc 3 muted)
        presets.push_back({
            "Blade Runner CS-80 Brass", "Brass", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 7.0f }, { "wavePos", 0.22f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.28f }, { "unisonSpread", 0.88f },
                { "osc2Mix", 0.58f }, { "osc2Semi", 0.0f }, { "osc2Fine", 13.0f },
                { "osc3Mix", 0.0f }, { "osc3Semi", -12.0f }, { "osc3Fine", -9.0f },
                { "subMix", 0.25f },
                { "filter1Model", 4.0f }, { "filterRouting", 0.0f },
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

        // 7: Subterranean Reese Bass (Diva Triple-VCO: Ladder Drive + Triple Saw + Sharktooth)
        presets.push_back({
            "Subterranean Reese Bass", "Bass", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.16f },
                { "unisonVoices", 3.0f }, { "unisonDetune", 0.38f }, { "unisonSpread", 0.65f },
                { "osc2Mix", 0.62f }, { "osc2Semi", -12.0f }, { "osc2Fine", -16.0f },
                { "osc3Mix", 0.35f }, { "osc3Semi", -12.0f }, { "osc3Fine", 15.0f },
                { "subMix", 0.55f }, { "subShape", 0.0f },
                { "filter1Model", 13.0f }, { "filter1Cutoff", 680.0f }, { "filter1Res", 0.30f }, { "filter1EnvAmt", 0.25f }, { "filter1Drive", 0.58f },
                { "vintageDrift", 0.25f }, { "voiceSpread", 0.35f },
                { "env1A", 0.015f }, { "env1D", 0.350f }, { "env1S", 0.92f }, { "env1R", 0.280f },
                { "phaserMix", 0.18f }, { "phaserRate", 0.18f }, { "phaserDepth", 0.48f },
                { "chorusMix", 0.22f }, { "delayMix", 0.0f }, { "reverbMix", 0.10f }, { "reverbDecay", 1.1f },
                { "glueThresh", -15.0f }, { "glueRatio", 5.0f }, { "glueMakeup", 3.5f }, { "limiterCeiling", -0.2f }
            }
        });

        // 8: Solaris Crystal Choir (Novation Peak 3-Osc: Glass Pad 5F + Formant Vox 5F + Shimmer 5F)
        presets.push_back({
            "Solaris Crystal Choir", "Pad", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 11.0f }, { "wavePos", 0.68f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.95f },
                { "osc2Mix", 0.45f }, { "osc2Semi", 12.0f }, { "osc2Fine", 8.0f },
                { "osc3Mix", 0.38f }, { "osc3Semi", 7.0f }, { "osc3Fine", -7.0f },
                { "subMix", 0.18f }, { "noiseLevel", 0.08f }, { "noiseColor", 0.78f },
                { "filter1Model", 11.0f }, { "filterRouting", 2.0f },
                { "filter1Cutoff", 3600.0f }, { "filter1Res", 0.24f }, { "semMorph", 0.22f },
                { "filter2Mode", 1.0f }, { "filter2Cutoff", 2200.0f }, { "filter2Res", 0.35f }, { "f2Spread", 0.65f },
                { "env1A", 0.550f }, { "env1D", 1.400f }, { "env1S", 0.88f }, { "env1R", 1.900f },
                { "phaserMix", 0.22f }, { "phaserRate", 0.16f },
                { "chorusMix", 0.52f }, { "delayMix", 0.28f }, { "delayTime", 520.0f },
                { "reverbMix", 0.54f }, { "reverbDecay", 6.2f }, { "reverbSize", 1.42f }, { "reverbDamp", 7800.0f }
            }
        });

        // 9: Vector Pulse Arp (Virus TI 3-Osc: Hard Sync Sweep + Classic Saw-Pulse + Sub-Octave Saw)
        presets.push_back({
            "Vector Pulse Arp", "Arp / Seq", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 9.0f }, { "wavePos", 0.48f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.72f },
                { "osc2Mix", 0.40f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
                { "osc3Mix", 0.25f }, { "osc3Semi", -12.0f }, { "osc3Fine", -5.0f },
                { "filter1Model", 6.0f }, { "filter1Cutoff", 1850.0f }, { "filter1Res", 0.42f }, { "filter1EnvAmt", 0.48f }, { "filter1Drive", 0.26f },
                { "lfo1Wave", 5.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 12.0f },
                { "mod5Src", 4.0f }, { "mod5Dst", 2.0f }, { "mod5Amt", 0.42f },
                { "mod6Src", 4.0f }, { "mod6Dst", 9.0f }, { "mod6Amt", 0.26f },
                { "env1A", 0.003f }, { "env1D", 0.220f }, { "env1S", 0.25f }, { "env1R", 0.240f },
                { "delayMix", 0.38f }, { "delayTime", 330.0f }, { "delayFeedback", 0.46f },
                { "reverbMix", 0.26f }, { "reverbDecay", 2.6f }
            }
        });

        // 10: Jupiter Strings 1982 (Authentic 2-VCO JP-8: Classic Saw + PWM Sweep, Osc 3 muted)
        presets.push_back({
            "Jupiter Strings 1982", "Pad", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.14f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.25f }, { "unisonSpread", 0.88f },
                { "osc2Mix", 0.56f }, { "osc2Semi", 12.0f }, { "osc2Fine", 10.0f },
                { "osc3Mix", 0.0f }, { "osc3Semi", 0.0f }, { "osc3Fine", -11.0f },
                { "filter1Model", 1.0f }, { "filter1Cutoff", 4600.0f }, { "filter1Res", 0.16f }, { "filter1EnvAmt", 0.18f },
                { "vintageDrift", 0.55f }, { "voiceSpread", 0.82f },
                { "env1A", 0.380f }, { "env1D", 0.900f }, { "env1S", 0.90f }, { "env1R", 1.350f },
                { "chorusMix", 0.62f }, { "chorusRate", 0.58f }, { "chorusDepth", 0.72f },
                { "delayMix", 0.14f }, { "reverbMix", 0.38f }, { "reverbDecay", 3.9f }, { "reverbSize", 1.25f }
            }
        });

        // 11: Prophet-5 Sync Lead (Authentic 2-VCO Prophet-5: Sync Sweep + CEM3340 Saw, Osc 3 silent Poly-Mod)
        presets.push_back({
            "Prophet-5 Sync Lead", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.30f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.50f },
                { "osc2Mix", 0.52f }, { "osc2Semi", 7.0f }, { "osc2Fine", 6.0f },
                { "osc3Mix", 0.0f }, { "osc3Semi", 12.0f }, { "osc3Fine", -4.0f },
                { "xmodEnv2Pitch", 0.32f }, { "xmodOsc3Filt", 0.18f },
                { "filter1Model", 3.0f }, { "filter1Cutoff", 2900.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.44f }, { "filter1Drive", 0.45f },
                { "vintageDrift", 0.42f }, { "voiceSpread", 0.40f },
                { "env1A", 0.005f }, { "env1D", 0.340f }, { "env1S", 0.80f }, { "env1R", 0.320f },
                { "env2A", 0.004f }, { "env2D", 0.180f }, { "env2S", 0.0f }, { "env2R", 0.180f },
                { "delayMix", 0.24f }, { "delayTime", 360.0f }, { "reverbMix", 0.22f }, { "reverbDecay", 2.1f },
                { "glueThresh", -12.0f }, { "glueRatio", 3.5f }, { "glueMakeup", 2.0f }
            }
        });

        // 12: Chroma Nebula Drone (Novation Peak 3-Osc: Grit-Saw 5F + Chord Fifths + Shimmer 5F)
        presets.push_back({
            "Chroma Nebula Drone", "FX / Atmos", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 11.0f }, { "wavePos", 0.55f },
                { "unisonVoices", 3.0f }, { "unisonDetune", 0.36f }, { "unisonSpread", 1.0f },
                { "osc2Mix", 0.48f }, { "osc2Semi", -12.0f }, { "osc2Fine", 16.0f },
                { "osc3Mix", 0.42f }, { "osc3Semi", 7.0f }, { "osc3Fine", -14.0f },
                { "subMix", 0.35f }, { "noiseLevel", 0.10f },
                { "filter1Model", 11.0f }, { "filterRouting", 1.0f },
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

        // 13: Berlin School Seq Bass (Diva Moog 2-VCO + Sub: Triple Saw + Moog Pulse, Osc 3 muted)
        presets.push_back({
            "Berlin School Seq Bass", "Bass", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.24f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.45f },
                { "osc2Mix", 0.48f }, { "osc2Semi", -12.0f }, { "osc2Fine", 6.0f },
                { "osc3Mix", 0.0f },
                { "subMix", 0.42f }, { "subShape", 1.0f },
                { "filter1Model", 13.0f }, { "filter1Cutoff", 540.0f }, { "filter1Res", 0.45f }, { "filter1EnvAmt", 0.62f }, { "filter1Drive", 0.36f },
                { "env1A", 0.002f }, { "env1D", 0.190f }, { "env1S", 0.22f }, { "env1R", 0.160f },
                { "env2A", 0.002f }, { "env2D", 0.175f }, { "env2S", 0.08f }, { "env2R", 0.150f },
                { "phaserMix", 0.20f }, { "phaserRate", 0.32f },
                { "delayMix", 0.24f }, { "delayTime", 250.0f }, { "delayFeedback", 0.35f },
                { "reverbMix", 0.16f }, { "reverbDecay", 1.6f },
                { "glueThresh", -13.0f }, { "glueRatio", 4.0f }, { "glueMakeup", 2.5f }
            }
        });

        // 14: Liquid Glass Keys (Virus TI 3-Osc: Digital Bell + Cyber Glass + Phase Distort)
        presets.push_back({
            "Liquid Glass Keys", "Keys", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 10.0f }, { "wavePos", 0.72f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.75f },
                { "osc2Mix", 0.36f }, { "osc2Semi", 12.0f }, { "osc2Fine", -6.0f },
                { "osc3Mix", 0.22f }, { "osc3Semi", 24.0f }, { "osc3Fine", 5.0f },
                { "filter1Model", 7.0f }, { "filter1Cutoff", 5200.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.32f },
                { "env1A", 0.004f }, { "env1D", 0.780f }, { "env1S", 0.32f }, { "env1R", 0.850f },
                { "phaserMix", 0.34f }, { "phaserRate", 0.38f }, { "phaserDepth", 0.68f },
                { "chorusMix", 0.40f }, { "delayMix", 0.26f }, { "delayTime", 440.0f },
                { "reverbMix", 0.38f }, { "reverbDecay", 3.4f }, { "reverbSize", 1.20f }
            }
        });

        // 15: Hyperion Analog Warmth (Authentic 2-VCO JP-8: PWM Sweep + Dual Saw Detune, Osc 3 muted)
        presets.push_back({
            "Hyperion Analog Warmth", "Pad", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.30f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.80f },
                { "osc2Mix", 0.54f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
                { "osc3Mix", 0.0f }, { "osc3Semi", -12.0f }, { "osc3Fine", -8.0f },
                { "subMix", 0.25f },
                { "filter1Model", 0.0f }, { "filter1Cutoff", 2100.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.24f }, { "filter1Drive", 0.22f },
                { "vintageDrift", 0.60f }, { "voiceSpread", 0.72f },
                { "env1A", 0.320f }, { "env1D", 0.850f }, { "env1S", 0.84f }, { "env1R", 1.200f },
                { "chorusMix", 0.42f }, { "delayMix", 0.22f }, { "reverbMix", 0.36f }, { "reverbDecay", 3.5f },
                { "glueThresh", -11.0f }, { "glueRatio", 2.8f }, { "glueMakeup", 1.8f }
            }
        });

        // 16: Acid Matrix 303 Squelch (Authentic 1-VCO TB-303: TI Acid Resonant, Osc 2 & 3 muted)
        presets.push_back({
            "Acid Matrix 303 Squelch", "Bass", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.10f },
                { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f },
                { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f }, { "subMix", 0.20f }, { "subShape", 2.0f },
                { "filter1Model", 6.0f }, { "filter1Cutoff", 380.0f }, { "filter1Res", 0.84f }, { "filter1EnvAmt", 0.76f }, { "filter1Drive", 0.68f },
                { "env1A", 0.002f }, { "env1D", 0.220f }, { "env1S", 0.15f }, { "env1R", 0.120f },
                { "env2A", 0.002f }, { "env2D", 0.190f }, { "env2S", 0.0f }, { "env2R", 0.120f },
                { "phaserMix", 0.26f }, { "phaserRate", 0.55f }, { "phaserDepth", 0.75f },
                { "delayMix", 0.22f }, { "delayTime", 270.0f }, { "reverbMix", 0.14f }, { "reverbDecay", 1.4f },
                { "glueThresh", -14.0f }, { "glueRatio", 4.5f }, { "glueMakeup", 3.0f }
            }
        });

        // 17: Midnight FM Electric Piano (Peak 3-Osc: Oxford Sine + Metallic FM 5F + Harmonics 5F)
        presets.push_back({
            "Midnight FM Electric Piano", "Keys", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 1.0f }, { "wavePos", 0.38f },
                { "unisonVoices", 0.0f }, { "unisonDetune", 0.08f }, { "unisonSpread", 0.50f },
                { "osc2Mix", 0.25f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.0f },
                { "osc3Mix", 0.12f }, { "osc3Semi", 12.0f }, { "osc3Fine", 0.0f },
                { "xmodOsc3Pitch", 0.28f }, { "xmodOsc3Wave", 0.14f },
                { "filter1Model", 10.0f }, { "filter1Cutoff", 3800.0f }, { "filter1Res", 0.15f }, { "filter1EnvAmt", 0.38f },
                { "env1A", 0.003f }, { "env1D", 1.150f }, { "env1S", 0.24f }, { "env1R", 0.750f },
                { "env2A", 0.003f }, { "env2D", 0.360f }, { "env2S", 0.12f }, { "env2R", 0.450f },
                { "phaserMix", 0.22f }, { "phaserRate", 0.45f },
                { "chorusMix", 0.46f }, { "chorusRate", 0.60f }, { "chorusDepth", 0.65f },
                { "delayMix", 0.18f }, { "reverbMix", 0.28f }, { "reverbDecay", 2.5f }
            }
        });

        // 18: Event Horizon Dark Pad (Diva 3-Osc: Hollow Square + Tape Saturate + Warm Sub-Tri)
        presets.push_back({
            "Event Horizon Dark Pad", "FX / Atmos", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.64f },
                { "unisonVoices", 3.0f }, { "unisonDetune", 0.32f }, { "unisonSpread", 0.96f },
                { "osc2Mix", 0.52f }, { "osc2Semi", -12.0f }, { "osc2Fine", -12.0f },
                { "osc3Mix", 0.40f }, { "osc3Semi", -24.0f }, { "osc3Fine", 11.0f },
                { "subMix", 0.48f }, { "subShape", 0.0f }, { "noiseLevel", 0.09f }, { "noiseColor", 0.25f },
                { "filter1Model", 13.0f }, { "filter1Cutoff", 920.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.22f }, { "filter1Drive", 0.35f },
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
                { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.0f },
                { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f },
                { "osc2Mix", 0.0f }, { "osc2Semi", 0.0f }, { "osc2Fine", 0.0f },
                { "osc3Mix", 0.0f }, { "osc3Semi", 0.0f }, { "osc3Fine", 0.0f },
                { "subMix", 0.0f }, { "noiseLevel", 0.0f },
                { "filter1Model", 6.0f }, { "filterRouting", 0.0f },
                { "filter1Cutoff", 16000.0f }, { "filter1Res", 0.0f }, { "filter1EnvAmt", 0.0f }, { "filter1Drive", 0.0f },
                { "filter2Cutoff", 18000.0f }, { "filter2Res", 0.0f }, { "f2EnvAmt", 0.0f },
                { "vintageDrift", 0.0f }, { "voiceSpread", 0.0f },
                { "env1A", 0.005f }, { "env1D", 0.250f }, { "env1S", 1.0f }, { "env1R", 0.250f },
                { "phaserMix", 0.0f }, { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f },
                { "masterGain", 0.80f }, { "glueThresh", -6.0f }, { "glueRatio", 2.0f }, { "glueMakeup", 0.0f }, { "limiterCeiling", -0.3f }
            }
        });

        // =========================================================================
        // EXPANSION: 50 NEW FACTORY PRESETS (Indices 20..69, 10 per Synth Bank)
        // =========================================================================

        // --- BANK 0: ACCESS VIRUS TI / TI2 (20..29) ---

        // 20: TI Euphoria Trance Anthem
        presets.push_back({
            "TI Euphoria Trance Anthem", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 14.0f }, { "wavePos", 0.40f },
                { "unisonVoices", 3.0f }, { "unisonDetune", 0.34f }, { "unisonSpread", 0.95f },
                { "osc2Mix", 0.50f }, { "osc2Semi", 12.0f }, { "osc2Fine", -12.0f },
                { "osc3Mix", 0.26f }, { "osc3Semi", 0.0f }, { "osc3Fine", 10.0f },
                { "subMix", 0.20f }, { "noiseLevel", 0.06f }, { "noiseColor", 0.85f },
                { "filter1Model", 6.0f }, { "filter1Cutoff", 4600.0f }, { "filter1Res", 0.18f }, { "filter1EnvAmt", 0.32f }, { "filter1Drive", 0.24f },
                { "env1A", 0.006f }, { "env1D", 0.300f }, { "env1S", 0.85f }, { "env1R", 0.450f },
                { "chorusMix", 0.42f }, { "delayMix", 0.30f }, { "delayTime", 375.0f }, { "delayFeedback", 0.42f },
                { "reverbMix", 0.36f }, { "reverbDecay", 4.2f }, { "reverbSize", 1.30f },
                { "glueThresh", -11.0f }, { "glueRatio", 3.5f }, { "glueMakeup", 2.0f }
            }
        });

        // 21: TI Spectral Choir Pad
        presets.push_back({
            "TI Spectral Choir Pad", "Pad", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 15.0f }, { "wavePos", 0.45f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.92f },
                { "osc2Mix", 0.46f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f },
                { "osc3Mix", 0.30f }, { "osc3Semi", 12.0f }, { "osc3Fine", -8.0f },
                { "filter1Model", 8.0f }, { "filter1Cutoff", 3100.0f }, { "filter1Res", 0.24f }, { "semMorph", 0.25f },
                { "lfo2Rate", 0.18f }, { "mod5Src", 5.0f }, { "mod5Dst", 2.0f }, { "mod5Amt", 0.38f },
                { "env1A", 0.580f }, { "env1D", 1.200f }, { "env1S", 0.88f }, { "env1R", 1.800f },
                { "chorusMix", 0.50f }, { "delayMix", 0.26f }, { "delayTime", 480.0f },
                { "reverbMix", 0.52f }, { "reverbDecay", 5.8f }, { "reverbSize", 1.40f }
            }
        });

        // 22: TI Deep House Organ
        presets.push_back({
            "TI Deep House Organ", "Keys", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.55f },
                { "unisonVoices", 0.0f }, { "unisonDetune", 0.06f }, { "unisonSpread", 0.40f },
                { "osc2Mix", 0.42f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.0f },
                { "osc3Mix", 0.18f }, { "osc3Semi", 19.0f }, { "osc3Fine", -3.0f },
                { "filter1Model", 6.0f }, { "filter1Cutoff", 2400.0f }, { "filter1Res", 0.16f }, { "filter1EnvAmt", 0.42f },
                { "env1A", 0.002f }, { "env1D", 0.340f }, { "env1S", 0.28f }, { "env1R", 0.220f },
                { "env2A", 0.002f }, { "env2D", 0.180f }, { "env2S", 0.12f }, { "env2R", 0.180f },
                { "chorusMix", 0.36f }, { "delayMix", 0.22f }, { "delayTime", 340.0f },
                { "reverbMix", 0.24f }, { "reverbDecay", 2.1f }
            }
        });

        // 23: TI Industrial Ring Bass
        presets.push_back({
            "TI Industrial Ring Bass", "Bass", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 11.0f }, { "wavePos", 0.62f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.35f },
                { "osc2Mix", 0.55f }, { "osc2Semi", -12.0f }, { "osc2Fine", -6.0f },
                { "osc3Mix", 0.22f }, { "osc3Semi", 0.0f }, { "osc3Fine", 8.0f },
                { "subMix", 0.48f }, { "subShape", 1.0f },
                { "filter1Model", 6.0f }, { "filter1Cutoff", 820.0f }, { "filter1Res", 0.44f }, { "filter1EnvAmt", 0.54f }, { "filter1Drive", 0.65f },
                { "env1A", 0.003f }, { "env1D", 0.280f }, { "env1S", 0.65f }, { "env1R", 0.180f },
                { "env2A", 0.003f }, { "env2D", 0.220f }, { "env2S", 0.18f }, { "env2R", 0.160f },
                { "phaserMix", 0.18f }, { "reverbMix", 0.12f }, { "reverbDecay", 1.2f },
                { "glueThresh", -14.0f }, { "glueRatio", 4.5f }, { "glueMakeup", 3.0f }
            }
        });

        // 24: TI Phase Distort Pluck
        presets.push_back({
            "TI Phase Distort Pluck", "Pluck", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.60f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.70f },
                { "osc2Mix", 0.34f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.0f },
                { "osc3Mix", 0.20f }, { "osc3Semi", 0.0f }, { "osc3Fine", -6.0f },
                { "filter1Model", 7.0f }, { "filter1Cutoff", 1600.0f }, { "filter1Res", 0.26f }, { "filter1EnvAmt", 0.58f },
                { "env1A", 0.002f }, { "env1D", 0.320f }, { "env1S", 0.16f }, { "env1R", 0.420f },
                { "env2A", 0.002f }, { "env2D", 0.240f }, { "env2S", 0.08f }, { "env2R", 0.280f },
                { "chorusMix", 0.28f }, { "delayMix", 0.32f }, { "delayTime", 360.0f }, { "reverbMix", 0.28f }, { "reverbDecay", 2.8f }
            }
        });

        // 25: TI Hollow Reed Solo
        presets.push_back({
            "TI Hollow Reed Solo", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 1.0f }, { "wavePos", 0.44f },
                { "unisonVoices", 0.0f }, { "unisonDetune", 0.05f }, { "unisonSpread", 0.30f },
                { "osc2Mix", 0.32f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.0f },
                { "osc3Mix", 0.18f }, { "osc3Semi", 12.0f }, { "osc3Fine", -4.0f },
                { "filter1Model", 7.0f }, { "filter1Cutoff", 2600.0f }, { "filter1Res", 0.30f }, { "filter1EnvAmt", 0.34f },
                { "env1A", 0.025f }, { "env1D", 0.400f }, { "env1S", 0.82f }, { "env1R", 0.320f },
                { "chorusMix", 0.24f }, { "delayMix", 0.24f }, { "delayTime", 410.0f }, { "reverbMix", 0.30f }, { "reverbDecay", 2.9f }
            }
        });

        // 26: TI Bit-Crush Glitch Arp
        presets.push_back({
            "TI Bit-Crush Glitch Arp", "Arp / Seq", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.58f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.15f }, { "unisonSpread", 0.80f },
                { "osc2Mix", 0.38f }, { "osc2Semi", 12.0f }, { "osc2Fine", -7.0f },
                { "osc3Mix", 0.24f }, { "osc3Semi", -12.0f }, { "osc3Fine", 7.0f },
                { "filter1Model", 6.0f }, { "filter1Cutoff", 2100.0f }, { "filter1Res", 0.46f }, { "filter1EnvAmt", 0.52f }, { "filter1Drive", 0.38f },
                { "lfo1Wave", 5.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 12.0f },
                { "mod5Src", 4.0f }, { "mod5Dst", 2.0f }, { "mod5Amt", 0.50f },
                { "env1A", 0.002f }, { "env1D", 0.180f }, { "env1S", 0.18f }, { "env1R", 0.200f },
                { "delayMix", 0.36f }, { "delayTime", 300.0f }, { "delayFeedback", 0.48f }, { "reverbMix", 0.22f }
            }
        });

        // 27: TI Sub-Octave Techno Bass
        presets.push_back({
            "TI Sub-Octave Techno Bass", "Bass", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.28f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.30f },
                { "osc2Mix", 0.46f }, { "osc2Semi", -12.0f }, { "osc2Fine", 5.0f },
                { "osc3Mix", 0.22f }, { "osc3Semi", 0.0f }, { "osc3Fine", -6.0f },
                { "subMix", 0.50f }, { "subShape", 0.0f },
                { "filter1Model", 6.0f }, { "filter1Cutoff", 520.0f }, { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.48f },
                { "env1A", 0.002f }, { "env1D", 0.240f }, { "env1S", 0.35f }, { "env1R", 0.160f },
                { "env2A", 0.002f }, { "env2D", 0.200f }, { "env2S", 0.10f }, { "env2R", 0.140f },
                { "reverbMix", 0.10f }, { "glueThresh", -14.0f }, { "glueRatio", 4.5f }, { "glueMakeup", 3.0f }
            }
        });

        // 28: TI Fifth Chord Stab
        presets.push_back({
            "TI Fifth Chord Stab", "Pluck", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 14.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.48f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.85f },
                { "osc2Mix", 0.44f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f },
                { "osc3Mix", 0.30f }, { "osc3Semi", -12.0f }, { "osc3Fine", -8.0f },
                { "filter1Model", 6.0f }, { "filter1Cutoff", 1100.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.62f }, { "filter1Drive", 0.30f },
                { "env1A", 0.003f }, { "env1D", 0.260f }, { "env1S", 0.18f }, { "env1R", 0.320f },
                { "env2A", 0.003f }, { "env2D", 0.220f }, { "env2S", 0.08f }, { "env2R", 0.240f },
                { "chorusMix", 0.30f }, { "delayMix", 0.34f }, { "delayTime", 375.0f }, { "delayFeedback", 0.44f },
                { "reverbMix", 0.32f }, { "reverbDecay", 3.2f }
            }
        });

        // 29: TI Cyber Glass Atmos
        presets.push_back({
            "TI Cyber Glass Atmos", "FX / Atmos", "Redtails Audio Lab",
            {
                { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 6.0f }, { "wavePos", 0.66f },
                { "unisonVoices", 3.0f }, { "unisonDetune", 0.30f }, { "unisonSpread", 1.0f },
                { "osc2Mix", 0.45f }, { "osc2Semi", 12.0f }, { "osc2Fine", 11.0f },
                { "osc3Mix", 0.38f }, { "osc3Semi", -12.0f }, { "osc3Fine", -10.0f },
                { "noiseLevel", 0.08f }, { "noiseColor", 0.80f },
                { "filter1Model", 8.0f }, { "filter1Cutoff", 3800.0f }, { "filter1Res", 0.30f }, { "semMorph", 0.30f },
                { "lfo1Rate", 0.12f }, { "mod5Src", 4.0f }, { "mod5Dst", 2.0f }, { "mod5Amt", 0.48f },
                { "env1A", 0.850f }, { "env1D", 1.600f }, { "env1S", 0.90f }, { "env1R", 2.400f },
                { "phaserMix", 0.32f }, { "chorusMix", 0.48f }, { "delayMix", 0.38f }, { "delayTime", 560.0f },
                { "reverbMix", 0.60f }, { "reverbDecay", 7.8f }, { "reverbSize", 1.48f }
            }
        });

        // --- BANK 1: ROLAND JUPITER-8 (30..39, Authentic 2-VCO architecture) ---

        // 30: JP-8 Cross-Mod Metallic Lead
        presets.push_back({
            "JP-8 Cross-Mod Metallic Lead", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.52f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.55f },
                { "osc2Mix", 0.50f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
                { "osc3Mix", 0.0f },
                { "filter1Model", 1.0f }, { "filter1Cutoff", 3400.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.45f }, { "filter1Drive", 0.25f },
                { "vintageDrift", 0.52f }, { "voiceSpread", 0.50f },
                { "env1A", 0.006f }, { "env1D", 0.380f }, { "env1S", 0.78f }, { "env1R", 0.380f },
                { "chorusMix", 0.34f }, { "delayMix", 0.26f }, { "delayTime", 380.0f }, { "reverbMix", 0.26f }, { "reverbDecay", 2.5f }
            }
        });

        // 31: JP-8 Sync Screamer
        presets.push_back({
            "JP-8 Sync Screamer", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.36f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.45f },
                { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.0f },
                { "osc3Mix", 0.0f }, { "xmodEnv2Pitch", 0.28f },
                { "filter1Model", 0.0f }, { "filter1Cutoff", 3100.0f }, { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.48f }, { "filter1Drive", 0.40f },
                { "vintageDrift", 0.46f },
                { "env1A", 0.004f }, { "env1D", 0.320f }, { "env1S", 0.82f }, { "env1R", 0.280f },
                { "env2A", 0.004f }, { "env2D", 0.210f }, { "env2S", 0.0f }, { "env2R", 0.180f },
                { "delayMix", 0.24f }, { "reverbMix", 0.22f }
            }
        });

        // 32: JP-8 Funky Sub Bass
        presets.push_back({
            "JP-8 Funky Sub Bass", "Bass", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.25f },
                { "unisonVoices", 0.0f }, { "unisonDetune", 0.06f }, { "unisonSpread", 0.20f },
                { "osc2Mix", 0.52f }, { "osc2Semi", -12.0f }, { "osc2Fine", 5.0f },
                { "osc3Mix", 0.0f }, { "subMix", 0.40f }, { "subShape", 1.0f },
                { "filter1Model", 0.0f }, { "filter1Cutoff", 560.0f }, { "filter1Res", 0.40f }, { "filter1EnvAmt", 0.65f }, { "filter1Drive", 0.34f },
                { "vintageDrift", 0.38f },
                { "env1A", 0.003f }, { "env1D", 0.240f }, { "env1S", 0.42f }, { "env1R", 0.160f },
                { "env2A", 0.003f }, { "env2D", 0.200f }, { "env2S", 0.12f }, { "env2R", 0.150f },
                { "chorusMix", 0.18f }, { "reverbMix", 0.10f },
                { "glueThresh", -13.0f }, { "glueRatio", 4.0f }, { "glueMakeup", 2.5f }
            }
        });

        // 33: JP-8 Synthwave Oct-Saw
        presets.push_back({
            "JP-8 Synthwave Oct-Saw", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.42f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.82f },
                { "osc2Mix", 0.56f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.0f },
                { "osc3Mix", 0.0f }, { "subMix", 0.25f },
                { "filter1Model", 1.0f }, { "filter1Cutoff", 2800.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.42f }, { "filter1Drive", 0.22f },
                { "vintageDrift", 0.54f }, { "voiceSpread", 0.68f },
                { "env1A", 0.010f }, { "env1D", 0.420f }, { "env1S", 0.80f }, { "env1R", 0.460f },
                { "chorusMix", 0.54f }, { "delayMix", 0.28f }, { "delayTime", 400.0f }, { "reverbMix", 0.34f }, { "reverbDecay", 3.4f }
            }
        });

        // 34: JP-8 Velvet Triangle Keys
        presets.push_back({
            "JP-8 Velvet Triangle Keys", "Keys", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.28f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.65f },
                { "osc2Mix", 0.44f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.0f },
                { "osc3Mix", 0.0f },
                { "filter1Model", 1.0f }, { "filter1Cutoff", 2400.0f }, { "filter1Res", 0.14f }, { "filter1EnvAmt", 0.34f },
                { "vintageDrift", 0.48f }, { "voiceSpread", 0.60f },
                { "env1A", 0.008f }, { "env1D", 0.850f }, { "env1S", 0.38f }, { "env1R", 0.720f },
                { "chorusMix", 0.46f }, { "delayMix", 0.20f }, { "reverbMix", 0.32f }, { "reverbDecay", 2.8f }
            }
        });

        // 35: JP-8 Narrow Pulse Arp
        presets.push_back({
            "JP-8 Narrow Pulse Arp", "Arp / Seq", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.20f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.60f },
                { "osc2Mix", 0.48f }, { "osc2Semi", 12.0f }, { "osc2Fine", -7.0f },
                { "osc3Mix", 0.0f },
                { "filter1Model", 0.0f }, { "filter1Cutoff", 1500.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.55f },
                { "vintageDrift", 0.40f },
                { "env1A", 0.003f }, { "env1D", 0.210f }, { "env1S", 0.18f }, { "env1R", 0.220f },
                { "env2A", 0.003f }, { "env2D", 0.180f }, { "env2S", 0.06f }, { "env2R", 0.180f },
                { "chorusMix", 0.36f }, { "delayMix", 0.34f }, { "delayTime", 330.0f }, { "reverbMix", 0.24f }
            }
        });

        // 36: JP-8 Pure Sine Bell Pad
        presets.push_back({
            "JP-8 Pure Sine Bell Pad", "Pad", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.22f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.88f },
                { "osc2Mix", 0.38f }, { "osc2Semi", 12.0f }, { "osc2Fine", 8.0f },
                { "osc3Mix", 0.0f },
                { "filter1Model", 1.0f }, { "filter1Cutoff", 3800.0f }, { "filter1Res", 0.15f },
                { "vintageDrift", 0.50f }, { "voiceSpread", 0.78f },
                { "env1A", 0.420f }, { "env1D", 1.100f }, { "env1S", 0.85f }, { "env1R", 1.600f },
                { "chorusMix", 0.52f }, { "delayMix", 0.24f }, { "reverbMix", 0.48f }, { "reverbDecay", 5.2f }
            }
        });

        // 37: JP-8 Saw-to-Square Poly
        presets.push_back({
            "JP-8 Saw-to-Square Poly", "Brass", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.46f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.76f },
                { "osc2Mix", 0.56f }, { "osc2Semi", 0.0f }, { "osc2Fine", -9.0f },
                { "osc3Mix", 0.0f },
                { "filter1Model", 0.0f }, { "filter1Cutoff", 1750.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.48f }, { "filter1Drive", 0.24f },
                { "vintageDrift", 0.54f }, { "voiceSpread", 0.66f },
                { "env1A", 0.028f }, { "env1D", 0.480f }, { "env1S", 0.76f }, { "env1R", 0.420f },
                { "chorusMix", 0.44f }, { "reverbMix", 0.30f }, { "reverbDecay", 3.0f }
            }
        });

        // 38: JP-8 Cross-Mod Sci-Fi FX
        presets.push_back({
            "JP-8 Cross-Mod Sci-Fi FX", "FX / Atmos", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 9.0f }, { "wavePos", 0.70f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.32f }, { "unisonSpread", 0.96f },
                { "osc2Mix", 0.58f }, { "osc2Semi", 7.0f }, { "osc2Fine", 14.0f },
                { "osc3Mix", 0.0f },
                { "filter1Model", 2.0f }, { "filter1Cutoff", 2200.0f }, { "filter1Res", 0.52f }, { "semMorph", 0.40f },
                { "lfo1Rate", 0.22f }, { "mod5Src", 4.0f }, { "mod5Dst", 2.0f }, { "mod5Amt", 0.55f },
                { "env1A", 0.650f }, { "env1D", 1.400f }, { "env1S", 0.88f }, { "env1R", 2.200f },
                { "phaserMix", 0.38f }, { "delayMix", 0.40f }, { "delayTime", 520.0f }, { "reverbMix", 0.56f }, { "reverbDecay", 7.0f }
            }
        });

        // 39: JP-8 Tokyo 1984 Pluck
        presets.push_back({
            "JP-8 Tokyo 1984 Pluck", "Pluck", "Redtails Audio Lab",
            {
                { "osc1Bank", 1.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.34f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.72f },
                { "osc2Mix", 0.48f }, { "osc2Semi", 12.0f }, { "osc2Fine", 8.0f },
                { "osc3Mix", 0.0f },
                { "filter1Model", 1.0f }, { "filter1Cutoff", 1350.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.58f },
                { "vintageDrift", 0.48f },
                { "env1A", 0.003f }, { "env1D", 0.300f }, { "env1S", 0.14f }, { "env1R", 0.360f },
                { "env2A", 0.003f }, { "env2D", 0.220f }, { "env2S", 0.06f }, { "env2R", 0.260f },
                { "chorusMix", 0.48f }, { "delayMix", 0.30f }, { "delayTime", 360.0f }, { "reverbMix", 0.32f }, { "reverbDecay", 3.1f }
            }
        });

        // --- BANK 2: SEQUENTIAL / OBERHEIM (40..49) ---

        // 40: OB-Xa Jump Brass
        presets.push_back({
            "OB-Xa Jump Brass", "Brass", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 7.0f }, { "wavePos", 0.18f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.85f },
                { "osc2Mix", 0.62f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.0f },
                { "osc3Mix", 0.0f },
                { "filter1Model", 2.0f }, { "filter1Cutoff", 2400.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.42f }, { "filter1Drive", 0.28f },
                { "vintageDrift", 0.60f }, { "voiceSpread", 0.75f },
                { "env1A", 0.014f }, { "env1D", 0.420f }, { "env1S", 0.86f }, { "env1R", 0.420f },
                { "env2A", 0.018f }, { "env2D", 0.380f }, { "env2S", 0.52f }, { "env2R", 0.380f },
                { "chorusMix", 0.36f }, { "reverbMix", 0.28f }, { "reverbDecay", 2.6f },
                { "glueThresh", -11.0f }, { "glueRatio", 3.2f }, { "glueMakeup", 2.0f }
            }
        });

        // 41: Prophet-5 Poly-Mod Keys
        presets.push_back({
            "Prophet-5 Poly-Mod Keys", "Keys", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.44f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.60f },
                { "osc2Mix", 0.46f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.0f },
                { "osc3Mix", 0.0f },
                { "filter1Model", 3.0f }, { "filter1Cutoff", 2600.0f }, { "filter1Res", 0.26f }, { "filter1EnvAmt", 0.44f },
                { "vintageDrift", 0.52f }, { "voiceSpread", 0.65f },
                { "env1A", 0.005f }, { "env1D", 0.720f }, { "env1S", 0.36f }, { "env1R", 0.680f },
                { "chorusMix", 0.34f }, { "delayMix", 0.24f }, { "reverbMix", 0.30f }, { "reverbDecay", 2.8f }
            }
        });

        // 42: Prophet-VS Vector Bell
        presets.push_back({
            "Prophet-VS Vector Bell", "Pluck", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.56f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.78f },
                { "osc2Mix", 0.42f }, { "osc2Semi", 12.0f }, { "osc2Fine", -6.0f },
                { "osc3Mix", 0.28f }, { "osc3Semi", 0.0f }, { "osc3Fine", 8.0f },
                { "filter1Model", 4.0f }, { "filter1Cutoff", 4800.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.36f },
                { "env1A", 0.004f }, { "env1D", 0.920f }, { "env1S", 0.26f }, { "env1R", 1.100f },
                { "chorusMix", 0.44f }, { "delayMix", 0.32f }, { "delayTime", 440.0f }, { "reverbMix", 0.42f }, { "reverbDecay", 4.0f }
            }
        });

        // 43: Prophet-VS Vector Choir
        presets.push_back({
            "Prophet-VS Vector Choir", "Pad", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.50f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.94f },
                { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f },
                { "osc3Mix", 0.32f }, { "osc3Semi", 12.0f }, { "osc3Fine", -9.0f },
                { "filter1Model", 2.0f }, { "filter1Cutoff", 3400.0f }, { "filter1Res", 0.20f },
                { "lfo2Rate", 0.16f }, { "mod5Src", 5.0f }, { "mod5Dst", 2.0f }, { "mod5Amt", 0.42f },
                { "env1A", 0.520f }, { "env1D", 1.300f }, { "env1S", 0.88f }, { "env1R", 1.750f },
                { "chorusMix", 0.50f }, { "delayMix", 0.28f }, { "reverbMix", 0.50f }, { "reverbDecay", 5.4f }
            }
        });

        // 44: OB-Xa Hollow Pulse Pad
        presets.push_back({
            "OB-Xa Hollow Pulse Pad", "Pad", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.46f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.90f },
                { "osc2Mix", 0.54f }, { "osc2Semi", 0.0f }, { "osc2Fine", -10.0f },
                { "osc3Mix", 0.0f },
                { "filter1Model", 2.0f }, { "filter1Cutoff", 2100.0f }, { "filter1Res", 0.26f }, { "semMorph", 0.15f },
                { "vintageDrift", 0.58f }, { "voiceSpread", 0.82f },
                { "env1A", 0.460f }, { "env1D", 1.100f }, { "env1S", 0.86f }, { "env1R", 1.550f },
                { "phaserMix", 0.26f }, { "chorusMix", 0.46f }, { "reverbMix", 0.44f }, { "reverbDecay", 4.6f }
            }
        });

        // 45: CEM3340 Punchy Bass
        presets.push_back({
            "CEM3340 Punchy Bass", "Bass", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.30f },
                { "unisonVoices", 0.0f }, { "unisonDetune", 0.05f }, { "unisonSpread", 0.25f },
                { "osc2Mix", 0.52f }, { "osc2Semi", -12.0f }, { "osc2Fine", 5.0f },
                { "osc3Mix", 0.0f }, { "subMix", 0.40f }, { "subShape", 1.0f },
                { "filter1Model", 3.0f }, { "filter1Cutoff", 520.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.66f }, { "filter1Drive", 0.42f },
                { "vintageDrift", 0.34f },
                { "env1A", 0.002f }, { "env1D", 0.230f }, { "env1S", 0.38f }, { "env1R", 0.150f },
                { "env2A", 0.002f }, { "env2D", 0.190f }, { "env2S", 0.10f }, { "env2R", 0.140f },
                { "reverbMix", 0.10f }, { "glueThresh", -14.0f }, { "glueRatio", 4.2f }, { "glueMakeup", 2.8f }
            }
        });

        // 46: P5 PWM Electro Arp
        presets.push_back({
            "P5 PWM Electro Arp", "Arp / Seq", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.40f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.65f },
                { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
                { "osc3Mix", 0.0f },
                { "filter1Model", 3.0f }, { "filter1Cutoff", 1650.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.54f },
                { "lfo1Rate", 0.65f }, { "mod5Src", 4.0f }, { "mod5Dst", 2.0f }, { "mod5Amt", 0.40f },
                { "env1A", 0.002f }, { "env1D", 0.210f }, { "env1S", 0.20f }, { "env1R", 0.220f },
                { "delayMix", 0.34f }, { "delayTime", 340.0f }, { "reverbMix", 0.24f }
            }
        });

        // 47: Prophet-VS Digital Organ
        presets.push_back({
            "Prophet-VS Digital Organ", "Keys", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.52f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.10f }, { "unisonSpread", 0.60f },
                { "osc2Mix", 0.34f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.0f },
                { "osc3Mix", 0.22f }, { "osc3Semi", -12.0f }, { "osc3Fine", -4.0f },
                { "filter1Model", 4.0f }, { "filter1Cutoff", 4200.0f }, { "filter1Res", 0.18f },
                { "env1A", 0.004f }, { "env1D", 0.450f }, { "env1S", 0.78f }, { "env1R", 0.350f },
                { "chorusMix", 0.42f }, { "delayMix", 0.20f }, { "reverbMix", 0.30f }, { "reverbDecay", 2.8f }
            }
        });

        // 48: OB Dual-Saw Arena Lead
        presets.push_back({
            "OB Dual-Saw Arena Lead", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 14.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.38f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.80f },
                { "osc2Mix", 0.54f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.0f },
                { "osc3Mix", 0.0f },
                { "filter1Model", 2.0f }, { "filter1Cutoff", 3400.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.40f }, { "filter1Drive", 0.32f },
                { "vintageDrift", 0.52f },
                { "env1A", 0.008f }, { "env1D", 0.360f }, { "env1S", 0.84f }, { "env1R", 0.400f },
                { "chorusMix", 0.38f }, { "delayMix", 0.28f }, { "delayTime", 390.0f }, { "reverbMix", 0.32f }, { "reverbDecay", 3.4f }
            }
        });

        // 49: Prophet-VS Celestial Strings
        presets.push_back({
            "Prophet-VS Celestial Strings", "Pad", "Redtails Audio Lab",
            {
                { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 7.0f }, { "wavePos", 0.62f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.95f },
                { "osc2Mix", 0.44f }, { "osc2Semi", 12.0f }, { "osc2Fine", 8.0f },
                { "osc3Mix", 0.36f }, { "osc3Semi", -12.0f }, { "osc3Fine", -9.0f },
                { "filter1Model", 4.0f }, { "filter1Cutoff", 4400.0f }, { "filter1Res", 0.18f },
                { "env1A", 0.500f }, { "env1D", 1.200f }, { "env1S", 0.90f }, { "env1R", 1.850f },
                { "chorusMix", 0.56f }, { "delayMix", 0.24f }, { "reverbMix", 0.52f }, { "reverbDecay", 5.8f }
            }
        });

        // --- BANK 3: NOVATION PEAK / SUMMIT (50..59, 3-Osc Oxford FPGA) ---

        // 50: Peak West-Coast TriFold
        presets.push_back({
            "Peak West-Coast TriFold", "Pluck", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.58f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.65f },
                { "osc2Mix", 0.40f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.0f },
                { "osc3Mix", 0.26f }, { "osc3Semi", -12.0f }, { "osc3Fine", -4.0f },
                { "filter1Model", 10.0f }, { "filter1Cutoff", 2400.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.52f },
                { "env1A", 0.003f }, { "env1D", 0.420f }, { "env1S", 0.18f }, { "env1R", 0.500f },
                { "env2A", 0.003f }, { "env2D", 0.300f }, { "env2S", 0.10f }, { "env2R", 0.360f },
                { "delayMix", 0.34f }, { "delayTime", 380.0f }, { "reverbMix", 0.34f }, { "reverbDecay", 3.4f }
            }
        });

        // 51: Peak Sub-Growl Neuro Bass
        presets.push_back({
            "Peak Sub-Growl Neuro Bass", "Bass", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.64f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.32f }, { "unisonSpread", 0.55f },
                { "osc2Mix", 0.54f }, { "osc2Semi", 0.0f }, { "osc2Fine", -14.0f },
                { "osc3Mix", 0.32f }, { "osc3Semi", -12.0f }, { "osc3Fine", 12.0f },
                { "subMix", 0.55f }, { "subShape", 0.0f },
                { "filter1Model", 9.0f }, { "filter1Cutoff", 740.0f }, { "filter1Res", 0.42f }, { "filter1EnvAmt", 0.48f }, { "filter1Drive", 0.68f },
                { "env1A", 0.006f }, { "env1D", 0.320f }, { "env1S", 0.86f }, { "env1R", 0.220f },
                { "phaserMix", 0.24f }, { "reverbMix", 0.10f },
                { "glueThresh", -15.0f }, { "glueRatio", 5.0f }, { "glueMakeup", 3.5f }
            }
        });

        // 52: Peak Oxford Digital Brass
        presets.push_back({
            "Peak Oxford Digital Brass", "Brass", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 1.0f }, { "wavePos", 0.46f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.78f },
                { "osc2Mix", 0.46f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
                { "osc3Mix", 0.26f }, { "osc3Semi", -12.0f }, { "osc3Fine", -6.0f },
                { "filter1Model", 10.0f }, { "filter1Cutoff", 1900.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.50f }, { "filter1Drive", 0.26f },
                { "env1A", 0.035f }, { "env1D", 0.450f }, { "env1S", 0.80f }, { "env1R", 0.460f },
                { "chorusMix", 0.40f }, { "delayMix", 0.18f }, { "reverbMix", 0.32f }, { "reverbDecay", 3.1f }
            }
        });

        // 53: Peak Lo-Fi Tape Keys
        presets.push_back({
            "Peak Lo-Fi Tape Keys", "Keys", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 14.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 9.0f }, { "wavePos", 0.36f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.68f },
                { "osc2Mix", 0.50f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
                { "osc3Mix", 0.24f }, { "osc3Semi", 12.0f }, { "osc3Fine", -8.0f },
                { "noiseLevel", 0.07f }, { "noiseColor", 0.35f },
                { "filter1Model", 9.0f }, { "filter1Cutoff", 1850.0f }, { "filter1Res", 0.18f }, { "filter1EnvAmt", 0.28f },
                { "vintageDrift", 0.72f }, { "voiceSpread", 0.62f },
                { "env1A", 0.008f }, { "env1D", 0.780f }, { "env1S", 0.34f }, { "env1R", 0.650f },
                { "chorusMix", 0.48f }, { "delayMix", 0.22f }, { "reverbMix", 0.34f }, { "reverbDecay", 2.9f }
            }
        });

        // 54: Peak Formant Vox Pad
        presets.push_back({
            "Peak Formant Vox Pad", "Pad", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 3.0f }, { "wavePos", 0.52f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.94f },
                { "osc2Mix", 0.46f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f },
                { "osc3Mix", 0.34f }, { "osc3Semi", 12.0f }, { "osc3Fine", -9.0f },
                { "filter1Model", 11.0f }, { "filter1Cutoff", 2900.0f }, { "filter1Res", 0.26f }, { "semMorph", 0.24f },
                { "lfo2Rate", 0.15f }, { "mod5Src", 5.0f }, { "mod5Dst", 2.0f }, { "mod5Amt", 0.44f },
                { "env1A", 0.550f }, { "env1D", 1.300f }, { "env1S", 0.88f }, { "env1R", 1.850f },
                { "chorusMix", 0.50f }, { "delayMix", 0.28f }, { "reverbMix", 0.54f }, { "reverbDecay", 6.0f }
            }
        });

        // 55: Peak Reso Saw Lead
        presets.push_back({
            "Peak Reso Saw Lead", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.48f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.80f },
                { "osc2Mix", 0.46f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f },
                { "osc3Mix", 0.24f }, { "osc3Semi", -12.0f }, { "osc3Fine", -7.0f },
                { "filter1Model", 9.0f }, { "filter1Cutoff", 3200.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.44f }, { "filter1Drive", 0.36f },
                { "env1A", 0.005f }, { "env1D", 0.340f }, { "env1S", 0.82f }, { "env1R", 0.360f },
                { "chorusMix", 0.32f }, { "delayMix", 0.28f }, { "delayTime", 375.0f }, { "reverbMix", 0.28f }
            }
        });

        // 56: Peak Hollow Square Bell
        presets.push_back({
            "Peak Hollow Square Bell", "Pluck", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 11.0f }, { "wavePos", 0.60f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.72f },
                { "osc2Mix", 0.36f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.0f },
                { "osc3Mix", 0.22f }, { "osc3Semi", 24.0f }, { "osc3Fine", -5.0f },
                { "filter1Model", 10.0f }, { "filter1Cutoff", 4600.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.36f },
                { "env1A", 0.002f }, { "env1D", 0.880f }, { "env1S", 0.20f }, { "env1R", 1.050f },
                { "chorusMix", 0.36f }, { "delayMix", 0.34f }, { "delayTime", 420.0f }, { "reverbMix", 0.40f }, { "reverbDecay", 3.8f }
            }
        });

        // 57: Peak Chord Fifths Arp
        presets.push_back({
            "Peak Chord Fifths Arp", "Arp / Seq", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.50f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.78f },
                { "osc2Mix", 0.42f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
                { "osc3Mix", 0.28f }, { "osc3Semi", 12.0f }, { "osc3Fine", -6.0f },
                { "filter1Model", 9.0f }, { "filter1Cutoff", 1700.0f }, { "filter1Res", 0.30f }, { "filter1EnvAmt", 0.52f },
                { "env1A", 0.002f }, { "env1D", 0.240f }, { "env1S", 0.16f }, { "env1R", 0.280f },
                { "delayMix", 0.36f }, { "delayTime", 350.0f }, { "delayFeedback", 0.46f }, { "reverbMix", 0.30f }
            }
        });

        // 58: Peak Shimmer Horizon
        presets.push_back({
            "Peak Shimmer Horizon", "FX / Atmos", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 10.0f }, { "wavePos", 0.72f },
                { "unisonVoices", 3.0f }, { "unisonDetune", 0.30f }, { "unisonSpread", 1.0f },
                { "osc2Mix", 0.48f }, { "osc2Semi", 12.0f }, { "osc2Fine", 10.0f },
                { "osc3Mix", 0.40f }, { "osc3Semi", -12.0f }, { "osc3Fine", -11.0f },
                { "noiseLevel", 0.08f }, { "noiseColor", 0.85f },
                { "filter1Model", 11.0f }, { "filter1Cutoff", 4200.0f }, { "filter1Res", 0.24f },
                { "lfo1Rate", 0.10f }, { "mod5Src", 4.0f }, { "mod5Dst", 2.0f }, { "mod5Amt", 0.45f },
                { "env1A", 0.900f }, { "env1D", 1.700f }, { "env1S", 0.92f }, { "env1R", 2.600f },
                { "chorusMix", 0.54f }, { "delayMix", 0.38f }, { "delayTime", 580.0f },
                { "reverbMix", 0.64f }, { "reverbDecay", 8.4f }, { "reverbSize", 1.50f }
            }
        });

        // 59: Peak Metallic FM Perc
        presets.push_back({
            "Peak Metallic FM Perc", "Pluck", "Redtails Audio Lab",
            {
                { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 14.0f }, { "wavePos", 0.66f },
                { "unisonVoices", 0.0f }, { "unisonDetune", 0.06f }, { "unisonSpread", 0.40f },
                { "osc2Mix", 0.38f }, { "osc2Semi", 7.0f }, { "osc2Fine", 6.0f },
                { "osc3Mix", 0.24f }, { "osc3Semi", 19.0f }, { "osc3Fine", -5.0f },
                { "filter1Model", 10.0f }, { "filter1Cutoff", 2800.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.56f },
                { "env1A", 0.002f }, { "env1D", 0.220f }, { "env1S", 0.08f }, { "env1R", 0.260f },
                { "env2A", 0.002f }, { "env2D", 0.160f }, { "env2S", 0.04f }, { "env2R", 0.180f },
                { "delayMix", 0.30f }, { "delayTime", 310.0f }, { "reverbMix", 0.28f }
            }
        });

        // --- BANK 4: U-HE DIVA CIRCUIT (60..69) ---

        // 60: Diva Minimoog 3-VCO Bass
        presets.push_back({
            "Diva Minimoog 3-VCO Bass", "Bass", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.22f },
                { "unisonVoices", 0.0f }, { "unisonDetune", 0.05f }, { "unisonSpread", 0.15f },
                { "osc2Mix", 0.56f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
                { "osc3Mix", 0.48f }, { "osc3Semi", -12.0f }, { "osc3Fine", -5.0f },
                { "filter1Model", 13.0f }, { "filter1Cutoff", 480.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.68f }, { "filter1Drive", 0.56f },
                { "vintageDrift", 0.44f },
                { "env1A", 0.002f }, { "env1D", 0.260f }, { "env1S", 0.48f }, { "env1R", 0.160f },
                { "env2A", 0.002f }, { "env2D", 0.220f }, { "env2S", 0.12f }, { "env2R", 0.150f },
                { "reverbMix", 0.08f }, { "glueThresh", -14.0f }, { "glueRatio", 4.5f }, { "glueMakeup", 3.0f }
            }
        });

        // 61: Diva Juno-106 Chorus Pad
        presets.push_back({
            "Diva Juno-106 Chorus Pad", "Pad", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 7.0f }, { "wavePos", 0.38f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.78f },
                { "osc2Mix", 0.45f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.0f },
                { "osc3Mix", 0.0f }, { "subMix", 0.35f }, { "subShape", 1.0f },
                { "filter1Model", 14.0f }, { "filter1Cutoff", 2400.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.26f },
                { "vintageDrift", 0.30f }, { "voiceSpread", 0.70f },
                { "env1A", 0.280f }, { "env1D", 0.900f }, { "env1S", 0.86f }, { "env1R", 1.250f },
                { "chorusMix", 0.72f }, { "chorusRate", 0.54f }, { "chorusDepth", 0.78f },
                { "reverbMix", 0.38f }, { "reverbDecay", 3.8f }
            }
        });

        // 62: Diva JP8K SuperSaw Anthem
        presets.push_back({
            "Diva JP8K SuperSaw Anthem", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 9.0f }, { "wavePos", 0.56f },
                { "unisonVoices", 3.0f }, { "unisonDetune", 0.34f }, { "unisonSpread", 0.96f },
                { "osc2Mix", 0.44f }, { "osc2Semi", 12.0f }, { "osc2Fine", -10.0f },
                { "osc3Mix", 0.0f }, { "subMix", 0.22f },
                { "filter1Model", 13.0f }, { "filter1Cutoff", 4800.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.32f }, { "filter1Drive", 0.26f },
                { "env1A", 0.006f }, { "env1D", 0.320f }, { "env1S", 0.84f }, { "env1R", 0.440f },
                { "chorusMix", 0.44f }, { "delayMix", 0.30f }, { "delayTime", 375.0f }, { "reverbMix", 0.38f }, { "reverbDecay", 4.2f },
                { "glueThresh", -11.0f }, { "glueRatio", 3.5f }, { "glueMakeup", 2.0f }
            }
        });

        // 63: Diva MS-20 Ring Lead
        presets.push_back({
            "Diva MS-20 Ring Lead", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.58f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.50f },
                { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
                { "osc3Mix", 0.0f },
                { "filter1Model", 13.0f }, { "filter1Cutoff", 2200.0f }, { "filter1Res", 0.58f }, { "filter1EnvAmt", 0.46f }, { "filter1Drive", 0.62f },
                { "vintageDrift", 0.48f },
                { "env1A", 0.004f }, { "env1D", 0.300f }, { "env1S", 0.80f }, { "env1R", 0.260f },
                { "delayMix", 0.24f }, { "reverbMix", 0.20f }
            }
        });

        // 64: Diva Sharktooth Funk Lead
        presets.push_back({
            "Diva Sharktooth Funk Lead", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.34f },
                { "unisonVoices", 0.0f }, { "unisonDetune", 0.06f }, { "unisonSpread", 0.25f },
                { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.0f },
                { "osc3Mix", 0.30f }, { "osc3Semi", -12.0f }, { "osc3Fine", -5.0f },
                { "filter1Model", 13.0f }, { "filter1Cutoff", 1600.0f }, { "filter1Res", 0.42f }, { "filter1EnvAmt", 0.54f }, { "filter1Drive", 0.44f },
                { "vintageDrift", 0.42f },
                { "env1A", 0.004f }, { "env1D", 0.280f }, { "env1S", 0.76f }, { "env1R", 0.240f },
                { "chorusMix", 0.22f }, { "delayMix", 0.22f }, { "reverbMix", 0.20f }
            }
        });

        // 65: Diva Tape Saturate Brass
        presets.push_back({
            "Diva Tape Saturate Brass", "Brass", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 1.0f }, { "wavePos", 0.46f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.80f },
                { "osc2Mix", 0.52f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.0f },
                { "osc3Mix", 0.28f }, { "osc3Semi", -12.0f }, { "osc3Fine", -8.0f },
                { "filter1Model", 13.0f }, { "filter1Cutoff", 1550.0f }, { "filter1Res", 0.26f }, { "filter1EnvAmt", 0.50f }, { "filter1Drive", 0.42f },
                { "vintageDrift", 0.62f }, { "voiceSpread", 0.72f },
                { "env1A", 0.042f }, { "env1D", 0.460f }, { "env1S", 0.82f }, { "env1R", 0.480f },
                { "chorusMix", 0.42f }, { "reverbMix", 0.30f }, { "reverbDecay", 3.0f }
            }
        });

        // 66: Diva VCO Sync Solo
        presets.push_back({
            "Diva VCO Sync Solo", "Lead", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 14.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.42f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.48f },
                { "osc2Mix", 0.46f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.0f },
                { "osc3Mix", 0.0f }, { "xmodEnv2Pitch", 0.30f },
                { "filter1Model", 13.0f }, { "filter1Cutoff", 2800.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.46f }, { "filter1Drive", 0.50f },
                { "vintageDrift", 0.46f },
                { "env1A", 0.004f }, { "env1D", 0.320f }, { "env1S", 0.80f }, { "env1R", 0.300f },
                { "env2A", 0.004f }, { "env2D", 0.200f }, { "env2S", 0.0f }, { "env2R", 0.180f },
                { "delayMix", 0.26f }, { "reverbMix", 0.24f }
            }
        });

        // 67: Diva JP8K Tri-Mod Pluck
        presets.push_back({
            "Diva JP8K Tri-Mod Pluck", "Pluck", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 10.0f }, { "wavePos", 0.52f },
                { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.84f },
                { "osc2Mix", 0.42f }, { "osc2Semi", 12.0f }, { "osc2Fine", 8.0f },
                { "osc3Mix", 0.0f },
                { "filter1Model", 14.0f }, { "filter1Cutoff", 1500.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.58f },
                { "env1A", 0.002f }, { "env1D", 0.290f }, { "env1S", 0.14f }, { "env1R", 0.340f },
                { "env2A", 0.002f }, { "env2D", 0.220f }, { "env2S", 0.06f }, { "env2R", 0.240f },
                { "chorusMix", 0.36f }, { "delayMix", 0.34f }, { "delayTime", 360.0f }, { "reverbMix", 0.34f }, { "reverbDecay", 3.4f }
            }
        });

        // 68: Diva Juno DCO Arp
        presets.push_back({
            "Diva Juno DCO Arp", "Arp / Seq", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f }, { "wavePos", 0.30f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.65f },
                { "osc2Mix", 0.44f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.0f },
                { "osc3Mix", 0.0f }, { "subMix", 0.30f }, { "subShape", 1.0f },
                { "filter1Model", 14.0f }, { "filter1Cutoff", 1450.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.56f },
                { "env1A", 0.002f }, { "env1D", 0.210f }, { "env1S", 0.18f }, { "env1R", 0.220f },
                { "chorusMix", 0.60f }, { "delayMix", 0.30f }, { "delayTime", 340.0f }, { "reverbMix", 0.26f }
            }
        });

        // 69: Diva Warm Sub-Tri Keys
        presets.push_back({
            "Diva Warm Sub-Tri Keys", "Keys", "Redtails Audio Lab",
            {
                { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 15.0f }, { "wavePos", 0.40f },
                { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.70f },
                { "osc2Mix", 0.40f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.0f },
                { "osc3Mix", 0.22f }, { "osc3Semi", 0.0f }, { "osc3Fine", -7.0f },
                { "filter1Model", 13.0f }, { "filter1Cutoff", 2200.0f }, { "filter1Res", 0.18f }, { "filter1EnvAmt", 0.34f }, { "filter1Drive", 0.24f },
                { "vintageDrift", 0.56f }, { "voiceSpread", 0.65f },
                { "env1A", 0.006f }, { "env1D", 0.820f }, { "env1S", 0.36f }, { "env1R", 0.750f },
                { "phaserMix", 0.20f }, { "chorusMix", 0.44f }, { "delayMix", 0.22f }, { "reverbMix", 0.34f }, { "reverbDecay", 3.0f }
            }
        });

        // =========================================================================
        // EXPANDED FACTORY BANKS (+180 Presets -> 250 Total Factory Library)
        // =========================================================================
        appendExpandedFactoryPresets(presets);
        appendExpandedFactoryPresets2(presets);
        appendExpandedFactoryPresets3(presets);
        appendMegaFactoryPresets(presets);

        for (auto& preset : presets) {
            auto mode = preset.params.find("arpMode");
            if (mode == preset.params.end())
                continue;

            int legacyMode = 0;
            int extensionMode = 0;
            mapCanonicalArpModeToParameters(static_cast<int>(mode->second), legacyMode, extensionMode);
            mode->second = static_cast<float>(legacyMode);
            preset.params["arpModeExtended"] = static_cast<float>(extensionMode);
        }
    }

    std::vector<FactoryPreset> presets;
};

} // namespace Redtails::Synth
