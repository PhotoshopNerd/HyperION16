#pragma once
#include <JuceHeader.h>
#include <functional>
#include "CyberThemeEngine.h"
#include "MasterBusStrip.h"

namespace Redtails::UI {

class TopHeaderBar : public juce::Component
{
public:
    struct Callbacks
    {
        std::function<void(int)> onPartSelected;
        std::function<void()> onSaveSingle;
        std::function<void()> onLoadSingle;
        std::function<void()> onSaveMulti;
        std::function<void()> onLoadMulti;
        std::function<void()> onOpenVoicePopover;
        std::function<void(int)> onThemeChanged;
    };

    TopHeaderBar(juce::AudioProcessorValueTreeState& apvts,
                 CyberThemeEngine& theme,
                 std::function<float()> getMasterGrDbFn,
                 Callbacks cb)
        : themeEngine(theme),
          callbacks(std::move(cb)),
          masterBusStrip(apvts, theme, std::move(getMasterGrDbFn))
    {
        titleLabel.setText("HYPERION 16", juce::dontSendNotification);
        titleLabel.setFont(juce::Font(18.0f, juce::Font::bold));
        addAndMakeVisible(titleLabel);

        // Active Part 1..16
        for (int i = 1; i <= 16; ++i)
            partSelector.addItem("PART " + juce::String(i), i);
        partSelector.setSelectedId(1, juce::dontSendNotification);
        partSelector.onChange = [this] {
            if (callbacks.onPartSelected)
                callbacks.onPartSelected(partSelector.getSelectedId() - 1);
        };
        addAndMakeVisible(partSelector);

        // Serialization buttons (.h16p / .h16m)
        auto setupBtn = [this](juce::TextButton& b, const juce::String& text, std::function<void()> fn) {
            b.setButtonText(text);
            b.onClick = std::move(fn);
            addAndMakeVisible(b);
        };
        setupBtn(saveSingleBtn, "SAVE .h16p", [this] { if (callbacks.onSaveSingle) callbacks.onSaveSingle(); });
        setupBtn(loadSingleBtn, "LOAD .h16p", [this] { if (callbacks.onLoadSingle) callbacks.onLoadSingle(); });
        setupBtn(saveMultiBtn,  "SAVE .h16m", [this] { if (callbacks.onSaveMulti)  callbacks.onSaveMulti(); });
        setupBtn(loadMultiBtn,  "LOAD .h16m", [this] { if (callbacks.onLoadMulti)  callbacks.onLoadMulti(); });

        // Voice Pool Inspector trigger
        voiceStatusBtn.setButtonText("VOICES: 0/16");
        voiceStatusBtn.onClick = [this] {
            if (callbacks.onOpenVoicePopover) callbacks.onOpenVoicePopover();
        };
        addAndMakeVisible(voiceStatusBtn);

        // Theme Selector
        themeSelector.addItem("TI Polar", 1);
        themeSelector.addItem("Virus Indigo", 2);
        themeSelector.addItem("Cyber Amber", 3);
        themeSelector.addItem("Neon Mint", 4);
        themeSelector.addItem("Obsidian", 5);
        themeSelector.setSelectedId(1, juce::dontSendNotification);
        themeSelector.onChange = [this] {
            if (callbacks.onThemeChanged)
                callbacks.onThemeChanged(themeSelector.getSelectedId() - 1);
        };
        addAndMakeVisible(themeSelector);

        addAndMakeVisible(masterBusStrip);
    }

    void setActiveVoiceCount(int activeVoices, int maxVoices = 16)
    {
        voiceStatusBtn.setButtonText("VOICES: " + juce::String(activeVoices) + "/" + juce::String(maxVoices));
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xff12151c));
        g.setColour(juce::Colours::white.withAlpha(0.1f));
        g.drawHorizontalLine(getHeight() - 1, 0.0f, (float)getWidth());
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced(10, 6);

        titleLabel.setBounds(r.removeFromLeft(140));
        r.removeFromLeft(8);

        partSelector.setBounds(r.removeFromLeft(95).reduced(0, 2));
        r.removeFromLeft(8);

        saveSingleBtn.setBounds(r.removeFromLeft(78).reduced(1, 2));
        loadSingleBtn.setBounds(r.removeFromLeft(78).reduced(1, 2));
        saveMultiBtn.setBounds(r.removeFromLeft(80).reduced(1, 2));
        loadMultiBtn.setBounds(r.removeFromLeft(80).reduced(1, 2));

        // Right-aligned utilities
        masterBusStrip.setBounds(r.removeFromRight(220));
        r.removeFromRight(8);
        themeSelector.setBounds(r.removeFromRight(110).reduced(0, 2));
        r.removeFromRight(8);
        voiceStatusBtn.setBounds(r.removeFromRight(105).reduced(0, 2));
    }

private:
    CyberThemeEngine& themeEngine;
    Callbacks callbacks;

    juce::Label titleLabel;
    juce::ComboBox partSelector;
    juce::TextButton saveSingleBtn, loadSingleBtn, saveMultiBtn, loadMultiBtn;
    juce::TextButton voiceStatusBtn;
    juce::ComboBox themeSelector;
    MasterBusStrip masterBusStrip;
};

} // namespace Redtails::UI
