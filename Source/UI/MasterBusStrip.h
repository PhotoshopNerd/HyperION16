#pragma once
#include <JuceHeader.h>
#include <functional>
#include "CyberThemeEngine.h"

namespace Redtails::UI {

class MasterBusStrip : public juce::Component,
                       private juce::Timer
{
public:
    MasterBusStrip(juce::AudioProcessorValueTreeState& apvts,
                   CyberThemeEngine& theme,
                   std::function<float()> getGainReductionDbFn)
        : themeEngine(theme),
          getGrDb(std::move(getGainReductionDbFn))
    {
        auto configureMiniKnob = [this](juce::Slider& s, const juce::String& tooltip) {
            s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
            s.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            s.setTooltip(tooltip);
            addAndMakeVisible(s);
        };

        configureMiniKnob(threshSlider, "Master Glue Threshold (dB)");
        configureMiniKnob(ratioSlider,  "Master Glue Ratio");
        configureMiniKnob(mixSlider,    "Master Glue Wet/Dry Mix");

        bypassButton.setButtonText("GLUE");
        bypassButton.setClickingTogglesState(true);
        addAndMakeVisible(bypassButton);

        // Attach only if parameter IDs exist in APVTS (prevents debug assertions during phased rollout)
        if (apvts.getParameter("master_glue_thresh") != nullptr)
            threshAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                apvts, "master_glue_thresh", threshSlider);
        if (apvts.getParameter("master_glue_ratio") != nullptr)
            ratioAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                apvts, "master_glue_ratio", ratioSlider);
        if (apvts.getParameter("master_glue_mix") != nullptr)
            mixAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                apvts, "master_glue_mix", mixSlider);
        if (apvts.getParameter("master_glue_enable") != nullptr)
            bypassAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                apvts, "master_glue_enable", bypassButton);

        startTimerHz(30);
    }

    void paint(juce::Graphics& g) override
    {
        auto b = getLocalBounds().toFloat().reduced(1.0f);
        g.setColour(juce::Colours::black.withAlpha(0.35f));
        g.fillRoundedRectangle(b, 6.0f);
        g.setColour(juce::Colours::white.withAlpha(0.12f));
        g.drawRoundedRectangle(b, 6.0f, 1.0f);

        // Draw GR Meter (0 dB to -12 dB)
        if (!meterBounds.isEmpty())
        {
            g.setColour(juce::Colours::black.withAlpha(0.6f));
            g.fillRoundedRectangle(meterBounds, 3.0f);

            const float normGr = juce::jlimit(0.0f, 1.0f, std::abs(smoothedGrDb) / 12.0f);
            auto fillRect = meterBounds.reduced(1.5f);
            fillRect.setWidth(fillRect.getWidth() * normGr);

            g.setColour(normGr > 0.7f ? juce::Colours::orangered : juce::Colours::cyan);
            g.fillRoundedRectangle(fillRect, 2.0f);

            g.setColour(juce::Colours::white.withAlpha(0.75f));
            g.setFont(10.0f);
            g.drawText("GR", meterBounds.toNearestInt(), juce::Justification::centredRight, false);
        }
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced(6, 4);
        bypassButton.setBounds(r.removeFromLeft(44).reduced(1));
        r.removeFromLeft(4);

        const int knobW = 30;
        threshSlider.setBounds(r.removeFromLeft(knobW));
        ratioSlider.setBounds(r.removeFromLeft(knobW));
        mixSlider.setBounds(r.removeFromLeft(knobW));
        r.removeFromLeft(6);

        meterBounds = r.toFloat().reduced(0.0f, 6.0f);
    }

private:
    void timerCallback() override
    {
        const float target = getGrDb ? getGrDb() : 0.0f;
        smoothedGrDb = smoothedGrDb * 0.75f + target * 0.25f;
        if (std::abs(smoothedGrDb) > 0.01f || std::abs(target) > 0.01f)
            repaint(meterBounds.toNearestInt().expanded(2));
    }

    CyberThemeEngine& themeEngine;
    std::function<float()> getGrDb;
    float smoothedGrDb = 0.0f;
    juce::Rectangle<float> meterBounds;

    juce::TextButton bypassButton;
    juce::Slider threshSlider, ratioSlider, mixSlider;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> threshAtt, ratioAtt, mixAtt;
};

} // namespace Redtails::UI
