#pragma once
#include <JuceHeader.h>
#include <array>
#include <cmath>
#include <functional>
#include <algorithm>
#include <map>
#include <vector>
#include "CyberThemeEngine.h"
#include "../Synth/MultiTimbralEngine.h"
#include "../Synth/PresetManager.h"

namespace Redtails::UI {

// Virus TI2-Inspired 16-Part Multi-Timbral Mixer, Key/Velocity Split & Transpose View
// Redesigned 2x8 Hardware Rack Layout (Parts 1-8 Left, Parts 9-16 Right)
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
        setOpaque(false);

        // ---- Sub-Header Bar (Mixer vs. Key/Vel Zones toggle + Multi Save/Load) ----
        mixerPageBtn.setButtonText("MIXER");
        mixerPageBtn.onClick = [this] { setStripPage(StripPage::Mixer); };
        addAndMakeVisible(mixerPageBtn);

        zonesPageBtn.setButtonText("KEY / VEL ZONES");
        zonesPageBtn.getProperties().set("secondaryAccent", true);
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
        activePartLabel.setFont(juce::FontOptions(11.0f, juce::Font::bold));
        activePartLabel.setMinimumHorizontalScale(0.75f);
        addAndMakeVisible(activePartLabel);

        auto setupMiniLabel = [this](juce::Label& lbl, const juce::String& text,
                                     juce::Justification just = juce::Justification::centred,
                                     float fontSize = 9.8f)
        {
            lbl.setText(text, juce::dontSendNotification);
            lbl.setFont(juce::FontOptions(fontSize, juce::Font::bold));
            lbl.setJustificationType(just);
            lbl.setMinimumHorizontalScale(0.75f);
            addAndMakeVisible(lbl);
        };

        // ---- 16 Part Strips (2 Columns x 8 Rows) ----
        for (int i = 0; i < Redtails::Synth::MultiTimbralEngine::kNumParts; ++i) {
            auto& s = strips[static_cast<size_t>(i)];

            s.selectBtn.setButtonText("P" + juce::String(i + 1).paddedLeft('0', 2));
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
                engine.getPart(i).routing.enabled.store(
                    strips[static_cast<size_t>(i)].enableBtn.getToggleState(),
                    std::memory_order_release);
                repaint();
            };
            addAndMakeVisible(s.enableBtn);

            s.muteBtn.setButtonText("M");
            s.muteBtn.setClickingTogglesState(true);
            s.muteBtn.getProperties().set("secondaryAccent", true);
            s.muteBtn.onClick = [this, i] {
                engine.getPart(i).routing.muted.store(
                    strips[static_cast<size_t>(i)].muteBtn.getToggleState(),
                    std::memory_order_release);
                repaint();
            };
            addAndMakeVisible(s.muteBtn);

            s.soloBtn.setButtonText("S");
            s.soloBtn.setClickingTogglesState(true);
            s.soloBtn.onClick = [this, i] {
                engine.getPart(i).routing.solo.store(
                    strips[static_cast<size_t>(i)].soloBtn.getToggleState(),
                    std::memory_order_release);
                repaint();
            };
            addAndMakeVisible(s.soloBtn);

            setupMiniLabel(s.midiChLabel, "MIDI CH", juce::Justification::centredLeft, 9.0f);
            s.midiChBox.addItem("Omni", 1);
            for (int ch = 1; ch <= 16; ++ch)
                s.midiChBox.addItem("Ch " + juce::String(ch), ch + 1);
            s.midiChBox.onChange = [this, i] {
                engine.getPart(i).routing.midiChannel.store(
                    strips[static_cast<size_t>(i)].midiChBox.getSelectedId() - 1,
                    std::memory_order_release);
            };
            addAndMakeVisible(s.midiChBox);

            setupMiniLabel(s.outBusLabel, "OUT BUS", juce::Justification::centredLeft, 9.0f);
            for (int b = 0; b < 16; ++b) {
                const int c1 = b * 2 + 1;
                s.outBusBox.addItem("Out " + juce::String(c1) + "/" + juce::String(c1 + 1), b + 1);
            }
            s.outBusBox.onChange = [this, i] {
                engine.getPart(i).routing.outputBusIndex.store(
                    strips[static_cast<size_t>(i)].outBusBox.getSelectedId() - 1,
                    std::memory_order_release);
            };
            addAndMakeVisible(s.outBusBox);

            // ---- Mixer Controls (Horizontal Volume Fader + 3D Pan & Reverb Send Knobs) ----
            setupMiniLabel(s.volLabel, "VOLUME", juce::Justification::centredLeft, 9.8f);
            setupMiniLabel(s.volValueLabel, formatVolumeDb(0.85f), juce::Justification::centredRight, 9.8f);

            s.volSlider.setSliderStyle(juce::Slider::LinearHorizontal);
            s.volSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            s.volSlider.setRange(0.0, 1.5, 0.01);
            s.volSlider.setDoubleClickReturnValue(true, 0.85);
            s.volSlider.setSliderSnapsToMousePosition(false);
            s.volSlider.onValueChange = [this, i] {
                auto& strip = strips[static_cast<size_t>(i)];
                const float vol = static_cast<float>(strip.volSlider.getValue());
                engine.getPart(i).routing.volume.store(vol, std::memory_order_release);
                strip.volValueLabel.setText(formatVolumeDb(vol), juce::dontSendNotification);
            };
            addAndMakeVisible(s.volSlider);

            setupMiniLabel(s.panLabel, "PAN", juce::Justification::centred, 9.8f);
            s.panSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
            s.panSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            s.panSlider.setRange(-1.0, 1.0, 0.01);
            s.panSlider.setDoubleClickReturnValue(true, 0.0);
            s.panSlider.setTooltip("Stereo Pan (-1.0 L to +1.0 R)");
            s.panSlider.setPaintingIsUnclipped(true);
            s.panSlider.onValueChange = [this, i] {
                engine.getPart(i).routing.pan.store(
                    static_cast<float>(strips[static_cast<size_t>(i)].panSlider.getValue()),
                    std::memory_order_release);
            };
            addAndMakeVisible(s.panSlider);

            setupMiniLabel(s.revSendLabel, "REV SEND", juce::Justification::centred, 9.8f);
            s.revSendSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
            s.revSendSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            s.revSendSlider.setRange(0.0, 1.0, 0.01);
            s.revSendSlider.setDoubleClickReturnValue(true, 0.2);
            s.revSendSlider.getProperties().set("secondaryAccent", true);
            s.revSendSlider.setTooltip("Global Reverb Send");
            s.revSendSlider.setPaintingIsUnclipped(true);
            s.revSendSlider.onValueChange = [this, i] {
                engine.getPart(i).routing.reverbSend.store(
                    static_cast<float>(strips[static_cast<size_t>(i)].revSendSlider.getValue()),
                    std::memory_order_release);
            };
            addAndMakeVisible(s.revSendSlider);

            // ---- Zone Controls (Key Split, Velocity Range, Transpose) ----
            setupMiniLabel(s.lowKeyLabel,    "KEY LOW",   juce::Justification::centred, 9.8f);
            setupMiniLabel(s.highKeyLabel,   "KEY HIGH",  juce::Justification::centred, 9.8f);
            setupMiniLabel(s.lowVelLabel,    "VEL LOW",   juce::Justification::centred, 9.8f);
            setupMiniLabel(s.highVelLabel,   "VEL HIGH",  juce::Justification::centred, 9.8f);
            setupMiniLabel(s.transposeLabel, "TRANSPOSE", juce::Justification::centred, 9.8f);

            // Relative drag without jumping to click coordinate on first click
            auto configureRelativeSlider = [](juce::Slider& sl, double minV, double maxV, double stepV, double defaultV) {
                sl.setSliderStyle(juce::Slider::LinearHorizontal);
                sl.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 52, 14);
                sl.setRange(minV, maxV, stepV);
                sl.setDoubleClickReturnValue(true, defaultV);
                sl.setVelocityBasedMode(false);
                sl.setSliderSnapsToMousePosition(false);
            };

            configureRelativeSlider(s.lowKeySlider, 0.0, 127.0, 1.0, 0.0);
            s.lowKeySlider.textFromValueFunction = [](double v) {
                return juce::MidiMessage::getMidiNoteName(static_cast<int>(v), true, true, 3);
            };
            s.lowKeySlider.valueFromTextFunction = [](const juce::String& t) {
                return static_cast<double>(std::clamp(t.getIntValue(), 0, 127));
            };
            s.lowKeySlider.onValueChange = [this, i] {
                auto& r = engine.getPart(i).routing;
                auto& strip = strips[static_cast<size_t>(i)];
                const int highK = r.highKey.load(std::memory_order_acquire);
                int lowK = std::clamp(static_cast<int>(strip.lowKeySlider.getValue()), 0, highK);
                if (lowK != static_cast<int>(strip.lowKeySlider.getValue()))
                    strip.lowKeySlider.setValue(lowK, juce::dontSendNotification);
                r.lowKey.store(lowK, std::memory_order_release);
                updateActivePartSummary();
                repaint();
            };
            addAndMakeVisible(s.lowKeySlider);

            configureRelativeSlider(s.highKeySlider, 0.0, 127.0, 1.0, 127.0);
            s.highKeySlider.textFromValueFunction = [](double v) {
                return juce::MidiMessage::getMidiNoteName(static_cast<int>(v), true, true, 3);
            };
            s.highKeySlider.valueFromTextFunction = [](const juce::String& t) {
                return static_cast<double>(std::clamp(t.getIntValue(), 0, 127));
            };
            s.highKeySlider.onValueChange = [this, i] {
                auto& r = engine.getPart(i).routing;
                auto& strip = strips[static_cast<size_t>(i)];
                const int lowK = r.lowKey.load(std::memory_order_acquire);
                int highK = std::clamp(static_cast<int>(strip.highKeySlider.getValue()), lowK, 127);
                if (highK != static_cast<int>(strip.highKeySlider.getValue()))
                    strip.highKeySlider.setValue(highK, juce::dontSendNotification);
                r.highKey.store(highK, std::memory_order_release);
                updateActivePartSummary();
                repaint();
            };
            addAndMakeVisible(s.highKeySlider);

            configureRelativeSlider(s.lowVelSlider, 0.0, 127.0, 1.0, 0.0);
            s.lowVelSlider.textFromValueFunction = [](double v) {
                return juce::String(static_cast<int>(v));
            };
            s.lowVelSlider.valueFromTextFunction = [](const juce::String& t) {
                return static_cast<double>(std::clamp(t.getIntValue(), 0, 127));
            };
            s.lowVelSlider.onValueChange = [this, i] {
                auto& r = engine.getPart(i).routing;
                auto& strip = strips[static_cast<size_t>(i)];
                const int highV = r.highVelocity.load(std::memory_order_acquire);
                int lowV = std::clamp(static_cast<int>(strip.lowVelSlider.getValue()), 0, highV);
                if (lowV != static_cast<int>(strip.lowVelSlider.getValue()))
                    strip.lowVelSlider.setValue(lowV, juce::dontSendNotification);
                r.lowVelocity.store(lowV, std::memory_order_release);
                updateActivePartSummary();
            };
            addAndMakeVisible(s.lowVelSlider);

            configureRelativeSlider(s.highVelSlider, 0.0, 127.0, 1.0, 127.0);
            s.highVelSlider.textFromValueFunction = [](double v) {
                return juce::String(static_cast<int>(v));
            };
            s.highVelSlider.valueFromTextFunction = [](const juce::String& t) {
                return static_cast<double>(std::clamp(t.getIntValue(), 0, 127));
            };
            s.highVelSlider.onValueChange = [this, i] {
                auto& r = engine.getPart(i).routing;
                auto& strip = strips[static_cast<size_t>(i)];
                const int lowV = r.lowVelocity.load(std::memory_order_acquire);
                int highV = std::clamp(static_cast<int>(strip.highVelSlider.getValue()), lowV, 127);
                if (highV != static_cast<int>(strip.highVelSlider.getValue()))
                    strip.highVelSlider.setValue(highV, juce::dontSendNotification);
                r.highVelocity.store(highV, std::memory_order_release);
                updateActivePartSummary();
            };
            addAndMakeVisible(s.highVelSlider);

            configureRelativeSlider(s.transposeSlider, -24.0, 24.0, 1.0, 0.0);
            s.transposeSlider.textFromValueFunction = [](double v) {
                const int st = static_cast<int>(v);
                return (st > 0 ? "+" : "") + juce::String(st) + " st";
            };
            s.transposeSlider.valueFromTextFunction = [](const juce::String& t) {
                return static_cast<double>(std::clamp(t.getIntValue(), -24, 24));
            };
            s.transposeSlider.onValueChange = [this, i] {
                engine.getPart(i).routing.transposeSemitones.store(
                    static_cast<int>(strips[static_cast<size_t>(i)].transposeSlider.getValue()),
                    std::memory_order_release);
                updateActivePartSummary();
            };
            addAndMakeVisible(s.transposeSlider);
        }

        setStripPage(StripPage::Mixer);
        refreshFromEngine();
    }

    void setStripPage(StripPage page) {
        currentPage = page;
        const bool isMixer = (currentPage == StripPage::Mixer);

        mixerPageBtn.setToggleState(isMixer, juce::dontSendNotification);
        zonesPageBtn.setToggleState(!isMixer, juce::dontSendNotification);

        for (auto& s : strips) {
            s.volLabel.setVisible(isMixer);
            s.volValueLabel.setVisible(isMixer);
            s.volSlider.setVisible(isMixer);
            s.panLabel.setVisible(isMixer);
            s.panSlider.setVisible(isMixer);
            s.revSendLabel.setVisible(isMixer);
            s.revSendSlider.setVisible(isMixer);

            s.lowKeyLabel.setVisible(!isMixer);
            s.lowKeySlider.setVisible(!isMixer);
            s.highKeyLabel.setVisible(!isMixer);
            s.highKeySlider.setVisible(!isMixer);
            s.lowVelLabel.setVisible(!isMixer);
            s.lowVelSlider.setVisible(!isMixer);
            s.highVelLabel.setVisible(!isMixer);
            s.highVelSlider.setVisible(!isMixer);
            s.transposeLabel.setVisible(!isMixer);
            s.transposeSlider.setVisible(!isMixer);
        }

        refreshFromEngine();
        resized();
    }

    void refreshFromEngine() {
        const int activeIdx = engine.getActiveEditPart();
        const bool anySolo = engine.isAnyPartSoloed();
        const auto pal = themeEngine.getCurrentPalette();

        mixerPageBtn.setToggleState(currentPage == StripPage::Mixer, juce::dontSendNotification);
        zonesPageBtn.setToggleState(currentPage == StripPage::Zones, juce::dontSendNotification);

        applyThemeColours(pal);
        updateActivePartSummary();

        for (int i = 0; i < Redtails::Synth::MultiTimbralEngine::kNumParts; ++i) {
            const auto& part = engine.getPart(i);
            const auto& r = part.routing;
            auto& s = strips[static_cast<size_t>(i)];

            const bool enabled = r.enabled.load(std::memory_order_acquire);
            const bool muted = r.muted.load(std::memory_order_acquire);
            const bool solo = r.solo.load(std::memory_order_acquire);
            const float vol = r.volume.load(std::memory_order_acquire);
            const float pan = r.pan.load(std::memory_order_acquire);
            const float revSend = r.reverbSend.load(std::memory_order_acquire);
            const int midiCh = r.midiChannel.load(std::memory_order_acquire);
            const int outBus = r.outputBusIndex.load(std::memory_order_acquire);
            const int lowK = r.lowKey.load(std::memory_order_acquire);
            const int highK = r.highKey.load(std::memory_order_acquire);
            const int lowV = r.lowVelocity.load(std::memory_order_acquire);
            const int highV = r.highVelocity.load(std::memory_order_acquire);
            const int trans = r.transposeSemitones.load(std::memory_order_acquire);

            const bool effectivelyAudible = enabled && !muted && (!anySolo || solo);

            s.selectBtn.setToggleState(i == activeIdx, juce::dontSendNotification);

            const juce::String displayPatch = part.patchName.isNotEmpty() ? part.patchName : "Init Patch";
            s.patchBtn.setButtonText(displayPatch);
            s.patchBtn.setTooltip("Part " + juce::String(i + 1) + " Patch: " + displayPatch
                                  + " [" + part.patchBank + "]
Click to choose patch");
            s.patchBtn.setColour(juce::TextButton::textColourOffId,
                effectivelyAudible ? (i == activeIdx ? juce::Colours::white : pal.textPrimary)
                                   : pal.textMuted);

            s.enableBtn.setToggleState(enabled, juce::dontSendNotification);
            s.muteBtn.setToggleState(muted, juce::dontSendNotification);
            s.soloBtn.setToggleState(solo, juce::dontSendNotification);
            s.midiChBox.setSelectedId(midiCh + 1, juce::dontSendNotification);
            s.outBusBox.setSelectedId(outBus + 1, juce::dontSendNotification);

            s.volSlider.setValue(vol, juce::dontSendNotification);
            s.volValueLabel.setText(formatVolumeDb(vol), juce::dontSendNotification);
            s.panSlider.setValue(pan, juce::dontSendNotification);
            s.revSendSlider.setValue(revSend, juce::dontSendNotification);

            s.lowKeySlider.setValue(lowK, juce::dontSendNotification);
            s.highKeySlider.setValue(highK, juce::dontSendNotification);
            s.lowVelSlider.setValue(lowV, juce::dontSendNotification);
            s.highVelSlider.setValue(highV, juce::dontSendNotification);
            s.transposeSlider.setValue(trans, juce::dontSendNotification);
        }
        repaint();
    }

    void paint(juce::Graphics& g) override {
        const auto pal = themeEngine.getCurrentPalette();
        const auto fullBounds = getLocalBounds().toFloat();

        // Keep label/bar colours synced dynamically (e.g. during Chroma Flow)
        applyThemeColours(pal);

        auto area = fullBounds;

        // 1. Beveled Sub-Header Panel
        auto subHeaderPanel = area.removeFromTop(static_cast<float>(kSubHeaderHeight));
        drawBeveledPanel(g, subHeaderPanel, 6.0f, pal.moduleBg, pal.borderSubtle);

        area.removeFromTop(6.0f);

        // 2. Bottom 128-Note Keyboard Split Overview Scope
        auto keyMapPanel = area.removeFromBottom(static_cast<float>(kKeyMapHeight));
        drawBeveledPanel(g, keyMapPanel, 6.0f, pal.moduleBg, pal.borderSubtle);

        area.removeFromBottom(6.0f);

        // 3. Two 8-Row Rack Column Containers (Parts 01-08 Left, Parts 09-16 Right)
        const float colGap = static_cast<float>(kColumnGap);
        const float colW = (area.getWidth() - colGap) * 0.5f;
        juce::Rectangle<float> colRects[2] = {
            juce::Rectangle<float>(area.getX(), area.getY(), colW, area.getHeight()),
            juce::Rectangle<float>(area.getX() + colW + colGap, area.getY(), colW, area.getHeight())
        };

        const char* colHeaders[2] = {
            "[PARTS 01 - 08]",
            "[PARTS 09 - 16]"
        };

        const int activeIdx = engine.getActiveEditPart();
        const bool anySolo = engine.isAnyPartSoloed();

        for (int col = 0; col < 2; ++col) {
            drawBeveledPanel(g, colRects[col], 6.0f, pal.moduleBg, pal.borderSubtle);

            auto headerStrip = colRects[col].withHeight(static_cast<float>(kColHeaderHeight));
            g.setColour(pal.subCardBg);
            g.fillRoundedRectangle(headerStrip.reduced(1.0f, 1.0f), 5.0f);
            g.setColour(pal.accentPrimary);
            g.setFont(juce::FontOptions(10.0f, juce::Font::bold));
            g.drawText(colHeaders[col], headerStrip.reduced(10.0f, 0.0f), juce::Justification::centredLeft);

            g.setColour(pal.textMuted);
            g.setFont(juce::FontOptions(9.0f, juce::Font::bold));
            g.drawText(currentPage == StripPage::Mixer
                           ? "PATCH / ROUTING  |  LEVEL, PAN & REVERB SEND"
                           : "PATCH / ROUTING  |  KEY SPLIT, VELOCITY & TRANSPOSE",
                       headerStrip.reduced(10.0f, 0.0f), juce::Justification::centredRight);

            auto rowsArea = colRects[col].withTrimmedTop(static_cast<float>(kColHeaderHeight))
                                         .reduced(static_cast<float>(kInnerPad), static_cast<float>(kInnerPad));
            const float rowGap = static_cast<float>(kRowGap);
            const float rowH = (rowsArea.getHeight() - rowGap * 7.0f) / 8.0f;

            for (int r = 0; r < 8; ++r) {
                const int partIdx = col * 8 + r;
                const auto& routing = engine.getPart(partIdx).routing;
                const bool enabled = routing.enabled.load(std::memory_order_acquire);
                const bool muted = routing.muted.load(std::memory_order_acquire);
                const bool solo = routing.solo.load(std::memory_order_acquire);
                const bool effectivelyAudible = enabled && !muted && (!anySolo || solo);
                const bool isSelected = (partIdx == activeIdx);

                juce::Rectangle<float> card(rowsArea.getX(),
                                            rowsArea.getY() + static_cast<float>(r) * (rowH + rowGap),
                                            rowsArea.getWidth(),
                                            rowH);

                const auto cardFill = isSelected
                    ? pal.subCardBg.interpolatedWith(pal.accentPrimary, 0.08f)
                    : (effectivelyAudible ? pal.subCardBg : pal.subCardBg.darker(0.16f));
                const auto cardBorder = isSelected
                    ? pal.accentPrimary
                    : (effectivelyAudible ? pal.borderSubtle : pal.borderSubtle.withAlpha(0.55f));

                drawRecessedSubCard(g, card, 4.5f, cardFill, cardBorder, isSelected ? 1.35f : 0.9f);

                // Left-edge status LED bar (bright primary when selected, soft tertiary when audible)
                auto ledStrip = card.reduced(2.0f, 5.0f).removeFromLeft(3.0f);
                if (isSelected) {
                    g.setColour(pal.accentPrimary);
                    g.fillRoundedRectangle(ledStrip, 1.5f);
                } else if (enabled) {
                    g.setColour(!effectivelyAudible ? pal.accentSecondary.withAlpha(0.55f)
                                                     : pal.accentTertiary.withAlpha(0.50f));
                    g.fillRoundedRectangle(ledStrip, 1.5f);
                }

                // Vertical divider between Routing block and Mixer/Zones controls
                const float divX = card.getX() + 262.0f;
                g.setColour(pal.borderSubtle.withAlpha(0.42f));
                g.drawVerticalLine(static_cast<int>(divX), card.getY() + 6.0f, card.getBottom() - 6.0f);

                // Subtle dB tick labels under the horizontal volume fader on Mixer page
                if (currentPage == StripPage::Mixer) {
                    const auto& s = strips[static_cast<size_t>(partIdx)];
                    const auto faderB = s.volSlider.getBounds().toFloat();
                    if (faderB.getWidth() > 40.0f && card.getHeight() >= 48.0f) {
                        const float tickY = faderB.getBottom() + 1.0f;
                        const float x0 = faderB.getX() + 4.0f;
                        const float xW = faderB.getWidth() - 8.0f;
                        // 0.0..1.5 range -> 0.0 (-inf), 0.5 (-6 dB), 1.0 (0 dB), 1.5 (+3.5 dB)
                        const float normZeroDb = 1.0f / 1.5f;
                        const float zeroX = x0 + xW * normZeroDb;

                        g.setColour(pal.textMuted.withAlpha(0.45f));
                        g.drawVerticalLine(static_cast<int>(zeroX), faderB.getBottom() - 2.0f, faderB.getBottom() + 2.0f);

                        g.setFont(juce::FontOptions(8.0f, juce::Font::plain));
                        g.setColour(pal.textMuted.withAlpha(0.65f));
                        g.drawText("-inf", static_cast<int>(x0), static_cast<int>(tickY), 24, 9, juce::Justification::centredLeft);
                        g.drawText("0dB", static_cast<int>(zeroX - 14.0f), static_cast<int>(tickY), 28, 9, juce::Justification::centred);
                        g.drawText("+3.5", static_cast<int>(x0 + xW - 26.0f), static_cast<int>(tickY), 26, 9, juce::Justification::centredRight);
                    }
                }
            }
        }

        // 4. Draw 128-Note Keyboard Split Overview Scope
        auto scopeRect = keyMapPanel.reduced(6.0f, 5.0f);
        g.setColour(pal.scopeBg);
        g.fillRoundedRectangle(scopeRect, 4.0f);
        g.setColour(pal.borderSubtle);
        g.drawRoundedRectangle(scopeRect, 4.0f, 1.0f);

        auto rulerRect = scopeRect.removeFromTop(13.0f);
        const float w = scopeRect.getWidth();

        // Octave grid lines (C-2 = 0, C-1 = 12, ... C8 = 120)
        g.setFont(juce::FontOptions(8.2f, juce::Font::bold));
        for (int note = 0; note <= 120; note += 12) {
            const float x = scopeRect.getX() + (static_cast<float>(note) / 127.0f) * w;
            g.setColour(pal.borderSubtle.withAlpha(0.35f));
            g.drawVerticalLine(static_cast<int>(x), rulerRect.getBottom(), scopeRect.getBottom() - 1.0f);

            const juce::String noteName = juce::MidiMessage::getMidiNoteName(note, true, true, 3);
            g.setColour(pal.textMuted.withAlpha(0.80f));
            g.drawText(noteName, static_cast<int>(x + 2.0f), static_cast<int>(rulerRect.getY()), 26, 12, juce::Justification::centredLeft);
        }

        const float mapRowH = std::max(1.6f, (scopeRect.getHeight() - 4.0f) / 16.0f);
        for (int p = 0; p < 16; ++p) {
            const auto& r = engine.getPart(p).routing;
            if (!r.enabled.load(std::memory_order_acquire)) continue;

            const int lowK = r.lowKey.load(std::memory_order_acquire);
            const int highK = r.highKey.load(std::memory_order_acquire);
            const float x0 = scopeRect.getX() + (static_cast<float>(lowK) / 127.0f) * w;
            const float x1 = scopeRect.getX() + (static_cast<float>(highK) / 127.0f) * w;
            const float y  = scopeRect.getY() + 2.0f + static_cast<float>(p) * mapRowH;

            g.setColour(p == activeIdx ? pal.accentPrimary : pal.accentTertiary.withAlpha(0.42f));
            g.fillRoundedRectangle(x0, y, std::max(4.0f, x1 - x0), std::max(1.4f, mapRowH - 0.5f), 0.7f);
        }
    }

    void resized() override {
        auto area = getLocalBounds();

        // 1. Sub-header bar
        auto subHeader = area.removeFromTop(kSubHeaderHeight).reduced(8, 5);
        mixerPageBtn.setBounds(subHeader.removeFromLeft(86));
        subHeader.removeFromLeft(5);
        zonesPageBtn.setBounds(subHeader.removeFromLeft(132));
        subHeader.removeFromLeft(12);
        loadMultiBtn.setBounds(subHeader.removeFromLeft(98));
        subHeader.removeFromLeft(5);
        saveMultiBtn.setBounds(subHeader.removeFromLeft(98));
        subHeader.removeFromLeft(10);
        activePartLabel.setBounds(subHeader);

        area.removeFromTop(6);
        area.removeFromBottom(kKeyMapHeight + 6);

        // 2. Two 8-Row Columns
        const int colW = (area.getWidth() - kColumnGap) / 2;
        juce::Rectangle<int> colAreas[2] = {
            area.removeFromLeft(colW),
            area.withTrimmedLeft(kColumnGap)
        };

        for (int col = 0; col < 2; ++col) {
            auto rowsArea = colAreas[col].withTrimmedTop(kColHeaderHeight).reduced(kInnerPad, kInnerPad);
            const int rowH = (rowsArea.getHeight() - kRowGap * 7) / 8;

            for (int r = 0; r < 8; ++r) {
                const int partIdx = col * 8 + r;
                auto& s = strips[static_cast<size_t>(partIdx)];

                juce::Rectangle<int> card(rowsArea.getX(),
                                          rowsArea.getY() + r * (rowH + kRowGap),
                                          rowsArea.getWidth(),
                                          rowH);

                // Leave space for the left LED accent strip + clean internal padding
                auto inner = card.withTrimmedLeft(8).reduced(4, 3);

                // ---- Left Block 1: Part Select + Enable ON (48 px) ----
                auto partBlock = inner.removeFromLeft(48);
                const int topBtnH = std::max(22, (partBlock.getHeight() - 4) / 2);
                s.selectBtn.setBounds(partBlock.removeFromTop(topBtnH));
                partBlock.removeFromTop(4);
                s.enableBtn.setBounds(partBlock);

                inner.removeFromLeft(6);

                // ---- Left Block 2: Patch Button + M/S + MIDI CH & OUT BUS (194 px) ----
                auto routeBlock = inner.removeFromLeft(194);
                auto topRoute = routeBlock.removeFromTop(24);
                s.soloBtn.setBounds(topRoute.removeFromRight(24).reduced(1, 0));
                s.muteBtn.setBounds(topRoute.removeFromRight(24).reduced(1, 0));
                topRoute.removeFromRight(3);
                s.patchBtn.setBounds(topRoute);

                routeBlock.removeFromTop(3);
                const int halfRouteW = (routeBlock.getWidth() - 6) / 2;
                auto chSlot = routeBlock.removeFromLeft(halfRouteW);
                s.midiChLabel.setBounds(chSlot.removeFromTop(12));
                s.midiChBox.setBounds(chSlot.removeFromTop(21));

                routeBlock.removeFromLeft(6);
                auto busSlot = routeBlock;
                s.outBusLabel.setBounds(busSlot.removeFromTop(12));
                s.outBusBox.setBounds(busSlot.removeFromTop(21));

                // Skip over divider gap
                inner.removeFromLeft(14);

                // ---- Right Block: Page-Specific Controls ----
                if (currentPage == StripPage::Mixer) {
                    // Two 3D rotary knobs on the right (PAN + REV SEND)
                    const int knobCellW = std::min(72, std::max(56, inner.getHeight() + 4));
                    auto revCell = inner.removeFromRight(knobCellW);
                    inner.removeFromRight(6);
                    auto panCell = inner.removeFromRight(knobCellW);
                    inner.removeFromRight(10);

                    s.panLabel.setBounds(panCell.removeFromTop(13));
                    s.panSlider.setBounds(panCell.reduced(2, 0));

                    s.revSendLabel.setBounds(revCell.removeFromTop(13));
                    s.revSendSlider.setBounds(revCell.reduced(2, 0));

                    // Remaining width -> Horizontal Volume Bar Fader + Labels
                    auto volCell = inner;
                    auto volHeader = volCell.removeFromTop(15);
                    s.volValueLabel.setBounds(volHeader.removeFromRight(58));
                    s.volLabel.setBounds(volHeader);
                    volCell.removeFromTop(2);
                    const int bottomReserve = (card.getHeight() >= 48) ? 11 : 2;
                    s.volSlider.setBounds(volCell.withTrimmedBottom(bottomReserve));
                } else {
                    // 5 clearly labeled columns: KEY LOW | KEY HIGH | VEL LOW | VEL HIGH | TRANSPOSE
                    constexpr int colGapZones = 6;
                    const int cellW = (inner.getWidth() - colGapZones * 4) / 5;

                    auto placeZoneCell = [](juce::Rectangle<int> cell, juce::Label& lbl, juce::Slider& sl) {
                        lbl.setBounds(cell.removeFromTop(14));
                        cell.removeFromTop(2);
                        sl.setBounds(cell);
                    };

                    placeZoneCell(inner.removeFromLeft(cellW), s.lowKeyLabel, s.lowKeySlider);
                    inner.removeFromLeft(colGapZones);
                    placeZoneCell(inner.removeFromLeft(cellW), s.highKeyLabel, s.highKeySlider);
                    inner.removeFromLeft(colGapZones);
                    placeZoneCell(inner.removeFromLeft(cellW), s.lowVelLabel, s.lowVelSlider);
                    inner.removeFromLeft(colGapZones);
                    placeZoneCell(inner.removeFromLeft(cellW), s.highVelLabel, s.highVelSlider);
                    inner.removeFromLeft(colGapZones);
                    placeZoneCell(inner, s.transposeLabel, s.transposeSlider);
                }
            }
        }
    }

private:
    static juce::String formatVolumeDb(float gain) {
        if (gain <= 0.001f)
            return "-inf dB";
        const float db = 20.0f * std::log10(gain);
        return (db >= 0.05f ? "+" : "") + juce::String(db, 1) + " dB";
    }

    static void drawBeveledPanel(juce::Graphics& g, juce::Rectangle<float> r, float corner,
                                 juce::Colour fillCol, juce::Colour borderCol)
    {
        g.setColour(juce::Colours::black.withAlpha(0.32f));
        g.fillRoundedRectangle(r.translated(0.0f, 1.5f), corner);

        juce::ColourGradient grad(fillCol.brighter(0.06f), r.getX(), r.getY(),
                                  fillCol.darker(0.10f), r.getX(), r.getBottom(), false);
        g.setGradientFill(grad);
        g.fillRoundedRectangle(r, corner);

        g.setColour(juce::Colours::white.withAlpha(0.055f));
        g.drawRoundedRectangle(r.reduced(0.8f), std::max(1.0f, corner - 0.8f), 0.8f);

        g.setColour(borderCol);
        g.drawRoundedRectangle(r, corner, 1.0f);
    }

    static void drawRecessedSubCard(juce::Graphics& g, juce::Rectangle<float> r, float corner,
                                    juce::Colour fillCol, juce::Colour borderCol, float borderThick)
    {
        juce::ColourGradient grad(fillCol.darker(0.08f), r.getX(), r.getY(),
                                  fillCol.brighter(0.04f), r.getX(), r.getBottom(), false);
        g.setGradientFill(grad);
        g.fillRoundedRectangle(r, corner);

        g.setColour(juce::Colours::black.withAlpha(0.45f));
        g.drawRoundedRectangle(r, corner, 1.0f);

        g.setColour(borderCol);
        g.drawRoundedRectangle(r.reduced(0.5f), std::max(1.0f, corner - 0.5f), borderThick);
    }

    void applyThemeColours(const CyberPalette& pal) {
        activePartLabel.setColour(juce::Label::textColourId, pal.accentPrimary);

        for (auto& s : strips) {
            s.midiChLabel.setColour(juce::Label::textColourId, pal.textMuted);
            s.outBusLabel.setColour(juce::Label::textColourId, pal.textMuted);
            s.volLabel.setColour(juce::Label::textColourId, pal.textPrimary);
            s.volValueLabel.setColour(juce::Label::textColourId, pal.accentPrimary);
            s.panLabel.setColour(juce::Label::textColourId, pal.textPrimary);
            s.revSendLabel.setColour(juce::Label::textColourId, pal.accentSecondary);

            s.lowKeyLabel.setColour(juce::Label::textColourId, pal.textPrimary);
            s.highKeyLabel.setColour(juce::Label::textColourId, pal.textPrimary);
            s.lowVelLabel.setColour(juce::Label::textColourId, pal.accentTertiary);
            s.highVelLabel.setColour(juce::Label::textColourId, pal.accentTertiary);
            s.transposeLabel.setColour(juce::Label::textColourId, pal.accentSecondary);

            auto styleZoneBar = [&](juce::Slider& sl, juce::Colour fillAccent) {
                sl.setColour(juce::Slider::backgroundColourId, pal.scopeBg);
                sl.setColour(juce::Slider::trackColourId, fillAccent.withAlpha(0.32f));
                sl.setColour(juce::Slider::textBoxTextColourId, pal.textPrimary);
                sl.setColour(juce::Slider::textBoxOutlineColourId, pal.borderSubtle);
            };
            styleZoneBar(s.lowKeySlider,    pal.accentPrimary);
            styleZoneBar(s.highKeySlider,   pal.accentPrimary);
            styleZoneBar(s.lowVelSlider,    pal.accentTertiary);
            styleZoneBar(s.highVelSlider,   pal.accentTertiary);
            styleZoneBar(s.transposeSlider, pal.accentSecondary);
        }
    }

    void updateActivePartSummary() {
        const int activeIdx = engine.getActiveEditPart();
        const auto& activePart    = engine.getPart(activeIdx);
        const auto& activeRouting = activePart.routing;
        const juce::String multiTitle = (getMultiName && getMultiName().isNotEmpty())
            ? getMultiName()
            : juce::String("Init Multi");

        const int lowK = activeRouting.lowKey.load(std::memory_order_acquire);
        const int highK = activeRouting.highKey.load(std::memory_order_acquire);
        const int lowV = activeRouting.lowVelocity.load(std::memory_order_acquire);
        const int highV = activeRouting.highVelocity.load(std::memory_order_acquire);
        const int trans = activeRouting.transposeSemitones.load(std::memory_order_acquire);

        activePartLabel.setText(
            "MULTI: " + multiTitle + "  |  P" + juce::String(activeIdx + 1).paddedLeft('0', 2)
            + " [" + activePart.patchName + "]  |  KEY: "
            + juce::MidiMessage::getMidiNoteName(lowK, true, true, 3) + "-"
            + juce::MidiMessage::getMidiNoteName(highK, true, true, 3)
            + "  |  VEL: " + juce::String(lowV) + "-" + juce::String(highV)
            + "  |  TRANS: " + (trans > 0 ? "+" : "")
            + juce::String(trans) + " st",
            juce::dontSendNotification);
    }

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
            juce::PopupMenu::Options().withTargetComponent(&strips[static_cast<size_t>(partIdx)].patchBtn),
            [this, partIdx, capturedPresets = std::move(presets)](int result) {
                if (result == 1) {
                    if (onOpenPresetBrowserForPart)
                        onOpenPresetBrowserForPart(partIdx);
                } else if (result >= 100 && (result - 100) < static_cast<int>(capturedPresets.size())) {
                    const auto& chosen = capturedPresets[static_cast<size_t>(result - 100)];
                    if (onPartPatchSelected)
                        onPartPatchSelected(partIdx, chosen.id);
                    refreshFromEngine();
                }
            });
    }

    static constexpr int kSubHeaderHeight = 36;
    static constexpr int kColHeaderHeight = 22;
    static constexpr int kKeyMapHeight    = 58;
    static constexpr int kColumnGap       = 10;
    static constexpr int kRowGap          = 5;
    static constexpr int kInnerPad        = 6;

    struct PartStrip {
        PartStrip() = default;
        juce::TextButton selectBtn, patchBtn, enableBtn, muteBtn, soloBtn;
        juce::Label midiChLabel, outBusLabel;
        juce::ComboBox midiChBox, outBusBox;

        // Mixer Page Controls
        juce::Label volLabel, volValueLabel, panLabel, revSendLabel;
        juce::Slider volSlider, panSlider, revSendSlider;

        // Key / Vel Zones Page Controls
        juce::Label lowKeyLabel, highKeyLabel, lowVelLabel, highVelLabel, transposeLabel;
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
