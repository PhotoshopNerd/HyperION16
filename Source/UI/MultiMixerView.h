#pragma once
#include <JuceHeader.h>
#include <array>
#include <functional>
#include "CyberThemeEngine.h"
#include "../Synth/MultiTimbralEngine.h"

namespace Redtails::UI {

// Virus TI2-Inspired 16-Part Multi-Timbral Mixer & Routing Strip
class MultiMixerView : public juce::Component {
public:
    MultiMixerView(Redtails::Synth::MultiTimbralEngine& engineRef,
                   CyberThemeEngine& themeRef,
                   std::function<void(int)> onSelectEditPart)
        : engine(engineRef),
          themeEngine(themeRef),
          onPartSelected(std::move(onSelectEditPart))
    {
        for (int i = 0; i < Redtails::Synth::MultiTimbralEngine::kNumParts; ++i) {
            auto& s = strips[i];
            auto& part = engine.getPart(i);

            s.selectBtn.setButtonText("P" + juce::String(i + 1));
            s.selectBtn.setClickingTogglesState(false);
            s.selectBtn.onClick = [this, i] {
                engine.setActiveEditPart(i);
                refreshFromEngine();
                if (onPartSelected) onPartSelected(i);
            };
            addAndMakeVisible(s.selectBtn);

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

            // MIDI Channel selector (Omni + 1..16)
            s.midiChBox.addItem("Omni", 1);
            for (int ch = 1; ch <= 16; ++ch)
                s.midiChBox.addItem("Ch " + juce::String(ch), ch + 1);
            s.midiChBox.onChange = [this, i] {
                engine.getPart(i).routing.midiChannel = strips[i].midiChBox.getSelectedId() - 1;
            };
            addAndMakeVisible(s.midiChBox);

            // DAW Output Bus selector (Out 1/2 .. Out 31/32)
            for (int b = 0; b < 16; ++b) {
                const int c1 = b * 2 + 1;
                s.outBusBox.addItem(juce::String(c1) + "/" + juce::String(c1 + 1), b + 1);
            }
            s.outBusBox.onChange = [this, i] {
                engine.getPart(i).routing.outputBusIndex = strips[i].outBusBox.getSelectedId() - 1;
            };
            addAndMakeVisible(s.outBusBox);

            // Volume fader
            s.volSlider.setSliderStyle(juce::Slider::LinearVertical);
            s.volSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            s.volSlider.setRange(0.0, 1.5, 0.01);
            s.volSlider.onValueChange = [this, i] {
                engine.getPart(i).routing.volume = static_cast<float>(strips[i].volSlider.getValue());
            };
            addAndMakeVisible(s.volSlider);

            // Pan knob
            s.panSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
            s.panSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            s.panSlider.setRange(-1.0, 1.0, 0.01);
            s.panSlider.onValueChange = [this, i] {
                engine.getPart(i).routing.pan = static_cast<float>(strips[i].panSlider.getValue());
            };
            addAndMakeVisible(s.panSlider);

            // Reverb Send knob
            s.revSendSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
            s.revSendSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            s.revSendSlider.setRange(0.0, 1.0, 0.01);
            s.revSendSlider.onValueChange = [this, i] {
                engine.getPart(i).routing.reverbSend = static_cast<float>(strips[i].revSendSlider.getValue());
            };
            addAndMakeVisible(s.revSendSlider);
        }

        refreshFromEngine();
    }

    void refreshFromEngine() {
        const int activeIdx = engine.getActiveEditPart();
        const auto pal = themeEngine.getCurrentPalette();

        for (int i = 0; i < Redtails::Synth::MultiTimbralEngine::kNumParts; ++i) {
            const auto& r = engine.getPart(i).routing;
            auto& s = strips[i];

            s.selectBtn.setColour(juce::TextButton::buttonColourId,
                                  (i == activeIdx) ? pal.accentPrimary : juce::Colour(0xff1a2230));
            s.enableBtn.setToggleState(r.enabled, juce::dontSendNotification);
            s.muteBtn.setToggleState(r.muted, juce::dontSendNotification);
            s.soloBtn.setToggleState(r.solo, juce::dontSendNotification);
            s.midiChBox.setSelectedId(r.midiChannel + 1, juce::dontSendNotification);
            s.outBusBox.setSelectedId(r.outputBusIndex + 1, juce::dontSendNotification);
            s.volSlider.setValue(r.volume, juce::dontSendNotification);
            s.panSlider.setValue(r.pan, juce::dontSendNotification);
            s.revSendSlider.setValue(r.reverbSend, juce::dontSendNotification);
        }
        repaint();
    }

    void paint(juce::Graphics& g) override {
        const auto pal = themeEngine.getCurrentPalette();
        g.fillAll(pal.background);

        const int stripW = getWidth() / 16;
        const int activeIdx = engine.getActiveEditPart();

        for (int i = 0; i < 16; ++i) {
            auto r = juce::Rectangle<int>(i * stripW, 0, stripW, getHeight()).reduced(2);
            g.setColour(i == activeIdx ? pal.accentPrimary.withAlpha(0.14f) : juce::Colour(0xff121822));
            g.fillRoundedRectangle(r.toFloat(), 4.0f);
            g.setColour(i == activeIdx ? pal.accentPrimary : juce::Colour(0xff263244));
            g.drawRoundedRectangle(r.toFloat(), 4.0f, i == activeIdx ? 1.5f : 1.0f);
        }
    }

    void resized() override {
        const int stripW = std::max(44, getWidth() / 16);
        for (int i = 0; i < 16; ++i) {
            auto area = juce::Rectangle<int>(i * stripW, 0, stripW, getHeight()).reduced(4);
            auto& s = strips[i];

            s.selectBtn.setBounds(area.removeFromTop(24));
            area.removeFromTop(3);
            s.enableBtn.setBounds(area.removeFromTop(20));
            area.removeFromTop(3);

            auto msRow = area.removeFromTop(20);
            s.muteBtn.setBounds(msRow.removeFromLeft(msRow.getWidth() / 2).reduced(1, 0));
            s.soloBtn.setBounds(msRow.reduced(1, 0));
            area.removeFromTop(4);

            s.midiChBox.setBounds(area.removeFromTop(22));
            area.removeFromTop(3);
            s.outBusBox.setBounds(area.removeFromTop(22));
            area.removeFromTop(4);

            s.panSlider.setBounds(area.removeFromTop(36));
            s.revSendSlider.setBounds(area.removeFromTop(36));
            area.removeFromTop(4);
            s.volSlider.setBounds(area);
        }
    }

private:
    struct PartStrip {
        juce::TextButton selectBtn, enableBtn, muteBtn, soloBtn;
        juce::ComboBox midiChBox, outBusBox;
        juce::Slider volSlider, panSlider, revSendSlider;
    };

    Redtails::Synth::MultiTimbralEngine& engine;
    CyberThemeEngine& themeEngine;
    std::function<void(int)> onPartSelected;
    std::array<PartStrip, 16> strips {};
};

} // namespace Redtails::UI
