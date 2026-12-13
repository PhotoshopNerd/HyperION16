#pragma once
#include <JuceHeader.h>
#include <array>
#include <memory>
#include <vector>
#include "CyberThemeEngine.h"
#include "../Synth/Phase3ParameterDefs.h"

namespace Redtails::UI {

/**
 * Phase 3 Tab 3: Virus TI2-Style 2D Modulation Matrix
 * 6 Slots x 3 Independent Targets (18 simultaneous bipolar routes)
 * Expanded to support all 32 Modulation Destinations (ModDestination32).
 */
class ModMatrixView : public juce::Component
{
public:
    static constexpr int kSlots = Redtails::Synth::ParamIDs::kModMatrixSlots;
    static constexpr int kTargets = Redtails::Synth::ParamIDs::kModTargetsPerSlot;

    ModMatrixView(juce::AudioProcessorValueTreeState& apvtsRef,
                  CyberThemeEngine& theme)
        : apvts(apvtsRef), themeEngine(theme)
    {
        namespace PID = Redtails::Synth::ParamIDs;
        const auto srcNames = Redtails::Synth::getModSourceNames();
        const auto dstNames = Redtails::Synth::getModDestination32Names();

        headerLabel.setText("2D MODULATION MATRIX — 6 SLOTS x 3 TARGETS (32 DESTINATIONS)", juce::dontSendNotification);
        headerLabel.setFont(juce::Font(13.0f, juce::Font::bold));
        addAndMakeVisible(headerLabel);

        for (int s = 0; s < kSlots; ++s)
        {
            auto& row = rows[s];
            row.slotLabel.setText("SLOT " + juce::String(s + 1), juce::dontSendNotification);
            row.slotLabel.setFont(juce::Font(11.5f, juce::Font::bold));
            row.slotLabel.setJustificationType(juce::Justification::centredLeft);
            addAndMakeVisible(row.slotLabel);

            row.muteBtn.setButtonText("M");
            row.muteBtn.setTooltip("Mute Mod Slot " + juce::String(s + 1));
            row.muteBtn.setClickingTogglesState(true);
            addAndMakeVisible(row.muteBtn);
            attachButton(PID::modSlotMuteId(s), row.muteBtn);

            row.sourceBox.addItemList(srcNames, 1);
            row.sourceBox.setSelectedId(1, juce::dontSendNotification);
            addAndMakeVisible(row.sourceBox);
            attachCombo(PID::modSlotSourceId(s), row.sourceBox);

            for (int t = 0; t < kTargets; ++t)
            {
                auto& tgt = row.targets[t];
                tgt.destBox.addItemList(dstNames, 1);
                tgt.destBox.setSelectedId(1, juce::dontSendNotification);
                addAndMakeVisible(tgt.destBox);
                attachCombo(PID::modSlotDestId(s, t), tgt.destBox);

                tgt.amountSlider.setSliderStyle(juce::Slider::LinearHorizontal);
                tgt.amountSlider.setRange(-1.0, 1.0, 0.001);
                tgt.amountSlider.setDoubleClickReturnValue(true, 0.0);
                tgt.amountSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 44, 20);
                tgt.amountSlider.setComponentID(PID::modSlotAmtId(s, t));
                addAndMakeVisible(tgt.amountSlider);
                attachSlider(PID::modSlotAmtId(s, t), tgt.amountSlider);
            }
        }
    }

    void paint(juce::Graphics& g) override
    {
        auto b = getLocalBounds().toFloat();
        g.setColour(juce::Colour(0xff131720));
        g.fillRoundedRectangle(b, 8.0f);
        g.setColour(juce::Colours::cyan.withAlpha(0.32f));
        g.drawRoundedRectangle(b.reduced(0.5f), 8.0f, 1.0f);

        // Zebra row dividers
        for (int s = 0; s < kSlots; ++s)
        {
            if (rowBounds[s].isEmpty()) continue;
            g.setColour(s % 2 == 0 ? juce::Colours::white.withAlpha(0.03f)
                                   : juce::Colours::black.withAlpha(0.18f));
            g.fillRoundedRectangle(rowBounds[s].toFloat(), 5.0f);
        }
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced(12);
        headerLabel.setBounds(r.removeFromTop(24));
        r.removeFromTop(6);

        const int rowGap = 6;
        const int rowH = (r.getHeight() - rowGap * (kSlots - 1)) / kSlots;

        for (int s = 0; s < kSlots; ++s)
        {
            rowBounds[s] = r.removeFromTop(rowH);
            r.removeFromTop(rowGap);

            auto cell = rowBounds[s].reduced(8, 6);
            auto& row = rows[s];

            // Left: Slot index + Mute + Source
            auto leftBlock = cell.removeFromLeft(220);
            auto topLeft = leftBlock.removeFromTop(22);
            row.muteBtn.setBounds(topLeft.removeFromRight(26));
            row.slotLabel.setBounds(topLeft);
            leftBlock.removeFromTop(4);
            row.sourceBox.setBounds(leftBlock.removeFromTop(26));

            cell.removeFromLeft(12);

            // Right: 3 Independent Target Columns (Dest + Bipolar Depth)
            const int tgtGap = 10;
            const int tgtW = (cell.getWidth() - tgtGap * (kTargets - 1)) / kTargets;
            for (int t = 0; t < kTargets; ++t)
            {
                auto col = cell.removeFromLeft(tgtW);
                cell.removeFromLeft(tgtGap);
                row.targets[t].destBox.setBounds(col.removeFromTop(24));
                col.removeFromTop(4);
                row.targets[t].amountSlider.setBounds(col.removeFromTop(24));
            }
        }
    }

private:
    void attachSlider(const juce::String& paramId, juce::Slider& s)
    {
        if (apvts.getParameter(paramId) != nullptr)
            sliderAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, paramId, s));
    }

    void attachCombo(const juce::String& paramId, juce::ComboBox& box)
    {
        if (apvts.getParameter(paramId) != nullptr)
            comboAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apvts, paramId, box));
    }

    void attachButton(const juce::String& paramId, juce::Button& btn)
    {
        if (apvts.getParameter(paramId) != nullptr)
            buttonAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apvts, paramId, btn));
    }

    struct TargetCell
    {
        juce::ComboBox destBox;
        juce::Slider amountSlider;
    };

    struct MatrixRow
    {
        juce::Label slotLabel;
        juce::TextButton muteBtn;
        juce::ComboBox sourceBox;
        std::array<TargetCell, kTargets> targets;
    };

    juce::AudioProcessorValueTreeState& apvts;
    CyberThemeEngine& themeEngine;

    juce::Label headerLabel;
    std::array<MatrixRow, kSlots> rows;
    std::array<juce::Rectangle<int>, kSlots> rowBounds;

    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAtts;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>> comboAtts;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> buttonAtts;
};

} // namespace Redtails::UI
