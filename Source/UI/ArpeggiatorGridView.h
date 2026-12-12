#pragma once
#include <JuceHeader.h>
#include <algorithm>
#include <cmath>
#include "CyberThemeEngine.h"
#include "../Synth/MultiTimbralEngine.h"

namespace Redtails::UI {

// Virus TI2-Inspired 32-Step Programmable Arpeggiator Grid UI
// Edits the currently active SynthPart's ArpConfig & 32-step pattern (Active, Tie, Velocity, Gate, Mod Matrix)
class ArpeggiatorGridView : public juce::Component,
                            private juce::Timer {
public:
    enum class EditLane { Velocity = 0, Gate = 1, ModMatrix = 2 };

    ArpeggiatorGridView(Redtails::Synth::MultiTimbralEngine& engineRef,
                        CyberThemeEngine& themeRef)
        : engine(engineRef),
          themeEngine(themeRef)
    {
        // ---- Row 1: Transport & Arp Config Controls ----
        partHeaderLabel.setJustificationType(juce::Justification::centredLeft);
        addAndMakeVisible(partHeaderLabel);

        modeBox.addItem("Off", 1);
        modeBox.addItem("Up", 2);
        modeBox.addItem("Down", 3);
        modeBox.addItem("Up/Down", 4);
        modeBox.addItem("Random", 5);
        modeBox.addItem("Chord", 6);
        modeBox.addItem("As Played", 7);
        modeBox.onChange = [this] {
            getActivePart().arpConfig.mode = static_cast<Redtails::Synth::ArpMode>(modeBox.getSelectedId() - 1);
            repaint();
        };
        addAndMakeVisible(modeBox);

        rateBox.addItem("1/4", 1);
        rateBox.addItem("1/8", 2);
        rateBox.addItem("1/8T", 3);
        rateBox.addItem("1/16", 4);
        rateBox.addItem("1/16T", 5);
        rateBox.addItem("1/32", 6);
        rateBox.onChange = [this] {
            getActivePart().arpConfig.rate = static_cast<Redtails::Synth::ArpRateDivision>(rateBox.getSelectedId() - 1);
        };
        addAndMakeVisible(rateBox);

        octaveBox.addItem("1 Oct", 1);
        octaveBox.addItem("2 Oct", 2);
        octaveBox.addItem("3 Oct", 3);
        octaveBox.addItem("4 Oct", 4);
        octaveBox.onChange = [this] {
            getActivePart().arpConfig.octaveRange = std::clamp(octaveBox.getSelectedId(), 1, 4);
        };
        addAndMakeVisible(octaveBox);

        stepsSlider.setSliderStyle(juce::Slider::LinearBar);
        stepsSlider.setRange(1.0, 32.0, 1.0);
        stepsSlider.textFromValueFunction = [](double v) { return "Steps: " + juce::String(static_cast<int>(v)); };
        stepsSlider.onValueChange = [this] {
            getActivePart().arpConfig.numSteps = std::clamp(static_cast<int>(stepsSlider.getValue()), 1, 32);
            repaint();
        };
        addAndMakeVisible(stepsSlider);

        swingSlider.setSliderStyle(juce::Slider::LinearBar);
        swingSlider.setRange(0.0, 75.0, 1.0);
        swingSlider.textFromValueFunction = [](double v) { return "Swing: " + juce::String(static_cast<int>(v)) + "%"; };
        swingSlider.onValueChange = [this] {
            getActivePart().arpConfig.swing01 = static_cast<float>(swingSlider.getValue()) * 0.01f;
        };
        addAndMakeVisible(swingSlider);

        latchBtn.setButtonText("LATCH");
        latchBtn.setClickingTogglesState(true);
        latchBtn.onClick = [this] {
            getActivePart().arpConfig.holdLatch = latchBtn.getToggleState();
        };
        addAndMakeVisible(latchBtn);

        syncBtn.setButtonText("HOST SYNC");
        syncBtn.setClickingTogglesState(true);
        syncBtn.onClick = [this] {
            getActivePart().arpConfig.syncToHost = syncBtn.getToggleState();
        };
        addAndMakeVisible(syncBtn);

        // ---- Row 2: Lane Selector & Quick Pattern Generators ----
        velLaneBtn.setButtonText("VELOCITY");
        velLaneBtn.onClick = [this] { setEditLane(EditLane::Velocity); };
        addAndMakeVisible(velLaneBtn);

        gateLaneBtn.setButtonText("GATE LEN");
        gateLaneBtn.onClick = [this] { setEditLane(EditLane::Gate); };
        addAndMakeVisible(gateLaneBtn);

        modLaneBtn.setButtonText("MOD MATRIX");
        modLaneBtn.onClick = [this] { setEditLane(EditLane::ModMatrix); };
        addAndMakeVisible(modLaneBtn);

        fillAllBtn.setButtonText("ALL ON");
        fillAllBtn.onClick = [this] {
            auto& arp = getActivePart().arpeggiator;
            for (int i = 0; i < Redtails::Synth::ArpeggiatorEngine::kMaxSteps; ++i) {
                arp.getStep(i).active = true;
                arp.getStep(i).tie = false;
            }
            repaint();
        };
        addAndMakeVisible(fillAllBtn);

        clearBtn.setButtonText("CLEAR");
        clearBtn.onClick = [this] {
            auto& arp = getActivePart().arpeggiator;
            for (int i = 0; i < Redtails::Synth::ArpeggiatorEngine::kMaxSteps; ++i) {
                arp.getStep(i).active = false;
                arp.getStep(i).tie = false;
            }
            repaint();
        };
        addAndMakeVisible(clearBtn);

        rampBtn.setButtonText("RAMP");
        rampBtn.onClick = [this] {
            auto& part = getActivePart();
            const int n = std::max(1, part.arpConfig.numSteps);
            for (int i = 0; i < Redtails::Synth::ArpeggiatorEngine::kMaxSteps; ++i) {
                const float frac = static_cast<float>(i % n) / static_cast<float>(std::max(1, n - 1));
                auto& st = part.arpeggiator.getStep(i);
                if (activeLane == EditLane::Velocity)
                    st.velocity = static_cast<uint8_t>(std::clamp(40 + static_cast<int>(frac * 87.0f), 1, 127));
                else if (activeLane == EditLane::Gate)
                    st.gateLength01 = 0.15f + frac * 0.80f;
                else
                    st.modValue = frac;
            }
            repaint();
        };
        addAndMakeVisible(rampBtn);

        randomBtn.setButtonText("RANDOM");
        randomBtn.onClick = [this] {
            auto& arp = getActivePart().arpeggiator;
            juce::Random rng;
            for (int i = 0; i < Redtails::Synth::ArpeggiatorEngine::kMaxSteps; ++i) {
                auto& st = arp.getStep(i);
                if (activeLane == EditLane::Velocity)
                    st.velocity = static_cast<uint8_t>(rng.nextInt(juce::Range<int>(45, 127)));
                else if (activeLane == EditLane::Gate)
                    st.gateLength01 = 0.15f + rng.nextFloat() * 0.80f;
                else
                    st.modValue = rng.nextFloat();
            }
            repaint();
        };
        addAndMakeVisible(randomBtn);

        refreshFromEngine();
        startTimerHz(30);
    }

    ~ArpeggiatorGridView() override {
        stopTimer();
    }

    void setEditLane(EditLane lane) {
        activeLane = lane;
        refreshFromEngine();
    }

    void refreshFromEngine() {
        const int partIdx = engine.getActiveEditPart();
        const auto& part = engine.getPart(partIdx);
        const auto& cfg = part.arpConfig;
        const auto pal = themeEngine.getCurrentPalette();

        partHeaderLabel.setText("PART " + juce::String(partIdx + 1) + "  |  32-STEP ARP", juce::dontSendNotification);
        modeBox.setSelectedId(static_cast<int>(cfg.mode) + 1, juce::dontSendNotification);
        rateBox.setSelectedId(static_cast<int>(cfg.rate) + 1, juce::dontSendNotification);
        octaveBox.setSelectedId(std::clamp(cfg.octaveRange, 1, 4), juce::dontSendNotification);
        stepsSlider.setValue(cfg.numSteps, juce::dontSendNotification);
        swingSlider.setValue(cfg.swing01 * 100.0f, juce::dontSendNotification);
        latchBtn.setToggleState(cfg.holdLatch, juce::dontSendNotification);
        syncBtn.setToggleState(cfg.syncToHost, juce::dontSendNotification);

        const auto inactiveCol = juce::Colour(0xff1a2230);
        velLaneBtn.setColour(juce::TextButton::buttonColourId,  activeLane == EditLane::Velocity  ? pal.accentPrimary : inactiveCol);
        gateLaneBtn.setColour(juce::TextButton::buttonColourId, activeLane == EditLane::Gate      ? pal.accentPrimary : inactiveCol);
        modLaneBtn.setColour(juce::TextButton::buttonColourId,  activeLane == EditLane::ModMatrix ? pal.accentPrimary : inactiveCol);

        repaint();
    }

    void paint(juce::Graphics& g) override {
        const auto pal = themeEngine.getCurrentPalette();
        g.fillAll(pal.chassisTop);

        const auto& part = getActivePart();
        const int numActiveSteps = std::clamp(part.arpConfig.numSteps, 1, 32);
        const int playheadStep = (part.arpConfig.mode != Redtails::Synth::ArpMode::Off)
                                     ? part.arpeggiator.getCurrentStepIndex()
                                     : -1;

        const auto grid = getGridBounds();
        if (grid.isEmpty()) return;

        // Grid frame
        g.setColour(juce::Colour(0xff0d121a));
        g.fillRoundedRectangle(grid.toFloat(), 5.0f);
        g.setColour(juce::Colour(0xff263244));
        g.drawRoundedRectangle(grid.toFloat(), 5.0f, 1.0f);

        const auto barArea    = getBarArea();
        const auto activeRow  = getActiveRowArea();
        const auto tieRow     = getTieRowArea();
        const auto labelRow   = getStepNumberRowArea();

        const float colW = static_cast<float>(barArea.getWidth()) / 32.0f;

        // Horizontal reference lines (25%, 50%, 75%)
        g.setColour(juce::Colour(0xff1d2736));
        for (int q = 1; q <= 3; ++q) {
            const float y = barArea.getY() + barArea.getHeight() * (static_cast<float>(q) * 0.25f);
            g.drawHorizontalLine(static_cast<int>(y), static_cast<float>(barArea.getX()), static_cast<float>(barArea.getRight()));
        }

        for (int i = 0; i < 32; ++i) {
            const auto& st = part.arpeggiator.getStep(i);
            const bool inRange = (i < numActiveSteps);
            const bool isPlayhead = (i == playheadStep && inRange);
            const float x = barArea.getX() + static_cast<float>(i) * colW;
            const float pad = 2.0f;

            // Beat group background tint (every 4 steps)
            if ((i / 4) % 2 == 1) {
                g.setColour(juce::Colour(0x14ffffff));
                g.fillRect(x, static_cast<float>(barArea.getY()), colW, static_cast<float>(barArea.getHeight()));
            }

            // Playhead highlight column
            if (isPlayhead) {
                g.setColour(pal.accentPrimary.withAlpha(0.18f));
                g.fillRect(x, static_cast<float>(grid.getY()), colW, static_cast<float>(grid.getHeight()));
            }

            // Normalized bar value for the currently selected lane
            float val01 = 0.0f;
            if (activeLane == EditLane::Velocity)
                val01 = static_cast<float>(st.velocity) / 127.0f;
            else if (activeLane == EditLane::Gate)
                val01 = std::clamp(st.gateLength01, 0.0f, 1.0f);
            else
                val01 = std::clamp(st.modValue, 0.0f, 1.0f);

            const float barH = std::max(2.0f, val01 * static_cast<float>(barArea.getHeight() - 4));
            const float barY = static_cast<float>(barArea.getBottom() - 2) - barH;

            juce::Colour barCol = pal.accentPrimary;
            if (activeLane == EditLane::Gate)      barCol = juce::Colour(0xff38d9a9);
            else if (activeLane == EditLane::ModMatrix) barCol = juce::Colour(0xffff922b);

            if (!inRange)       barCol = barCol.withAlpha(0.15f);
            else if (!st.active) barCol = barCol.withAlpha(0.28f);
            else if (isPlayhead) barCol = barCol.brighter(0.35f);

            g.setColour(barCol);
            g.fillRoundedRectangle(x + pad, barY, std::max(2.0f, colW - pad * 2.0f), barH, 2.0f);

            // Step Active toggle cell
            auto actRect = juce::Rectangle<float>(x + pad, static_cast<float>(activeRow.getY() + 2),
                                                  std::max(2.0f, colW - pad * 2.0f),
                                                  static_cast<float>(activeRow.getHeight() - 4));
            g.setColour(st.active
                            ? pal.accentPrimary.withAlpha(inRange ? 0.9f : 0.2f)
                            : juce::Colour(0xff1a2230));
            g.fillRoundedRectangle(actRect, 2.0f);

            // Step Tie toggle cell
            auto tieRect = juce::Rectangle<float>(x + pad, static_cast<float>(tieRow.getY() + 2),
                                                  std::max(2.0f, colW - pad * 2.0f),
                                                  static_cast<float>(tieRow.getHeight() - 4));
            g.setColour(st.tie
                            ? juce::Colour(0xffffb830).withAlpha(inRange ? 0.95f : 0.2f)
                            : juce::Colour(0xff161c26));
            g.fillRoundedRectangle(tieRect, 2.0f);

            // Step number label (1..32)
            g.setColour(inRange ? (isPlayhead ? pal.accentPrimary : juce::Colour(0xff9aa8be))
                                : juce::Colour(0xff3e4a5d));
            g.setFont(10.0f);
            g.drawText(juce::String(i + 1),
                       static_cast<int>(x), labelRow.getY(),
                       static_cast<int>(colW), labelRow.getHeight(),
                       juce::Justification::centred, false);
        }

        // Row captions on left edge
        g.setColour(juce::Colour(0xff8a98b0));
        g.setFont(10.5f);
        g.drawText("ON",  grid.getX() + 4, activeRow.getY(), 24, activeRow.getHeight(), juce::Justification::centredLeft);
        g.drawText("TIE", grid.getX() + 4, tieRow.getY(),    24, tieRow.getHeight(),    juce::Justification::centredLeft);
    }

    void resized() override {
        auto area = getLocalBounds().reduced(6, 4);

        // Row 1: Global Arp settings
        auto row1 = area.removeFromTop(28);
        partHeaderLabel.setBounds(row1.removeFromLeft(160));
        row1.removeFromLeft(6);
        modeBox.setBounds(row1.removeFromLeft(95));
        row1.removeFromLeft(4);
        rateBox.setBounds(row1.removeFromLeft(66));
        row1.removeFromLeft(4);
        octaveBox.setBounds(row1.removeFromLeft(66));
        row1.removeFromLeft(4);
        stepsSlider.setBounds(row1.removeFromLeft(88));
        row1.removeFromLeft(4);
        swingSlider.setBounds(row1.removeFromLeft(92));
        row1.removeFromLeft(6);
        latchBtn.setBounds(row1.removeFromLeft(64));
        row1.removeFromLeft(4);
        syncBtn.setBounds(row1.removeFromLeft(84));

        area.removeFromTop(6);

        // Row 2: Lane switcher & pattern utilities
        auto row2 = area.removeFromTop(26);
        velLaneBtn.setBounds(row2.removeFromLeft(88));
        row2.removeFromLeft(4);
        gateLaneBtn.setBounds(row2.removeFromLeft(88));
        row2.removeFromLeft(4);
        modLaneBtn.setBounds(row2.removeFromLeft(96));

        randomBtn.setBounds(row2.removeFromRight(70));
        row2.removeFromRight(4);
        rampBtn.setBounds(row2.removeFromRight(62));
        row2.removeFromRight(4);
        clearBtn.setBounds(row2.removeFromRight(62));
        row2.removeFromRight(4);
        fillAllBtn.setBounds(row2.removeFromRight(66));
    }

    void mouseDown(const juce::MouseEvent& e) override {
        handleGridPointer(e.getPosition(), true);
    }

    void mouseDrag(const juce::MouseEvent& e) override {
        handleGridPointer(e.getPosition(), false);
    }

private:
    void timerCallback() override {
        if (!isVisible())
            return;
        const int cur = getActivePart().arpeggiator.getCurrentStepIndex();
        if (cur != lastPaintedStep) {
            lastPaintedStep = cur;
            repaint();
        }
    }

    Redtails::Synth::SynthPart& getActivePart() noexcept {
        return engine.getPart(engine.getActiveEditPart());
    }

    const Redtails::Synth::SynthPart& getActivePart() const noexcept {
        return engine.getPart(engine.getActiveEditPart());
    }

    juce::Rectangle<int> getGridBounds() const noexcept {
        return getLocalBounds().reduced(6, 4).withTrimmedTop(66);
    }

    juce::Rectangle<int> getBarArea() const noexcept {
        auto g = getGridBounds().reduced(4, 4);
        g.removeFromLeft(28); // Room for ON / TIE captions
        g.removeFromBottom(58);
        return g;
    }

    juce::Rectangle<int> getActiveRowArea() const noexcept {
        auto g = getGridBounds().reduced(4, 4);
        g.removeFromLeft(28);
        return g.removeFromBottom(56).removeFromTop(20);
    }

    juce::Rectangle<int> getTieRowArea() const noexcept {
        auto g = getGridBounds().reduced(4, 4);
        g.removeFromLeft(28);
        return g.removeFromBottom(36).removeFromTop(20);
    }

    juce::Rectangle<int> getStepNumberRowArea() const noexcept {
        auto g = getGridBounds().reduced(4, 4);
        g.removeFromLeft(28);
        return g.removeFromBottom(16);
    }

    void handleGridPointer(juce::Point<int> pt, bool isClickStart) noexcept {
        const auto barArea = getBarArea();
        const auto actRow  = getActiveRowArea();
        const auto tieRow  = getTieRowArea();

        if (pt.x < barArea.getX() || pt.x >= barArea.getRight())
            return;

        const float normX = static_cast<float>(pt.x - barArea.getX()) / static_cast<float>(std::max(1, barArea.getWidth()));
        const int stepIdx = std::clamp(static_cast<int>(normX * 32.0f), 0, 31);
        auto& st = getActivePart().arpeggiator.getStep(stepIdx);

        if (isClickStart) {
            if (barArea.contains(pt))      dragZone = DragZone::Bars;
            else if (actRow.contains(pt))  { dragZone = DragZone::Active; dragToggleState = !st.active; }
            else if (tieRow.contains(pt))  { dragZone = DragZone::Tie;    dragToggleState = !st.tie; }
            else                           dragZone = DragZone::None;
        }

        if (dragZone == DragZone::Bars) {
            const float normY = 1.0f - (static_cast<float>(pt.y - barArea.getY()) / static_cast<float>(std::max(1, barArea.getHeight())));
            const float val01 = std::clamp(normY, 0.0f, 1.0f);

            if (activeLane == EditLane::Velocity)
                st.velocity = static_cast<uint8_t>(std::clamp(static_cast<int>(std::round(val01 * 126.0f)) + 1, 1, 127));
            else if (activeLane == EditLane::Gate)
                st.gateLength01 = std::clamp(0.10f + val01 * 0.90f, 0.10f, 1.0f);
            else
                st.modValue = val01;
        } else if (dragZone == DragZone::Active) {
            st.active = dragToggleState;
        } else if (dragZone == DragZone::Tie) {
            st.tie = dragToggleState;
        }

        repaint();
    }

    enum class DragZone { None, Bars, Active, Tie };

    Redtails::Synth::MultiTimbralEngine& engine;
    CyberThemeEngine& themeEngine;
    EditLane activeLane = EditLane::Velocity;
    DragZone dragZone = DragZone::None;
    bool dragToggleState = true;
    int lastPaintedStep = -1;

    juce::Label partHeaderLabel;
    juce::ComboBox modeBox, rateBox, octaveBox;
    juce::Slider stepsSlider, swingSlider;
    juce::TextButton latchBtn, syncBtn;
    juce::TextButton velLaneBtn, gateLaneBtn, modLaneBtn;
    juce::TextButton fillAllBtn, clearBtn, rampBtn, randomBtn;
};

} // namespace Redtails::UI
