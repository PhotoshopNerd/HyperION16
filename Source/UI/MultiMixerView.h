#pragma once
#include <JuceHeader.h>
#include <array>
#include <functional>
#include <algorithm>
#include <map>
#include <vector>
#include "CyberThemeEngine.h"
#include "../Synth/MultiTimbralEngine.h"
#include "../Synth/PresetManager.h"

namespace Redtails::UI {

// Virus TI2-Inspired 16-Part Multi-Timbral Mixer, Key/Velocity Split & Transpose View
class MultiMixerView : public juce::Component {
public:
    enum class StripPage { Mixer = 0, Zones = 1 };

    // Callbacks wired by PluginEditor for per-part patch selection & .h16m Multi Save/Load
    std::function<std::vector<Redtails::Synth::PresetManager::PresetEntry>()> getAllPresets;
    std::function<void(int partIndex, const juce::String& presetId)> onPartPatchSelected;
    std::function<void(int partIndex)> onOpenPresetBrowserForPart;
    std::function<void()> onLoadMultiClicked;
    std::function<void()> onSaveMultiClicked;
    std::function<juce::String()> getMultiName;

    MultiMixerView(Redtails::Synth::MultiTimbralEngine& engineRef,
                   CyberThemeEngine& themeRef,
                   std::function<void(int)> onSelectEditPart)
        : engine(engineRef),
          themeEngine(themeRef),
          onPartSelected(std::move(onSelectEditPart))
    {
        // ---- Sub-Header Bar (Mixer vs. Key/Vel Zones toggle) ----
        mixerPageBtn.setButtonText("MIXER");
        mixerPageBtn.onClick = [this] { setStripPage(StripPage::Mixer); };
        addAndMakeVisible(mixerPageBtn);

        zonesPageBtn.setButtonText("KEY / VEL ZONES");
        zonesPageBtn.onClick = [this] { setStripPage(StripPage::Zones); };
        addAndMakeVisible(zonesPageBtn);

        loadMultiBtn.setButtonText("LOAD .H16M");
        loadMultiBtn.onClick = [this] {
            if (onLoadMultiClicked)
                onLoadMultiClicked();
        };
        addAndMakeVisible(loadMultiBtn);

        saveMultiBtn.setButtonText("SAVE .H16M");
        saveMultiBtn.getProperties().set("secondaryAccent", true);
        saveMultiBtn.onClick = [this] {
            if (onSaveMultiClicked)
                onSaveMultiClicked();
        };
        addAndMakeVisible(saveMultiBtn);

        activePartLabel.setJustificationType(juce::Justification::centredRight);
        addAndMakeVisible(activePartLabel);

        // ---- 16 Part Strips ----
        for (int i = 0; i < Redtails::Synth::MultiTimbralEngine::kNumParts; ++i) {
            auto& s = strips[i];

            s.selectBtn.setButtonText("P" + juce::String(i + 1));
            s.selectBtn.onClick = [this, i] {
                if (onPartSelected)
                    onPartSelected(i);
                else
                    engine.setActiveEditPart(i);
                refreshFromEngine();
            };
            addAndMakeVisible(s.selectBtn);

            s.patchBtn.setButtonText("Init Patch");
            s.patchBtn.onClick = [this, i] {
                openPatchMenuForPart(i);
            };
            addAndMakeVisible(s.patchBtn);

            s.enableBtn.setButtonText("ON");
            s.enableBtn.setClickingTogglesState(true);
            s.enableBtn.onClick = [this, i] {
                engine.getPart(i).routing.enabled = strips[i].enableBtn.getToggleState();
                repaint();
            };
            addAndMakeVisible(s.enableBtn);

            s.muteBtn.setButtonText("M");
            s.muteBtn.setClickingTogglesState(true);
            s.muteBtn.onClick = [this, i] {
                engine.getPart(i).routing.muted = strips[i].muteBtn.getToggleState();
            };
            addAndMakeVisible(s.muteBtn);

            s.soloBtn.setButtonText("S");
            s.soloBtn.setClickingTogglesState(true);
            s.soloBtn.onClick = [this, i] {
                engine.getPart(i).routing.solo = strips[i].soloBtn.getToggleState();
            };
            addAndMakeVisible(s.soloBtn);

            s.midiChBox.addItem("Omni", 1);
            for (int ch = 1; ch <= 16; ++ch)
                s.midiChBox.addItem("Ch " + juce::String(ch), ch + 1);
            s.midiChBox.onChange = [this, i] {
                engine.getPart(i).routing.midiChannel = strips[i].midiChBox.getSelectedId() - 1;
            };
            addAndMakeVisible(s.midiChBox);

            for (int b = 0; b < 16; ++b) {
                const int c1 = b * 2 + 1;
                s.outBusBox.addItem(juce::String(c1) + "/" + juce::String(c1 + 1), b + 1);
            }
            s.outBusBox.onChange = [this, i] {
                engine.getPart(i).routing.outputBusIndex = strips[i].outBusBox.getSelectedId() - 1;
            };
            addAndMakeVisible(s.outBusBox);

            // ---- Mixer Controls ----
            s.volSlider.setSliderStyle(juce::Slider::LinearVertical);
            s.volSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            s.volSlider.setRange(0.0, 1.5, 0.01);
            s.volSlider.onValueChange = [this, i] {
                engine.getPart(i).routing.volume = static_cast<float>(strips[i].volSlider.getValue());
            };
            addAndMakeVisible(s.volSlider);

            s.panSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
            s.panSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            s.panSlider.setRange(-1.0, 1.0, 0.01);
            s.panSlider.setTooltip("Pan");
            s.panSlider.onValueChange = [this, i] {
                engine.getPart(i).routing.pan = static_cast<float>(strips[i].panSlider.getValue());
            };
            addAndMakeVisible(s.panSlider);

            s.revSendSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
            s.revSendSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            s.revSendSlider.setRange(0.0, 1.0, 0.01);
            s.revSendSlider.setTooltip("Reverb Send");
            s.revSendSlider.onValueChange = [this, i] {
                engine.getPart(i).routing.reverbSend = static_cast<float>(strips[i].revSendSlider.getValue());
            };
            addAndMakeVisible(s.revSendSlider);

            // ---- Zone Controls (Key Split, Velocity Range, Transpose) ----
            auto configureBarSlider = [](juce::Slider& sl, double minV, double maxV) {
                sl.setSliderStyle(juce::Slider::LinearBar);
                sl.setRange(minV, maxV, 1.0);
                sl.setVelocityBasedMode(false);
            };

            configureBarSlider(s.lowKeySlider, 0.0, 127.0);
            s.lowKeySlider.textFromValueFunction = [](double v) {
                return "Lo " + juce::MidiMessage::getMidiNoteName(static_cast<int>(v), true, true, 3);
            };
            s.lowKeySlider.onValueChange = [this, i] {
                auto& r = engine.getPart(i).routing;
                r.lowKey = static_cast<int>(strips[i].lowKeySlider.getValue());
                if (r.lowKey > r.highKey) {
                    r.highKey = r.lowKey;
                    strips[i].highKeySlider.setValue(r.highKey, juce::dontSendNotification);
                }
                repaint();
            };
            addAndMakeVisible(s.lowKeySlider);

            configureBarSlider(s.highKeySlider, 0.0, 127.0);
            s.highKeySlider.textFromValueFunction = [](double v) {
                return "Hi " + juce::MidiMessage::getMidiNoteName(static_cast<int>(v), true, true, 3);
            };
            s.highKeySlider.onValueChange = [this, i] {
                auto& r = engine.getPart(i).routing;
                r.highKey = static_cast<int>(strips[i].highKeySlider.getValue());
                if (r.highKey < r.lowKey) {
                    r.lowKey = r.highKey;
                    strips[i].lowKeySlider.setValue(r.lowKey, juce::dontSendNotification);
                }
                repaint();
            };
            addAndMakeVisible(s.highKeySlider);

            configureBarSlider(s.lowVelSlider, 0.0, 127.0);
            s.lowVelSlider.textFromValueFunction = [](double v) {
                return "VLo " + juce::String(static_cast<int>(v));
            };
            s.lowVelSlider.onValueChange = [this, i] {
                auto& r = engine.getPart(i).routing;
                r.lowVelocity = static_cast<int>(strips[i].lowVelSlider.getValue());
                if (r.lowVelocity > r.highVelocity) {
                    r.highVelocity = r.lowVelocity;
                    strips[i].highVelSlider.setValue(r.highVelocity, juce::dontSendNotification);
                }
            };
            addAndMakeVisible(s.lowVelSlider);

            configureBarSlider(s.highVelSlider, 0.0, 127.0);
            s.highVelSlider.textFromValueFunction = [](double v) {
                return "VHi " + juce::String(static_cast<int>(v));
            };
            s.highVelSlider.onValueChange = [this, i] {
                auto& r = engine.getPart(i).routing;
                r.highVelocity = static_cast<int>(strips[i].highVelSlider.getValue());
                if (r.highVelocity < r.lowVelocity) {
                    r.lowVelocity = r.highVelocity;
                    strips[i].lowVelSlider.setValue(r.lowVelocity, juce::dontSendNotification);
                }
            };
            addAndMakeVisible(s.highVelSlider);

            configureBarSlider(s.transposeSlider, -24.0, 24.0);
            s.transposeSlider.textFromValueFunction = [](double v) {
                const int st = static_cast<int>(v);
                return (st > 0 ? "+" : "") + juce::String(st) + " st";
            };
            s.transposeSlider.onValueChange = [this, i] {
                engine.getPart(i).routing.transposeSemitones = static_cast<int>(strips[i].transposeSlider.getValue());
            };
            addAndMakeVisible(s.transposeSlider);
        }

        setStripPage(StripPage::Mixer);
        refreshFromEngine();
    }

    void setStripPage(StripPage page) {
        currentPage = page;
        const bool isMixer = (currentPage == StripPage::Mixer);

        for (auto& s : strips) {
            s.panSlider.setVisible(isMixer);
            s.revSendSlider.setVisible(isMixer);
            s.volSlider.setVisible(isMixer);

            s.lowKeySlider.setVisible(!isMixer);
            s.highKeySlider.setVisible(!isMixer);
            s.lowVelSlider.setVisible(!isMixer);
            s.highVelSlider.setVisible(!isMixer);
            s.transposeSlider.setVisible(!isMixer);
        }

        refreshFromEngine();
        resized();
    }

    void refreshFromEngine() {
        const int activeIdx = engine.getActiveEditPart();
        const auto pal = themeEngine.getCurrentPalette();

        mixerPageBtn.setColour(juce::TextButton::buttonColourId,
            (currentPage == StripPage::Mixer) ? pal.accentPrimary : juce::Colour(0xff1a2230));
        zonesPageBtn.setColour(juce::TextButton::buttonColourId,
            (currentPage == StripPage::Zones) ? pal.accentPrimary : juce::Colour(0xff1a2230));

        const auto& activePart    = engine.getPart(activeIdx);
        const auto& activeRouting = activePart.routing;
        const juce::String multiTitle = (getMultiName && getMultiName().isNotEmpty())
            ? getMultiName()
            : juce::String("Init Multi");
        activePartLabel.setText(
            "MULTI: " + multiTitle + "  |  P" + juce::String(activeIdx + 1) + " [" + activePart.patchName + "]  |  Key: "
            + juce::MidiMessage::getMidiNoteName(activeRouting.lowKey, true, true, 3) + "-"
            + juce::MidiMessage::getMidiNoteName(activeRouting.highKey, true, true, 3)
            + "  |  Vel: " + juce::String(activeRouting.lowVelocity) + "-" + juce::String(activeRouting.highVelocity)
            + "  |  Trans: " + (activeRouting.transposeSemitones > 0 ? "+" : "")
            + juce::String(activeRouting.transposeSemitones) + " st",
            juce::dontSendNotification);

        for (int i = 0; i < Redtails::Synth::MultiTimbralEngine::kNumParts; ++i) {
            const auto& part = engine.getPart(i);
            const auto& r = part.routing;
            auto& s = strips[i];

            s.selectBtn.setColour(juce::TextButton::buttonColourId,
                (i == activeIdx) ? pal.accentPrimary : juce::Colour(0xff1a2230));

            const juce::String displayPatch = part.patchName.isNotEmpty() ? part.patchName : "Init Patch";
            s.patchBtn.setButtonText(displayPatch);
            s.patchBtn.setTooltip("Part " + juce::String(i + 1) + " Patch: " + displayPatch
                                  + " [" + part.patchBank + "]\nClick to choose patch");
            s.patchBtn.setColour(juce::TextButton::buttonColourId,
                (i == activeIdx) ? pal.accentSecondary.withAlpha(0.26f) : juce::Colour(0xff161e2b));
            s.patchBtn.setColour(juce::TextButton::textColourOffId,
                r.enabled ? pal.accentSecondary : pal.textMuted);

            s.enableBtn.setToggleState(r.enabled, juce::dontSendNotification);
            s.muteBtn.setToggleState(r.muted, juce::dontSendNotification);
            s.soloBtn.setToggleState(r.solo, juce::dontSendNotification);
            s.midiChBox.setSelectedId(r.midiChannel + 1, juce::dontSendNotification);
            s.outBusBox.setSelectedId(r.outputBusIndex + 1, juce::dontSendNotification);

            s.volSlider.setValue(r.volume, juce::dontSendNotification);
            s.panSlider.setValue(r.pan, juce::dontSendNotification);
            s.revSendSlider.setValue(r.reverbSend, juce::dontSendNotification);

            s.lowKeySlider.setValue(r.lowKey, juce::dontSendNotification);
            s.highKeySlider.setValue(r.highKey, juce::dontSendNotification);
            s.lowVelSlider.setValue(r.lowVelocity, juce::dontSendNotification);
            s.highVelSlider.setValue(r.highVelocity, juce::dontSendNotification);
            s.transposeSlider.setValue(r.transposeSemitones, juce::dontSendNotification);
        }
        repaint();
    }

    void paint(juce::Graphics& g) override {
        const auto pal = themeEngine.getCurrentPalette();
        g.fillAll(pal.chassisTop);

        auto area = getLocalBounds();
        area.removeFromTop(kSubHeaderHeight);
        auto keyMapArea = area.removeFromBottom(kKeyMapHeight).reduced(6, 4);

        const int stripW = area.getWidth() / 16;
        const int activeIdx = engine.getActiveEditPart();

        // Draw 16 Part Strip Frames
        for (int i = 0; i < 16; ++i) {
            auto r = juce::Rectangle<int>(i * stripW, area.getY(), stripW, area.getHeight()).reduced(2);
            const bool isSelected = (i == activeIdx);
            g.setColour(isSelected ? pal.accentPrimary.withAlpha(0.14f) : juce::Colour(0xff121822));
            g.fillRoundedRectangle(r.toFloat(), 4.0f);
            g.setColour(isSelected ? pal.accentPrimary : juce::Colour(0xff263244));
            g.drawRoundedRectangle(r.toFloat(), 4.0f, isSelected ? 1.5f : 1.0f);
        }

        // Draw 128-Note Keyboard Split Overview Bar at Bottom
        g.setColour(juce::Colour(0xff0d121a));
        g.fillRoundedRectangle(keyMapArea.toFloat(), 4.0f);
        g.setColour(juce::Colour(0xff263244));
        g.drawRoundedRectangle(keyMapArea.toFloat(), 4.0f, 1.0f);

        const float w = static_cast<float>(keyMapArea.getWidth());
        const float rowH = static_cast<float>(keyMapArea.getHeight() - 4) / 16.0f;

        for (int p = 0; p < 16; ++p) {
            const auto& r = engine.getPart(p).routing;
            if (!r.enabled) continue;

            const float x0 = keyMapArea.getX() + (static_cast<float>(r.lowKey) / 127.0f) * w;
            const float x1 = keyMapArea.getX() + (static_cast<float>(r.highKey) / 127.0f) * w;
            const float y  = keyMapArea.getY() + 2.0f + static_cast<float>(p) * rowH;

            g.setColour(p == activeIdx ? pal.accentPrimary : pal.accentPrimary.withAlpha(0.32f));
            g.fillRect(x0, y, std::max(3.0f, x1 - x0), std::max(1.5f, rowH - 0.5f));
        }
    }

    void resized() override {
        auto area = getLocalBounds();

        // Sub-header bar
        auto subHeader = area.removeFromTop(kSubHeaderHeight).reduced(4, 3);
        mixerPageBtn.setBounds(subHeader.removeFromLeft(84));
        subHeader.removeFromLeft(5);
        zonesPageBtn.setBounds(subHeader.removeFromLeft(124));
        subHeader.removeFromLeft(10);
        loadMultiBtn.setBounds(subHeader.removeFromLeft(96));
        subHeader.removeFromLeft(5);
        saveMultiBtn.setBounds(subHeader.removeFromLeft(96));
        subHeader.removeFromLeft(8);
        activePartLabel.setBounds(subHeader);

        // Reserve bottom visual key-split overview
        area.removeFromBottom(kKeyMapHeight);

        const int stripW = std::max(44, area.getWidth() / 16);
        for (int i = 0; i < 16; ++i) {
            auto col = juce::Rectangle<int>(i * stripW, area.getY(), stripW, area.getHeight()).reduced(4);
            auto& s = strips[i];

            s.selectBtn.setBounds(col.removeFromTop(24));
            col.removeFromTop(3);
            s.patchBtn.setBounds(col.removeFromTop(22));
            col.removeFromTop(3);
            s.enableBtn.setBounds(col.removeFromTop(20));
            col.removeFromTop(3);

            auto msRow = col.removeFromTop(20);
            s.muteBtn.setBounds(msRow.removeFromLeft(msRow.getWidth() / 2).reduced(1, 0));
            s.soloBtn.setBounds(msRow.reduced(1, 0));
            col.removeFromTop(4);

            s.midiChBox.setBounds(col.removeFromTop(22));
            col.removeFromTop(3);
            s.outBusBox.setBounds(col.removeFromTop(22));
            col.removeFromTop(6);

            if (currentPage == StripPage::Mixer) {
                s.panSlider.setBounds(col.removeFromTop(36));
                s.revSendSlider.setBounds(col.removeFromTop(36));
                col.removeFromTop(4);
                s.volSlider.setBounds(col);
            } else {
                const int barH = std::min(28, std::max(20, (col.getHeight() - 24) / 5));
                s.lowKeySlider.setBounds(col.removeFromTop(barH));
                col.removeFromTop(4);
                s.highKeySlider.setBounds(col.removeFromTop(barH));
                col.removeFromTop(6);
                s.lowVelSlider.setBounds(col.removeFromTop(barH));
                col.removeFromTop(4);
                s.highVelSlider.setBounds(col.removeFromTop(barH));
                col.removeFromTop(6);
                s.transposeSlider.setBounds(col.removeFromTop(barH));
            }
        }
    }

private:
    void openPatchMenuForPart(int partIdx) {
        juce::PopupMenu menu;
        menu.addSectionHeader("PART " + juce::String(partIdx + 1) + " PATCH");
        menu.addItem(1, "Open Preset Browser for Part " + juce::String(partIdx + 1) + "...");
        menu.addSeparator();

        std::vector<Redtails::Synth::PresetManager::PresetEntry> presets;
        if (getAllPresets)
            presets = getAllPresets();

        const juce::String currentPatchId = engine.getPart(partIdx).patchId;

        // Group presets by Bank -> Category so large libraries stay navigable
        std::map<juce::String, std::map<juce::String, std::vector<int>>> grouped;
        for (int idx = 0; idx < static_cast<int>(presets.size()); ++idx) {
            const auto& p = presets[static_cast<size_t>(idx)];
            const juce::String bankKey = p.bank.isNotEmpty() ? p.bank : "Factory";
            const juce::String catKey  = p.category.isNotEmpty() ? p.category : "Uncategorized";
            grouped[bankKey][catKey].push_back(idx);
        }

        for (const auto& [bankName, categories] : grouped) {
            juce::PopupMenu bankMenu;
            if (categories.size() == 1) {
                for (const int idx : categories.begin()->second) {
                    const auto& p = presets[static_cast<size_t>(idx)];
                    bankMenu.addItem(100 + idx, p.name, true, p.id == currentPatchId);
                }
            } else {
                for (const auto& [catName, indices] : categories) {
                    juce::PopupMenu catMenu;
                    for (const int idx : indices) {
                        const auto& p = presets[static_cast<size_t>(idx)];
                        catMenu.addItem(100 + idx, p.name, true, p.id == currentPatchId);
                    }
                    bankMenu.addSubMenu(catName, catMenu);
                }
            }
            menu.addSubMenu(bankName, bankMenu);
        }

        menu.showMenuAsync(
            juce::PopupMenu::Options().withTargetComponent(&strips[partIdx].patchBtn),
            [this, partIdx, presets = std::move(presets)](int result) {
                if (result == 1) {
                    if (onOpenPresetBrowserForPart)
                        onOpenPresetBrowserForPart(partIdx);
                } else if (result >= 100 && (result - 100) < static_cast<int>(presets.size())) {
                    const auto& chosen = presets[static_cast<size_t>(result - 100)];
                    if (onPartPatchSelected)
                        onPartPatchSelected(partIdx, chosen.id);
                    refreshFromEngine();
                }
            });
    }

    static constexpr int kSubHeaderHeight = 30;
    static constexpr int kKeyMapHeight = 46;

    struct PartStrip {
        PartStrip() = default;
        juce::TextButton selectBtn, patchBtn, enableBtn, muteBtn, soloBtn;
        juce::ComboBox midiChBox, outBusBox;
        juce::Slider volSlider, panSlider, revSendSlider;
        juce::Slider lowKeySlider, highKeySlider, lowVelSlider, highVelSlider, transposeSlider;
    };

    Redtails::Synth::MultiTimbralEngine& engine;
    CyberThemeEngine& themeEngine;
    std::function<void(int)> onPartSelected;
    StripPage currentPage = StripPage::Mixer;

    juce::TextButton mixerPageBtn, zonesPageBtn, loadMultiBtn, saveMultiBtn;
    juce::Label activePartLabel;
    std::array<PartStrip, 16> strips;
};

} // namespace Redtails::UI
