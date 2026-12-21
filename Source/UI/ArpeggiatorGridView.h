#pragma once
#include <JuceHeader.h>
#include <algorithm>
#include <array>
#include <cmath>
#include "CyberThemeEngine.h"
#include "../Synth/MultiTimbralEngine.h"

namespace Redtails::UI {

// PEACH Polymetric-Inspired Hardware Rack Arpeggiator & Patch Parameter Sequencer
// 7 Independent Polymetric Lanes: Gate, Hold/Tie, Octave, Velocity, + 3 Assignable Patch Param Lanes
class ArpeggiatorGridView : public juce::Component,
                            private juce::Timer {
public:
    ArpeggiatorGridView(Redtails::Synth::MultiTimbralEngine& engineRef,
                        CyberThemeEngine& themeRef)
        : engine(engineRef),
          themeEngine(themeRef)
    {
        setOpaque(false);

        // ---- Top Rack Control Strip ----
        partHeaderLabel.setJustificationType(juce::Justification::centredLeft);
        partHeaderLabel.setFont(juce::FontOptions(11.0f, juce::Font::bold));
        addAndMakeVisible(partHeaderLabel);

        for (int i = 0; i < Redtails::Synth::ArpeggiatorEngine::kNumFactoryPatterns; ++i)
            patternBox.addItem(Redtails::Synth::ArpeggiatorEngine::getFactoryPatternName(i), i + 1);
        patternBox.onChange = [this] {
            auto& part = getActivePart();
            const int idx = std::max(0, patternBox.getSelectedId() - 1);
            part.updateArpeggiatorState([&](auto& config, auto& arpeggiator) {
                arpeggiator.loadFactoryPattern(idx, config);
            });
            refreshFromEngine();
        };
        addAndMakeVisible(patternBox);

        modeBox.addItem("Off", 1);
        modeBox.addItem("Up", 2);
        modeBox.addItem("Down", 3);
        modeBox.addItem("Up/Down", 4);
        modeBox.addItem("Random", 5);
        modeBox.addItem("Chord", 6);
        modeBox.addItem("As Played", 7);
        modeBox.addItem("Down/Up", 8);
        modeBox.addItem("Converge", 9);
        modeBox.addItem("Diverge", 10);
        modeBox.onChange = [this] {
            getActivePart().updateArpeggiatorState([this](auto& config, auto&) {
                config.mode = static_cast<Redtails::Synth::ArpMode>(modeBox.getSelectedId() - 1);
            });
            repaint();
        };
        addAndMakeVisible(modeBox);

        rateBox.addItem("1/4", 1);
        rateBox.addItem("1/8", 2);
        rateBox.addItem("1/8T", 3);
        rateBox.addItem("1/16", 4);
        rateBox.addItem("1/16T", 5);
        rateBox.addItem("1/32", 6);
        rateBox.addItem("1/2", 7);
        rateBox.addItem("1/4T", 8);
        rateBox.onChange = [this] {
            getActivePart().updateArpeggiatorState([this](auto& config, auto&) {
                config.rate = static_cast<Redtails::Synth::ArpRateDivision>(rateBox.getSelectedId() - 1);
            });
        };
        addAndMakeVisible(rateBox);

        octaveBox.addItem("1 Oct", 1);
        octaveBox.addItem("2 Oct", 2);
        octaveBox.addItem("3 Oct", 3);
        octaveBox.addItem("4 Oct", 4);
        octaveBox.onChange = [this] {
            getActivePart().updateArpeggiatorState([this](auto& config, auto&) {
                config.octaveRange = std::clamp(octaveBox.getSelectedId(), 1, 4);
            });
        };
        addAndMakeVisible(octaveBox);

        static constexpr const char* kScaleNames[11] = {
            "Chromatic", "Major", "Minor", "Dorian", "Phrygian",
            "Lydian", "Mixolydian", "Pent Maj", "Pent Min", "Harm Min", "Blues"
        };
        for (int i = 0; i < 11; ++i) scaleBox.addItem(kScaleNames[i], i + 1);
        scaleBox.onChange = [this] {
            getActivePart().updateArpeggiatorState([this](auto& config, auto&) {
                config.scaleType = static_cast<Redtails::Synth::ArpScaleType>(scaleBox.getSelectedId() - 1);
            });
        };
        addAndMakeVisible(scaleBox);

        static constexpr const char* kRootNames[12] = {
            "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"
        };
        for (int i = 0; i < 12; ++i) rootBox.addItem(kRootNames[i], i + 1);
        rootBox.onChange = [this] {
            getActivePart().updateArpeggiatorState([this](auto& config, auto&) {
                config.scaleRoot = std::clamp(rootBox.getSelectedId() - 1, 0, 11);
            });
        };
        addAndMakeVisible(rootBox);

        gateSlider.setSliderStyle(juce::Slider::LinearBar);
        gateSlider.setRange(10.0, 99.0, 1.0);
        gateSlider.textFromValueFunction = [](double v) { return "Gate: " + juce::String(static_cast<int>(v)) + "%"; };
        gateSlider.onValueChange = [this] {
            getActivePart().updateArpeggiatorState([this](auto& config, auto&) {
                config.globalGate01 = static_cast<float>(gateSlider.getValue()) * 0.01f;
            });
        };
        addAndMakeVisible(gateSlider);

        swingSlider.setSliderStyle(juce::Slider::LinearBar);
        swingSlider.setRange(0.0, 75.0, 1.0);
        swingSlider.textFromValueFunction = [](double v) { return "Swing: " + juce::String(static_cast<int>(v)) + "%"; };
        swingSlider.onValueChange = [this] {
            getActivePart().updateArpeggiatorState([this](auto& config, auto&) {
                config.swing01 = static_cast<float>(swingSlider.getValue()) * 0.01f;
            });
        };
        addAndMakeVisible(swingSlider);

        latchBtn.setButtonText("LATCH");
        latchBtn.setClickingTogglesState(true);
        latchBtn.onClick = [this] {
            getActivePart().updateArpeggiatorState([this](auto& config, auto&) {
                config.holdLatch = latchBtn.getToggleState();
            });
        };
        addAndMakeVisible(latchBtn);

        syncBtn.setButtonText("SYNC");
        syncBtn.setClickingTogglesState(true);
        syncBtn.onClick = [this] {
            getActivePart().updateArpeggiatorState([this](auto& config, auto&) {
                config.syncToHost = syncBtn.getToggleState();
            });
        };
        addAndMakeVisible(syncBtn);

        diceAllBtn.setButtonText("DICE ALL");
        diceAllBtn.getProperties().set("secondaryAccent", true);
        diceAllBtn.onClick = [this] {
            auto& part = getActivePart();
            part.updateArpeggiatorState([](auto& config, auto& arpeggiator) {
                for (int l = 0; l < kNumLanes; ++l)
                    arpeggiator.randomizeLane(l, config.lanes[static_cast<size_t>(l)].length);
            });
            repaint();
        };
        addAndMakeVisible(diceAllBtn);

        // ---- Per-Lane Controls (7 Polymetric Lanes) ----
        static constexpr const char* kModDestNames[23] = {
            "Off",
            "Osc 1 Pitch", "Osc 1 Wave Pos", "Osc 2 Pitch", "Osc 3 Pitch",
            "Unison Detune", "Osc 2 Mix", "Osc 3 Mix", "Sub Mix",
            "Filter 1 Cutoff", "Filter 1 Res", "Filter 1 Drive", "SEM Morph",
            "Filter 2 Cutoff", "Filter 2 Res", "Voice Spread",
            "LFO 1 Rate", "LFO 2 Rate", "Chorus Mix", "Delay Mix",
            "Phaser Mix", "Reverb Mix", "Master Gain"
        };

        for (int l = 0; l < kNumLanes; ++l) {
            auto& ctrl = laneControls[static_cast<size_t>(l)];

            ctrl.enableBtn.setButtonText("ON");
            ctrl.enableBtn.setClickingTogglesState(true);
            ctrl.enableBtn.onClick = [this, l] {
                getActivePart().updateArpeggiatorState([this, l](auto& config, auto&) {
                    config.lanes[static_cast<size_t>(l)].enabled =
                        laneControls[static_cast<size_t>(l)].enableBtn.getToggleState();
                });
                repaint();
            };
            addAndMakeVisible(ctrl.enableBtn);

            ctrl.lenDecBtn.setButtonText("-");
            ctrl.lenDecBtn.setTooltip("Decrease lane step count");
            ctrl.lenDecBtn.onClick = [this, l] {
                auto& s = laneControls[static_cast<size_t>(l)].lenSlider;
                s.setValue(std::max(1.0, s.getValue() - 1.0), juce::sendNotificationSync);
            };
            addAndMakeVisible(ctrl.lenDecBtn);

            ctrl.lenSlider.setSliderStyle(juce::Slider::LinearBar);
            ctrl.lenSlider.setRange(1.0, 32.0, 1.0);
            ctrl.lenSlider.setTooltip("Drag or double-click to set lane step count (1-32)");
            ctrl.lenSlider.textFromValueFunction = [](double v) { return "STEPS: " + juce::String(static_cast<int>(v)); };
            ctrl.lenSlider.onValueChange = [this, l] {
                const int len = std::clamp(static_cast<int>(laneControls[static_cast<size_t>(l)].lenSlider.getValue()), 1, 32);
                getActivePart().updateArpeggiatorState([l, len](auto& config, auto&) {
                    config.lanes[static_cast<size_t>(l)].length = len;
                    if (l == 0) config.numSteps = len;
                });
                repaint();
            };
            addAndMakeVisible(ctrl.lenSlider);

            ctrl.lenIncBtn.setButtonText("+");
            ctrl.lenIncBtn.setTooltip("Increase lane step count");
            ctrl.lenIncBtn.onClick = [this, l] {
                auto& s = laneControls[static_cast<size_t>(l)].lenSlider;
                s.setValue(std::min(32.0, s.getValue() + 1.0), juce::sendNotificationSync);
            };
            addAndMakeVisible(ctrl.lenIncBtn);

            ctrl.dirBox.addItem("FWD", 1);
            ctrl.dirBox.addItem("REV", 2);
            ctrl.dirBox.addItem("PND", 3);
            ctrl.dirBox.addItem("RND", 4);
            ctrl.dirBox.setTooltip("Lane playback direction");
            ctrl.dirBox.onChange = [this, l] {
                getActivePart().updateArpeggiatorState([this, l](auto& config, auto&) {
                    config.lanes[static_cast<size_t>(l)].direction =
                        static_cast<Redtails::Synth::ArpLaneDirection>(
                            laneControls[static_cast<size_t>(l)].dirBox.getSelectedId() - 1);
                });
            };
            addAndMakeVisible(ctrl.dirBox);

            ctrl.shiftLeftBtn.setButtonText("< SHIFT");
            ctrl.shiftLeftBtn.setTooltip("Rotate lane steps left");
            ctrl.shiftLeftBtn.onClick = [this, l] {
                auto& part = getActivePart();
                part.updateArpeggiatorState([l](auto& config, auto& arpeggiator) {
                    arpeggiator.shiftLane(l, -1, config.lanes[static_cast<size_t>(l)].length);
                });
                repaint();
            };
            addAndMakeVisible(ctrl.shiftLeftBtn);

            ctrl.shiftRightBtn.setButtonText("SHIFT >");
            ctrl.shiftRightBtn.setTooltip("Rotate lane steps right");
            ctrl.shiftRightBtn.onClick = [this, l] {
                auto& part = getActivePart();
                part.updateArpeggiatorState([l](auto& config, auto& arpeggiator) {
                    arpeggiator.shiftLane(l, 1, config.lanes[static_cast<size_t>(l)].length);
                });
                repaint();
            };
            addAndMakeVisible(ctrl.shiftRightBtn);

            ctrl.diceBtn.setButtonText("DICE");
            ctrl.diceBtn.setTooltip("Randomize unlocked steps (Right-click any step to lock)");
            ctrl.diceBtn.onClick = [this, l] {
                auto& part = getActivePart();
                part.updateArpeggiatorState([l](auto& config, auto& arpeggiator) {
                    arpeggiator.randomizeLane(l, config.lanes[static_cast<size_t>(l)].length);
                });
                repaint();
            };
            addAndMakeVisible(ctrl.diceBtn);
        }

        // 3 Assignable Patch Parameter Lane Controls (Dest + Depth + Bipolar)
        for (int p = 0; p < 3; ++p) {
            auto& pc = paramControls[static_cast<size_t>(p)];
            for (int d = 0; d < 23; ++d)
                pc.destBox.addItem(kModDestNames[d], d + 1);
            pc.destBox.onChange = [this, p] {
                getActivePart().updateArpeggiatorState([this, p](auto& config, auto&) {
                    config.paramLanes[static_cast<size_t>(p)].destIndex =
                        std::clamp(paramControls[static_cast<size_t>(p)].destBox.getSelectedId() - 1, 0, 22);
                });
            };
            addAndMakeVisible(pc.destBox);

            pc.depthSlider.setSliderStyle(juce::Slider::LinearBar);
            pc.depthSlider.setRange(-100.0, 100.0, 1.0);
            pc.depthSlider.textFromValueFunction = [](double v) { return juce::String(static_cast<int>(v)) + "%"; };
            pc.depthSlider.onValueChange = [this, p] {
                getActivePart().updateArpeggiatorState([this, p](auto& config, auto&) {
                    config.paramLanes[static_cast<size_t>(p)].depth =
                        static_cast<float>(paramControls[static_cast<size_t>(p)].depthSlider.getValue()) * 0.01f;
                });
            };
            addAndMakeVisible(pc.depthSlider);

            pc.bipolarBtn.setButtonText("BI");
            pc.bipolarBtn.setClickingTogglesState(true);
            pc.bipolarBtn.onClick = [this, p] {
                getActivePart().updateArpeggiatorState([this, p](auto& config, auto&) {
                    config.paramLanes[static_cast<size_t>(p)].bipolar =
                        paramControls[static_cast<size_t>(p)].bipolarBtn.getToggleState();
                });
                repaint();
            };
            addAndMakeVisible(pc.bipolarBtn);
        }

        refreshFromEngine();
        startTimerHz(30);
    }

    ~ArpeggiatorGridView() override {
        stopTimer();
    }

    void refreshFromEngine() {
        const int partIdx = engine.getActiveEditPart();
        const auto& part = engine.getPart(partIdx);
        const auto state = part.getArpeggiatorStateSnapshot();
        const auto& cfg = state.config;

        partHeaderLabel.setText("PART " + juce::String(partIdx + 1) + " // POLYMETRIC ARP", juce::dontSendNotification);
        patternBox.setSelectedId(std::clamp(cfg.activePatternIndex, 0, Redtails::Synth::ArpeggiatorEngine::kNumFactoryPatterns - 1) + 1, juce::dontSendNotification);
        modeBox.setSelectedId(static_cast<int>(cfg.mode) + 1, juce::dontSendNotification);
        rateBox.setSelectedId(static_cast<int>(cfg.rate) + 1, juce::dontSendNotification);
        octaveBox.setSelectedId(std::clamp(cfg.octaveRange, 1, 4), juce::dontSendNotification);
        scaleBox.setSelectedId(static_cast<int>(cfg.scaleType) + 1, juce::dontSendNotification);
        rootBox.setSelectedId(std::clamp(cfg.scaleRoot, 0, 11) + 1, juce::dontSendNotification);
        gateSlider.setValue(cfg.globalGate01 * 100.0f, juce::dontSendNotification);
        swingSlider.setValue(cfg.swing01 * 100.0f, juce::dontSendNotification);
        latchBtn.setToggleState(cfg.holdLatch, juce::dontSendNotification);
        syncBtn.setToggleState(cfg.syncToHost, juce::dontSendNotification);

        for (int l = 0; l < kNumLanes; ++l) {
            const auto& lCfg = cfg.lanes[static_cast<size_t>(l)];
            auto& ctrl = laneControls[static_cast<size_t>(l)];
            ctrl.enableBtn.setToggleState(lCfg.enabled, juce::dontSendNotification);
            ctrl.lenSlider.setValue(lCfg.length, juce::dontSendNotification);
            ctrl.dirBox.setSelectedId(static_cast<int>(lCfg.direction) + 1, juce::dontSendNotification);
        }

        for (int p = 0; p < 3; ++p) {
            const auto& pCfg = cfg.paramLanes[static_cast<size_t>(p)];
            auto& pc = paramControls[static_cast<size_t>(p)];
            pc.destBox.setSelectedId(std::clamp(pCfg.destIndex, 0, 22) + 1, juce::dontSendNotification);
            pc.depthSlider.setValue(pCfg.depth * 100.0f, juce::dontSendNotification);
            pc.bipolarBtn.setToggleState(pCfg.bipolar, juce::dontSendNotification);
        }

        repaint();
    }

    void paint(juce::Graphics& g) override {
        const auto pal = themeEngine.getCurrentPalette();
        partHeaderLabel.setColour(juce::Label::textColourId, pal.accentPrimary);

        const auto& part = getActivePart();
        const auto state = part.getArpeggiatorStateSnapshot();
        const auto& cfg = state.config;
        const bool isRunning = (cfg.mode != Redtails::Synth::ArpMode::Off);

        // 1. Top Control Rack Panel
        if (!topPanelBounds.isEmpty()) {
            drawBeveledPanel(g, topPanelBounds.toFloat(), 6.0f, pal.moduleBg, pal.borderSubtle);
            auto hdr = topPanelBounds.toFloat().withHeight(22.0f);
            g.setColour(pal.subCardBg);
            g.fillRoundedRectangle(hdr.reduced(1.0f), 5.0f);
            g.setColour(pal.textMuted);
            g.setFont(juce::FontOptions(9.0f, juce::Font::bold));
            g.drawText("RIGHT-CLICK ANY STEP TO LOCK FOR DICE", hdr.reduced(10.0f, 0.0f), juce::Justification::centredRight);
        }

        // 2. Main Polymetric Lanes Rack Panel
        if (!lanesPanelBounds.isEmpty()) {
            drawBeveledPanel(g, lanesPanelBounds.toFloat(), 6.0f, pal.moduleBg, pal.borderSubtle);
        }

        static constexpr const char* kLaneTitles[kNumLanes] = {
            "GATE", "HOLD", "OCTAVE", "VELOCITY", "PARAM 1", "PARAM 2", "PARAM 3"
        };

        for (int l = 0; l < kNumLanes; ++l) {
            const auto rowRect = laneRowBounds[static_cast<size_t>(l)];
            const auto gridRect = laneGridBounds[static_cast<size_t>(l)];
            if (rowRect.isEmpty() || gridRect.isEmpty()) continue;

            const auto& lCfg = cfg.lanes[static_cast<size_t>(l)];
            const int len = std::clamp(lCfg.length, 1, 32);
            const int playhead = isRunning ? part.getArpeggiatorLanePlayhead(l) : -1;

            juce::Colour laneCol = pal.accentPrimary;
            if (l == 1)      laneCol = pal.accentPrimary.interpolatedWith(pal.accentTertiary, 0.45f);
            else if (l == 2) laneCol = pal.accentTertiary;
            else if (l == 3) laneCol = pal.accentTertiary.interpolatedWith(pal.accentPrimary, 0.35f);
            else if (l >= 4) laneCol = pal.accentSecondary;

            // Left control sub-card
            auto leftCard = rowRect.withRight(gridRect.getX() - 6);
            drawRecessedSubCard(g, leftCard.toFloat(), 4.0f, pal.subCardBg, pal.borderSubtle.withAlpha(0.75f));

            // Lane title badge
            g.setColour(lCfg.enabled ? laneCol : pal.textMuted.withAlpha(0.45f));
            g.setFont(juce::FontOptions(9.5f, juce::Font::bold));
            g.drawText(kLaneTitles[l], leftCard.getX() + 6, leftCard.getY() + 3, 60, 18, juce::Justification::centredLeft);

            // Recessed step well
            drawRecessedSubCard(g, gridRect.toFloat(), 4.0f, pal.scopeBg, pal.borderSubtle);

            const auto inner = gridRect.reduced(3, 3);
            const float colW = static_cast<float>(inner.getWidth()) / 32.0f;

            // Midline for bipolar / octave lanes
            if (l == 2 || (l >= 4 && cfg.paramLanes[static_cast<size_t>(l - 4)].bipolar)) {
                g.setColour(pal.borderSubtle.withAlpha(0.45f));
                g.drawHorizontalLine(inner.getCentreY(), static_cast<float>(inner.getX()), static_cast<float>(inner.getRight()));
            }

            for (int i = 0; i < 32; ++i) {
                const auto& st = state.steps[static_cast<size_t>(i)];
                const bool inRange = (i < len);
                const bool isHead = (i == playhead && inRange && lCfg.enabled);
                const float x = static_cast<float>(inner.getX()) + static_cast<float>(i) * colW;
                const float pad = 1.5f;
                const float cw = std::max(2.0f, colW - pad * 2.0f);

                if ((i / 4) % 2 == 1) {
                    g.setColour(juce::Colours::white.withAlpha(0.03f));
                    g.fillRect(x, static_cast<float>(inner.getY()), colW, static_cast<float>(inner.getHeight()));
                }

                if (isHead) {
                    g.setColour(laneCol.withAlpha(0.24f));
                    g.fillRect(x, static_cast<float>(inner.getY()), colW, static_cast<float>(inner.getHeight()));
                }

                const float alpha = !lCfg.enabled ? 0.16f : (inRange ? 0.92f : 0.16f);
                juce::Colour cellCol = isHead ? laneCol.brighter(0.35f) : laneCol.withAlpha(alpha);

                if (l == 0 || l == 1) {
                    const bool on = (l == 0) ? st.active : st.tie;
                    g.setColour(on ? cellCol : pal.subCardBg.withAlpha(inRange ? 0.75f : 0.25f));
                    g.fillRoundedRectangle(x + pad, static_cast<float>(inner.getY() + 2), cw, static_cast<float>(inner.getHeight() - 4), 2.0f);
                } else if (l == 2) {
                    // Octave (-2..+2) bipolar bar from center
                    const float norm = static_cast<float>(st.octaveOffset) / 2.0f; // -1..+1
                    const float midY = static_cast<float>(inner.getCentreY());
                    const float halfH = static_cast<float>(inner.getHeight()) * 0.44f;
                    const float h = std::max(2.0f, std::abs(norm) * halfH);
                    const float y = (norm >= 0.0f) ? (midY - h) : midY;
                    g.setColour(st.octaveOffset == 0 ? pal.borderSubtle.withAlpha(inRange ? 0.5f : 0.15f) : cellCol);
                    g.fillRoundedRectangle(x + pad, y, cw, h, 2.0f);
                } else {
                    const float val01 = (l == 3)
                        ? (static_cast<float>(st.velocity) / 127.0f)
                        : std::clamp(st.paramValues[static_cast<size_t>(l - 4)], 0.0f, 1.0f);

                    const bool bipolar = (l >= 4 && cfg.paramLanes[static_cast<size_t>(l - 4)].bipolar);
                    if (bipolar) {
                        const float norm = (val01 * 2.0f) - 1.0f;
                        const float midY = static_cast<float>(inner.getCentreY());
                        const float halfH = static_cast<float>(inner.getHeight()) * 0.46f;
                        const float h = std::max(2.0f, std::abs(norm) * halfH);
                        const float y = (norm >= 0.0f) ? (midY - h) : midY;
                        g.setColour(cellCol);
                        g.fillRoundedRectangle(x + pad, y, cw, h, 2.0f);
                    } else {
                        const float h = std::max(2.0f, val01 * static_cast<float>(inner.getHeight() - 2));
                        const float y = static_cast<float>(inner.getBottom() - 1) - h;
                        g.setColour(cellCol);
                        g.fillRoundedRectangle(x + pad, y, cw, h, 2.0f);
                    }
                }

                // Step lock indicator dot at top-right
                if (st.stepLocked[static_cast<size_t>(l)]) {
                    g.setColour(juce::Colours::white.withAlpha(0.9f));
                    g.fillEllipse(x + colW - 5.5f, static_cast<float>(inner.getY()) + 1.5f, 3.5f, 3.5f);
                }
            }
        }
    }

    void resized() override {
        auto area = getLocalBounds();
        topPanelBounds = area.removeFromTop(82);
        area.removeFromTop(8);
        lanesPanelBounds = area;

        // ---- Top Rack Controls ----
        auto topInner = topPanelBounds.reduced(8, 4);
        auto hdrRow = topInner.removeFromTop(18);
        partHeaderLabel.setBounds(hdrRow.removeFromLeft(260));
        topInner.removeFromTop(4);

        auto r1 = topInner.removeFromTop(24);
        patternBox.setBounds(r1.removeFromLeft(210));
        r1.removeFromLeft(6);
        modeBox.setBounds(r1.removeFromLeft(96));
        r1.removeFromLeft(6);
        rateBox.setBounds(r1.removeFromLeft(66));
        r1.removeFromLeft(6);
        octaveBox.setBounds(r1.removeFromLeft(68));
        r1.removeFromLeft(6);
        scaleBox.setBounds(r1.removeFromLeft(102));
        r1.removeFromLeft(4);
        rootBox.setBounds(r1.removeFromLeft(50));
        r1.removeFromLeft(8);
        latchBtn.setBounds(r1.removeFromLeft(58));
        r1.removeFromLeft(4);
        syncBtn.setBounds(r1.removeFromLeft(54));
        diceAllBtn.setBounds(r1.removeFromRight(76));

        topInner.removeFromTop(4);
        auto r2 = topInner.removeFromTop(22);
        gateSlider.setBounds(r2.removeFromLeft(130));
        r2.removeFromLeft(8);
        swingSlider.setBounds(r2.removeFromLeft(130));

        // ---- 7 Polymetric Lanes ----
        auto lArea = lanesPanelBounds.reduced(8, 7);
        const int gap = 5;
        const int totalH = lArea.getHeight() - gap * (kNumLanes - 1);
        const int leftCtrlW = 266;

        // Weighted heights: Gate/Hold/Oct/Vel fit 2 full control rows; Param 1-3 fit 3 rows
        static constexpr float kWeights[kNumLanes] = { 0.86f, 0.86f, 0.96f, 1.00f, 1.24f, 1.24f, 1.24f };
        float weightSum = 0.0f;
        for (float w : kWeights) weightSum += w;

        for (int l = 0; l < kNumLanes; ++l) {
            const int h = (l == kNumLanes - 1)
                ? lArea.getHeight()
                : std::max(44, static_cast<int>(std::round(static_cast<float>(totalH) * (kWeights[l] / weightSum))));
            auto row = lArea.removeFromTop(h);
            if (l < kNumLanes - 1) lArea.removeFromTop(gap);

            laneRowBounds[static_cast<size_t>(l)] = row;
            auto left = row.removeFromLeft(leftCtrlW);
            row.removeFromLeft(6);
            laneGridBounds[static_cast<size_t>(l)] = row;

            auto lc = left.reduced(5, 3);
            auto& ctrl = laneControls[static_cast<size_t>(l)];

            const int numRows = (l < 4) ? 2 : 3;
            const int rowGap = 2;
            const int rowH = std::max(15, (lc.getHeight() - rowGap * (numRows - 1)) / numRows);

            // Row 1: [Title] [ON] [-] [STEPS: 16] [+]
            auto laneRow1 = lc.removeFromTop(rowH);
            laneRow1.removeFromLeft(62); // space for painted lane title
            ctrl.enableBtn.setBounds(laneRow1.removeFromLeft(34));
            laneRow1.removeFromLeft(4);
            ctrl.lenDecBtn.setBounds(laneRow1.removeFromLeft(22));
            laneRow1.removeFromLeft(2);
            ctrl.lenIncBtn.setBounds(laneRow1.removeFromRight(22));
            laneRow1.removeFromRight(2);
            ctrl.lenSlider.setBounds(laneRow1);

            lc.removeFromTop(rowGap);

            // Row 2: [FWD] [< SHIFT] [SHIFT >] [DICE]
            auto laneRow2 = (numRows == 2) ? lc : lc.removeFromTop(rowH);
            ctrl.dirBox.setBounds(laneRow2.removeFromLeft(62));
            laneRow2.removeFromLeft(4);
            const int btnGap = 3;
            const int btnW = (laneRow2.getWidth() - btnGap * 2) / 3;
            ctrl.shiftLeftBtn.setBounds(laneRow2.removeFromLeft(btnW));
            laneRow2.removeFromLeft(btnGap);
            ctrl.shiftRightBtn.setBounds(laneRow2.removeFromLeft(btnW));
            laneRow2.removeFromLeft(btnGap);
            ctrl.diceBtn.setBounds(laneRow2);

            if (l >= 4) {
                lc.removeFromTop(rowGap);
                // Row 3: [Param Dest] [Depth %] [BI]
                auto r3 = lc;
                auto& pc = paramControls[static_cast<size_t>(l - 4)];
                pc.bipolarBtn.setBounds(r3.removeFromRight(30));
                r3.removeFromRight(3);
                pc.depthSlider.setBounds(r3.removeFromRight(58));
                r3.removeFromRight(4);
                pc.destBox.setBounds(r3);
            }
        }
    }

    void mouseDown(const juce::MouseEvent& e) override {
        handlePointer(e.getPosition(), true, e.mods.isRightButtonDown());
    }

    void mouseDrag(const juce::MouseEvent& e) override {
        if (!e.mods.isRightButtonDown())
            handlePointer(e.getPosition(), false, false);
    }

private:
    static constexpr int kNumLanes = Redtails::Synth::ArpeggiatorEngine::kNumLanes;

    struct LaneControls {
        LaneControls() = default;
        juce::TextButton enableBtn;
        juce::TextButton lenDecBtn, lenIncBtn;
        juce::Slider     lenSlider;
        juce::ComboBox   dirBox;
        juce::TextButton shiftLeftBtn, shiftRightBtn, diceBtn;
    };

    struct ParamLaneControls {
        ParamLaneControls() = default;
        juce::ComboBox   destBox;
        juce::Slider     depthSlider;
        juce::TextButton bipolarBtn;
    };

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
                                    juce::Colour fillCol, juce::Colour borderCol)
    {
        juce::ColourGradient grad(fillCol.darker(0.08f), r.getX(), r.getY(),
                                  fillCol.brighter(0.04f), r.getX(), r.getBottom(), false);
        g.setGradientFill(grad);
        g.fillRoundedRectangle(r, corner);
        g.setColour(juce::Colours::black.withAlpha(0.45f));
        g.drawRoundedRectangle(r, corner, 1.0f);
        g.setColour(borderCol);
        g.drawRoundedRectangle(r.reduced(0.5f), std::max(1.0f, corner - 0.5f), 0.9f);
    }

    void timerCallback() override {
        if (!isVisible()) return;
        bool changed = false;
        for (int l = 0; l < kNumLanes; ++l) {
            const int head = getActivePart().getArpeggiatorLanePlayhead(l);
            if (head != lastPlayheads[static_cast<size_t>(l)]) {
                lastPlayheads[static_cast<size_t>(l)] = head;
                changed = true;
            }
        }
        if (changed) repaint();
    }

    Redtails::Synth::SynthPart& getActivePart() noexcept {
        return engine.getPart(engine.getActiveEditPart());
    }

    const Redtails::Synth::SynthPart& getActivePart() const noexcept {
        return engine.getPart(engine.getActiveEditPart());
    }

    void handlePointer(juce::Point<int> pt, bool isClickStart, bool isRightClick) noexcept {
        if (isClickStart) {
            dragLane = -1;
            for (int l = 0; l < kNumLanes; ++l) {
                if (laneGridBounds[static_cast<size_t>(l)].contains(pt)) {
                    dragLane = l;
                    break;
                }
            }
        }
        if (dragLane < 0 || dragLane >= kNumLanes) return;

        const auto inner = laneGridBounds[static_cast<size_t>(dragLane)].reduced(3, 3);
        if (inner.isEmpty()) return;

        const float normX = static_cast<float>(pt.x - inner.getX()) / static_cast<float>(std::max(1, inner.getWidth()));
        const int stepIdx = std::clamp(static_cast<int>(normX * 32.0f), 0, 31);
        if (isRightClick && isClickStart) {
            getActivePart().updateArpeggiatorState([this, stepIdx](auto&, auto& arpeggiator) {
                auto& step = arpeggiator.getStep(stepIdx);
                step.stepLocked[static_cast<size_t>(dragLane)] =
                    !step.stepLocked[static_cast<size_t>(dragLane)];
            });
            repaint();
            return;
        }

        const float normY = std::clamp(1.0f - (static_cast<float>(pt.y - inner.getY()) / static_cast<float>(std::max(1, inner.getHeight()))), 0.0f, 1.0f);

        getActivePart().updateArpeggiatorState([this, stepIdx, isClickStart, normY](auto&, auto& arpeggiator) {
            auto& step = arpeggiator.getStep(stepIdx);
            if (dragLane == 0) {
                if (isClickStart) dragToggleState = !step.active;
                step.active = dragToggleState;
            } else if (dragLane == 1) {
                if (isClickStart) dragToggleState = !step.tie;
                step.tie = dragToggleState;
            } else if (dragLane == 2) {
                step.octaveOffset = static_cast<int8_t>(
                    std::clamp(static_cast<int>(std::round(normY * 4.0f)) - 2, -2, 2));
            } else if (dragLane == 3) {
                step.velocity = static_cast<uint8_t>(
                    std::clamp(static_cast<int>(std::round(normY * 126.0f)) + 1, 1, 127));
            } else {
                const int pIdx = dragLane - 4;
                step.paramValues[static_cast<size_t>(pIdx)] = normY;
                if (pIdx == 0)
                    step.modValue = normY;
            }
        });
        repaint();
    }

    Redtails::Synth::MultiTimbralEngine& engine;
    CyberThemeEngine& themeEngine;

    int dragLane = -1;
    bool dragToggleState = true;
    std::array<int, kNumLanes> lastPlayheads { -1, -1, -1, -1, -1, -1, -1 };

    juce::Rectangle<int> topPanelBounds, lanesPanelBounds;
    std::array<juce::Rectangle<int>, kNumLanes> laneRowBounds {};
    std::array<juce::Rectangle<int>, kNumLanes> laneGridBounds {};

    juce::Label      partHeaderLabel;
    juce::ComboBox   patternBox, modeBox, rateBox, octaveBox, scaleBox, rootBox;
    juce::Slider     gateSlider, swingSlider;
    juce::TextButton latchBtn, syncBtn, diceAllBtn;

    std::array<LaneControls, kNumLanes> laneControls;
    std::array<ParamLaneControls, 3>    paramControls;
};

} // namespace Redtails::UI
