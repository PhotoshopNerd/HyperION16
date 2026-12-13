#pragma once
#include <JuceHeader.h>
#include <memory>
#include <vector>
#include "CyberThemeEngine.h"
#include "../Synth/Phase2ParameterDefs.h"

namespace Redtails::UI {

/**
 * Dual ZDF Filter + Per-Voice Saturation Panel
 * Visually mirrors the Virus TI2 / HyperION16 signal flow:
 *   [ Filter Router Bar ]
 *   [ Filter 1 ]  --->  [ Per-Voice Saturation ]  --->  [ Filter 2 ]
 */
class DualFilterSaturationPanel : public juce::Component
{
public:
    DualFilterSaturationPanel(juce::AudioProcessorValueTreeState& apvtsRef,
                              CyberThemeEngine& theme)
        : apvts(apvtsRef), themeEngine(theme)
    {
        namespace PID = Redtails::Synth::ParamIDs;

        // --- Top Routing Bar (DualFilterRouter.h) ---
        routingLabel.setText("FILTER ROUTING", juce::dontSendNotification);
        routingLabel.setFont(juce::Font(11.0f, juce::Font::bold));
        addAndMakeVisible(routingLabel);

        routingBox.addItemList({ "Serial 4", "Serial 6", "Parallel", "Split" }, 1);
        routingBox.setSelectedId(1, juce::dontSendNotification);
        addAndMakeVisible(routingBox);
        attachCombo(PID::filterRouting, routingBox);

        linkButton.setButtonText("LINK 1/2");
        linkButton.setClickingTogglesState(true);
        addAndMakeVisible(linkButton);
        attachButton(PID::filterLink, linkButton);

        setupKnob(balanceKnob, balanceLabel, "F1 / F2 BAL", PID::filterBalance);
        setupKnob(f2OffsetKnob, f2OffsetLabel, "F2 OFFSET", PID::f2CutoffOffset);

        // --- Filter 1 Controls ---
        f1TypeBox.addItemList({ "LP 24dB", "LP 12dB", "BP 12dB", "HP 12dB", "Notch" }, 1);
        f1TypeBox.setSelectedId(1, juce::dontSendNotification);
        addAndMakeVisible(f1TypeBox);
        attachCombo(PID::f1Type, f1TypeBox);

        setupKnob(f1CutoffKnob, f1CutoffLabel, "CUTOFF 1", PID::f1Cutoff);
        setupKnob(f1ResoKnob,   f1ResoLabel,   "RESO 1",   PID::f1Reso);
        setupKnob(f1EnvKnob,    f1EnvLabel,    "ENV AMT",  PID::f1EnvAmt);
        setupKnob(f1KeyKnob,    f1KeyLabel,    "KEYTRK",   PID::f1Keytrack);

        // --- Center Per-Voice Saturation Stage (VoiceSaturation.h) ---
        satCurveBox.addItemList({ "Off", "SoftClip", "HardClip", "Tube", "Wavefold", "Rectify" }, 1);
        satCurveBox.setSelectedId(1, juce::dontSendNotification);
        addAndMakeVisible(satCurveBox);
        attachCombo(PID::satCurve, satCurveBox);

        satRoutingBox.addItemList({ "Pre-F1", "Between F1-F2", "Post-F2" }, 1);
        satRoutingBox.setSelectedId(2, juce::dontSendNotification);
        addAndMakeVisible(satRoutingBox);
        attachCombo(PID::satRouting, satRoutingBox);

        setupKnob(satDriveKnob, satDriveLabel, "DRIVE", PID::satDrive);

        satAutoGainBtn.setButtonText("AUTO-GAIN");
        satAutoGainBtn.setClickingTogglesState(true);
        satAutoGainBtn.setToggleState(true, juce::dontSendNotification);
        addAndMakeVisible(satAutoGainBtn);
        attachButton(PID::satAutoGain, satAutoGainBtn);

        // --- Filter 2 Controls ---
        f2TypeBox.addItemList({ "LP 24dB", "LP 12dB", "BP 12dB", "HP 12dB", "Notch" }, 1);
        f2TypeBox.setSelectedId(1, juce::dontSendNotification);
        addAndMakeVisible(f2TypeBox);
        attachCombo(PID::f2Type, f2TypeBox);

        setupKnob(f2CutoffKnob, f2CutoffLabel, "CUTOFF 2", PID::f2Cutoff);
        setupKnob(f2ResoKnob,   f2ResoLabel,   "RESO 2",   PID::f2Reso);
        setupKnob(f2EnvKnob,    f2EnvLabel,    "ENV AMT",  PID::f2EnvAmt);
    }

    void paint(juce::Graphics& g) override
    {
        auto b = getLocalBounds().toFloat();
        g.setColour(juce::Colour(0xff131720));
        g.fillRoundedRectangle(b, 8.0f);
        g.setColour(juce::Colours::white.withAlpha(0.10f));
        g.drawRoundedRectangle(b.reduced(0.5f), 8.0f, 1.0f);

        auto drawCard = [&](juce::Rectangle<int> area, const juce::String& title, juce::Colour accent) {
            if (area.isEmpty()) return;
            g.setColour(juce::Colours::black.withAlpha(0.28f));
            g.fillRoundedRectangle(area.toFloat(), 6.0f);
            g.setColour(accent.withAlpha(0.45f));
            g.drawRoundedRectangle(area.toFloat().reduced(0.5f), 6.0f, 1.0f);
            g.setColour(accent);
            g.setFont(juce::Font(11.0f, juce::Font::bold));
            g.drawText(title, area.reduced(8, 4).removeFromTop(16), juce::Justification::centredLeft, false);
        };

        drawCard(f1Bounds,  "ZDF FILTER 1",          juce::Colours::cyan);
        drawCard(satBounds, "PER-VOICE SATURATION",  juce::Colours::orange);
        drawCard(f2Bounds,  "ZDF FILTER 2",          juce::Colours::magenta);
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced(8);

        // Top Routing Bar
        auto topBar = r.removeFromTop(54);
        auto leftTop = topBar.removeFromLeft(165);
        routingLabel.setBounds(leftTop.removeFromTop(16));
        routingBox.setBounds(leftTop.removeFromTop(24).reduced(0, 1));
        topBar.removeFromLeft(6);
        linkButton.setBounds(topBar.removeFromLeft(74).reduced(0, 12));
        topBar.removeFromLeft(8);
        layoutKnobCell(topBar.removeFromLeft(74), balanceKnob, balanceLabel);
        layoutKnobCell(topBar.removeFromLeft(74), f2OffsetKnob, f2OffsetLabel);

        r.removeFromTop(6);

        // 3 Vertical Sections: Filter 1 -> Per-Voice Saturation -> Filter 2
        const int satH = 128;
        const int fltH = (r.getHeight() - satH - 12) / 2;

        f1Bounds = r.removeFromTop(fltH);
        r.removeFromTop(6);
        satBounds = r.removeFromTop(satH);
        r.removeFromTop(6);
        f2Bounds = r;

        // Layout Filter 1
        {
            auto c = f1Bounds.reduced(8);
            auto hdr = c.removeFromTop(22);
            f1TypeBox.setBounds(hdr.removeFromRight(110));
            c.removeFromTop(4);
            const int w = c.getWidth() / 4;
            layoutKnobCell(c.removeFromLeft(w), f1CutoffKnob, f1CutoffLabel);
            layoutKnobCell(c.removeFromLeft(w), f1ResoKnob,   f1ResoLabel);
            layoutKnobCell(c.removeFromLeft(w), f1EnvKnob,    f1EnvLabel);
            layoutKnobCell(c,                   f1KeyKnob,    f1KeyLabel);
        }

        // Layout Per-Voice Saturation
        {
            auto c = satBounds.reduced(8);
            c.removeFromTop(20);
            auto leftCol = c.removeFromLeft(c.getWidth() / 2 - 4);
            satCurveBox.setBounds(leftCol.removeFromTop(24));
            leftCol.removeFromTop(6);
            satRoutingBox.setBounds(leftCol.removeFromTop(24));
            leftCol.removeFromTop(6);
            satAutoGainBtn.setBounds(leftCol.removeFromTop(22));

            c.removeFromLeft(8);
            layoutKnobCell(c, satDriveKnob, satDriveLabel);
        }

        // Layout Filter 2
        {
            auto c = f2Bounds.reduced(8);
            auto hdr = c.removeFromTop(22);
            f2TypeBox.setBounds(hdr.removeFromRight(110));
            c.removeFromTop(4);
            const int w = c.getWidth() / 3;
            layoutKnobCell(c.removeFromLeft(w), f2CutoffKnob, f2CutoffLabel);
            layoutKnobCell(c.removeFromLeft(w), f2ResoKnob,   f2ResoLabel);
            layoutKnobCell(c,                   f2EnvKnob,    f2EnvLabel);
        }
    }

private:
    void setupKnob(juce::Slider& s, juce::Label& lbl, const juce::String& name, const char* paramId)
    {
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        s.setTooltip(name);
        addAndMakeVisible(s);

        lbl.setText(name, juce::dontSendNotification);
        lbl.setFont(10.0f);
        lbl.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(lbl);

        if (apvts.getParameter(paramId) != nullptr)
            sliderAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, paramId, s));
    }

    void attachCombo(const char* paramId, juce::ComboBox& box)
    {
        if (apvts.getParameter(paramId) != nullptr)
            comboAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apvts, paramId, box));
    }

    void attachButton(const char* paramId, juce::Button& btn)
    {
        if (apvts.getParameter(paramId) != nullptr)
            buttonAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apvts, paramId, btn));
    }

    static void layoutKnobCell(juce::Rectangle<int> cell, juce::Slider& s, juce::Label& l)
    {
        l.setBounds(cell.removeFromBottom(14));
        s.setBounds(cell.reduced(2));
    }

    juce::AudioProcessorValueTreeState& apvts;
    CyberThemeEngine& themeEngine;

    juce::Rectangle<int> f1Bounds, satBounds, f2Bounds;

    // Routing Bar
    juce::Label routingLabel, balanceLabel, f2OffsetLabel;
    juce::ComboBox routingBox;
    juce::TextButton linkButton;
    juce::Slider balanceKnob, f2OffsetKnob;

    // Filter 1
    juce::ComboBox f1TypeBox;
    juce::Slider f1CutoffKnob, f1ResoKnob, f1EnvKnob, f1KeyKnob;
    juce::Label f1CutoffLabel, f1ResoLabel, f1EnvLabel, f1KeyLabel;

    // Per-Voice Saturation
    juce::ComboBox satCurveBox, satRoutingBox;
    juce::Slider satDriveKnob;
    juce::Label satDriveLabel;
    juce::TextButton satAutoGainBtn;

    // Filter 2
    juce::ComboBox f2TypeBox;
    juce::Slider f2CutoffKnob, f2ResoKnob, f2EnvKnob;
    juce::Label f2CutoffLabel, f2ResoLabel, f2EnvLabel;

    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAtts;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>> comboAtts;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> buttonAtts;
};

} // namespace Redtails::UI
