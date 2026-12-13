#pragma once
#include <JuceHeader.h>
#include <array>
#include <functional>
#include "CyberThemeEngine.h"
#include "../Synth/SoftKnobBank.h"

namespace Redtails::UI {

class SoftKnobAssignPopover : public juce::Component
{
public:
    SoftKnobAssignPopover(Redtails::Synth::SoftKnobAssignment current,
                          const juce::StringArray& availableParamIds,
                          std::function<void(const Redtails::Synth::SoftKnobAssignment&)> onCommitFn)
        : assignment(std::move(current)),
          onCommit(std::move(onCommitFn))
    {
        labelEditor.setText(assignment.customLabel, false);
        addAndMakeVisible(labelEditor);

        targetBox.addItem("-- Unassigned --", 1);
        int selectedIdx = 1;
        for (int i = 0; i < availableParamIds.size(); ++i)
        {
            targetBox.addItem(availableParamIds[i], i + 2);
            if (availableParamIds[i] == assignment.targetParamId)
                selectedIdx = i + 2;
        }
        targetBox.setSelectedId(selectedIdx, juce::dontSendNotification);
        addAndMakeVisible(targetBox);

        auto setupRange = [this](juce::Slider& s, float val) {
            s.setRange(0.0, 1.0, 0.01);
            s.setValue(val, juce::dontSendNotification);
            s.setSliderStyle(juce::Slider::LinearHorizontal);
            s.setTextBoxStyle(juce::Slider::TextBoxRight, false, 42, 20);
            addAndMakeVisible(s);
        };
        setupRange(minSlider, assignment.minNormalized);
        setupRange(maxSlider, assignment.maxNormalized);

        applyBtn.setButtonText("Apply");
        applyBtn.onClick = [this] {
            assignment.customLabel   = labelEditor.getText().trim().isEmpty() ? "Soft Knob" : labelEditor.getText().trim();
            assignment.targetParamId = targetBox.getSelectedId() <= 1 ? juce::String{} : targetBox.getText();
            assignment.minNormalized = (float)minSlider.getValue();
            assignment.maxNormalized = (float)maxSlider.getValue();
            if (onCommit) onCommit(assignment);
        };
        addAndMakeVisible(applyBtn);

        setSize(280, 170);
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced(10);
        labelEditor.setBounds(r.removeFromTop(24));
        r.removeFromTop(6);
        targetBox.setBounds(r.removeFromTop(24));
        r.removeFromTop(6);
        minSlider.setBounds(r.removeFromTop(24));
        r.removeFromTop(4);
        maxSlider.setBounds(r.removeFromTop(24));
        r.removeFromTop(8);
        applyBtn.setBounds(r.removeFromBottom(26));
    }

private:
    Redtails::Synth::SoftKnobAssignment assignment;
    std::function<void(const Redtails::Synth::SoftKnobAssignment&)> onCommit;

    juce::TextEditor labelEditor;
    juce::ComboBox targetBox;
    juce::Slider minSlider, maxSlider;
    juce::TextButton applyBtn;
};

class SoftKnobBar : public juce::Component
{
public:
    static constexpr int kNumSoftKnobs = 3;

    SoftKnobBar(juce::AudioProcessorValueTreeState& apvtsRef,
                CyberThemeEngine& theme,
                std::function<Redtails::Synth::SoftKnobAssignment(int)> getAssignmentFn,
                std::function<void(int, const Redtails::Synth::SoftKnobAssignment&)> setAssignmentFn,
                std::function<void(int, float)> onKnobValueChangedFn)
        : apvts(apvtsRef),
          themeEngine(theme),
          getAssignment(std::move(getAssignmentFn)),
          setAssignment(std::move(setAssignmentFn)),
          onKnobValueChanged(std::move(onKnobValueChangedFn))
    {
        for (int i = 0; i < kNumSoftKnobs; ++i)
        {
            auto& slot = slots[i];
            slot.knob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
            slot.knob.setRange(0.0, 1.0, 0.001);
            slot.knob.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            slot.knob.onValueChange = [this, i] {
                if (onKnobValueChanged)
                    onKnobValueChanged(i, (float)slots[i].knob.getValue());
            };
            addAndMakeVisible(slot.knob);

            slot.label.setJustificationType(juce::Justification::centredLeft);
            slot.label.setFont(12.0f);
            addAndMakeVisible(slot.label);

            slot.assignBtn.setButtonText("...");
            slot.assignBtn.setTooltip("Assign Soft Knob " + juce::String(i + 1));
            slot.assignBtn.onClick = [this, i] { openAssignPopover(i); };
            addAndMakeVisible(slot.assignBtn);
        }

        refreshLabelsFromBank();
    }

    void refreshLabelsFromBank()
    {
        for (int i = 0; i < kNumSoftKnobs; ++i)
        {
            if (getAssignment)
            {
                const auto a = getAssignment(i);
                slots[i].label.setText(a.customLabel, juce::dontSendNotification);
            }
            else
            {
                slots[i].label.setText("SOFT " + juce::String(i + 1), juce::dontSendNotification);
            }
        }
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xff101319));
        g.setColour(juce::Colours::white.withAlpha(0.1f));
        g.drawHorizontalLine(0, 0.0f, (float)getWidth());
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced(12, 6);
        const int slotW = 210;

        for (int i = 0; i < kNumSoftKnobs; ++i)
        {
            auto cell = r.removeFromLeft(slotW);
            slots[i].knob.setBounds(cell.removeFromLeft(44));
            cell.removeFromLeft(6);
            slots[i].assignBtn.setBounds(cell.removeFromRight(28).reduced(0, 8));
            slots[i].label.setBounds(cell);
            r.removeFromLeft(16);
        }
    }

private:
    void openAssignPopover(int index)
    {
        juce::StringArray paramIds;
        for (auto* p : apvts.processor.getParameters())
            if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*>(p))
                paramIds.add(ranged->getParameterID());

        const auto current = getAssignment ? getAssignment(index) : Redtails::Synth::SoftKnobAssignment{};
        auto popover = std::make_unique<SoftKnobAssignPopover>(
            current,
            paramIds,
            [this, index](const Redtails::Synth::SoftKnobAssignment& updated) {
                if (setAssignment) setAssignment(index, updated);
                refreshLabelsFromBank();
            });

        juce::CallOutBox::launchAsynchronously(
            std::move(popover),
            slots[index].assignBtn.getScreenBounds(),
            nullptr);
    }

    struct SoftSlot
    {
        juce::Slider knob;
        juce::Label label;
        juce::TextButton assignBtn;
    };

    juce::AudioProcessorValueTreeState& apvts;
    CyberThemeEngine& themeEngine;
    std::function<Redtails::Synth::SoftKnobAssignment(int)> getAssignment;
    std::function<void(int, const Redtails::Synth::SoftKnobAssignment&)> setAssignment;
    std::function<void(int, float)> onKnobValueChanged;

    std::array<SoftSlot, kNumSoftKnobs> slots;
};

} // namespace Redtails::UI
