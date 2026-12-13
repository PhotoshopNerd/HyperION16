#pragma once
#include <JuceHeader.h>
#include <memory>
#include <vector>
#include "CyberThemeEngine.h"
#include "../Synth/Phase3ParameterDefs.h"

namespace Redtails::UI {

/**
 * Phase 3 Tab 2: FX & CHARACTER Rack
 * Mirrors the per-part signal chain in SynthPart.h:
 *   Top Row:    [ Part 3-Band EQ & Virus Character (PartEQCharacter.h) ]  +  [ Frequency Shifter ]
 *   Bottom Row: [ Phaser ] -> [ Chorus ] -> [ Delay ] -> [ Reverb ]
 */
class FxCharacterView : public juce::Component
{
public:
    FxCharacterView(juce::AudioProcessorValueTreeState& apvtsRef,
                    CyberThemeEngine& theme)
        : apvts(apvtsRef), themeEngine(theme)
    {
        namespace PID = Redtails::Synth::ParamIDs;

        // --- 1. Part 3-Band EQ & Character ---
        setupBypass(eqEnableBtn, "ON", PID::partEqEnable);
        setupKnob(eqLowGain,  eqLowGainLbl,  "LOW GAIN",  PID::partEqLowGain);
        setupKnob(eqLowFreq,  eqLowFreqLbl,  "LOW FREQ",  PID::partEqLowFreq);
        setupKnob(eqMidGain,  eqMidGainLbl,  "MID GAIN",  PID::partEqMidGain);
        setupKnob(eqMidFreq,  eqMidFreqLbl,  "MID FREQ",  PID::partEqMidFreq);
        setupKnob(eqMidQ,     eqMidQLbl,     "MID Q",     PID::partEqMidQ);
        setupKnob(eqHighGain, eqHighGainLbl, "HI GAIN",   PID::partEqHighGain);
        setupKnob(eqHighFreq, eqHighFreqLbl, "HI FREQ",   PID::partEqHighFreq);

        charModeBox.addItemList({
            "Off", "Analog Boost", "Vintage 1", "Vintage 2", "Vintage 3",
            "Pad Opener", "Lead Enhancer", "Bass Enhancer", "Stereo Widener"
        }, 1);
        charModeBox.setSelectedId(1, juce::dontSendNotification);
        addAndMakeVisible(charModeBox);
        attachCombo(PID::partCharMode, charModeBox);
        setupKnob(charIntKnob, charIntLbl, "CHARACTER", PID::partCharIntensity);

        // --- 2. Per-Part Frequency Shifter ---
        setupBypass(fsEnableBtn, "ON", PID::freqShiftEnable);
        setupKnob(fsCoarse, fsCoarseLbl, "SHIFT HZ", PID::freqShiftCoarse);
        setupKnob(fsFine,   fsFineLbl,   "FINE HZ",  PID::freqShiftFine);
        setupKnob(fsSpread, fsSpreadLbl, "SPREAD",   PID::freqShiftSpread);
        setupKnob(fsFdbk,   fsFdbkLbl,   "FDBK",     PID::freqShiftFeedback);
        setupKnob(fsMix,    fsMixLbl,    "MIX",      PID::freqShiftMix);

        // --- 3. Phaser ---
        setupBypass(phEnableBtn, "ON", PID::phaserEnable);
        setupKnob(phRate,  phRateLbl,  "RATE",  PID::phaserRate);
        setupKnob(phDepth, phDepthLbl, "DEPTH", PID::phaserDepth);
        setupKnob(phFdbk,  phFdbkLbl,  "FDBK",  PID::phaserFeedback);
        setupKnob(phMix,   phMixLbl,   "MIX",   PID::phaserMix);

        // --- 4. Chorus ---
        setupBypass(chEnableBtn, "ON", PID::chorusEnable);
        setupKnob(chRate,  chRateLbl,  "RATE",  PID::chorusRate);
        setupKnob(chDepth, chDepthLbl, "DEPTH", PID::chorusDepth);
        setupKnob(chDelay, chDelayLbl, "DELAY", PID::chorusDelayMs);
        setupKnob(chMix,   chMixLbl,   "MIX",   PID::chorusMix);

        // --- 5. Delay ---
        setupBypass(dlEnableBtn, "ON", PID::delayEnable);
        setupKnob(dlTime,  dlTimeLbl,  "TIME",  PID::delayTime);
        setupKnob(dlFdbk,  dlFdbkLbl,  "FDBK",  PID::delayFeedback);
        setupKnob(dlColor, dlColorLbl, "COLOR", PID::delayColor);
        setupKnob(dlMix,   dlMixLbl,   "MIX",   PID::delayMix);

        // --- 6. Reverb ---
        setupBypass(rvEnableBtn, "ON", PID::reverbEnable);
        setupKnob(rvDecay, rvDecayLbl, "DECAY", PID::reverbDecay);
        setupKnob(rvDamp,  rvDampLbl,  "DAMP",  PID::reverbDamping);
        setupKnob(rvPre,   rvPreLbl,   "PRE",   PID::reverbPreDelay);
        setupKnob(rvMix,   rvMixLbl,   "MIX",   PID::reverbMix);
    }

    void paint(juce::Graphics& g) override
    {
        auto drawCard = [&](juce::Rectangle<int> area, const juce::String& title, juce::Colour accent) {
            if (area.isEmpty()) return;
            g.setColour(juce::Colour(0xff131720));
            g.fillRoundedRectangle(area.toFloat(), 8.0f);
            g.setColour(accent.withAlpha(0.38f));
            g.drawRoundedRectangle(area.toFloat().reduced(0.5f), 8.0f, 1.0f);
            g.setColour(accent);
            g.setFont(juce::Font(11.5f, juce::Font::bold));
            g.drawText(title, area.reduced(10, 6).removeFromTop(18), juce::Justification::centredLeft, false);
        };

        drawCard(eqCard,     "PART 3-BAND EQ & VIRUS CHARACTER", juce::Colours::orange);
        drawCard(fsCard,     "FREQUENCY SHIFTER",                juce::Colours::magenta);
        drawCard(phaserCard, "PHASER",                           juce::Colours::cyan);
        drawCard(chorusCard, "CHORUS",                           juce::Colours::deepskyblue);
        drawCard(delayCard,  "STEREO DELAY",                     juce::Colours::limegreen);
        drawCard(reverbCard, "REVERB",                           juce::Colours::mediumpurple);
    }

    void resized() override
    {
        auto r = getLocalBounds();
        const int gap = 8;

        auto topRow = r.removeFromTop((int)(r.getHeight() * 0.48f));
        r.removeFromTop(gap);
        auto botRow = r;

        // Top Row: 62% EQ+Character, 38% Frequency Shifter
        eqCard = topRow.removeFromLeft((int)(topRow.getWidth() * 0.62f));
        topRow.removeFromLeft(gap);
        fsCard = topRow;

        // Bottom Row: 4 Equal FX Cards
        const int fxW = (botRow.getWidth() - gap * 3) / 4;
        phaserCard = botRow.removeFromLeft(fxW);
        botRow.removeFromLeft(gap);
        chorusCard = botRow.removeFromLeft(fxW);
        botRow.removeFromLeft(gap);
        delayCard  = botRow.removeFromLeft(fxW);
        botRow.removeFromLeft(gap);
        reverbCard = botRow;

        // Layout EQ + Character
        {
            auto c = eqCard.reduced(10);
            auto hdr = c.removeFromTop(24);
            eqEnableBtn.setBounds(hdr.removeFromRight(46));
            c.removeFromTop(6);

            auto charArea = c.removeFromRight(155);
            charModeBox.setBounds(charArea.removeFromTop(26).reduced(2, 0));
            charArea.removeFromTop(6);
            layoutKnob(charArea.reduced(14, 0), charIntKnob, charIntLbl);

            c.removeFromRight(8);
            const int w = c.getWidth() / 7;
            layoutKnob(c.removeFromLeft(w), eqLowGain,  eqLowGainLbl);
            layoutKnob(c.removeFromLeft(w), eqLowFreq,  eqLowFreqLbl);
            layoutKnob(c.removeFromLeft(w), eqMidGain,  eqMidGainLbl);
            layoutKnob(c.removeFromLeft(w), eqMidFreq,  eqMidFreqLbl);
            layoutKnob(c.removeFromLeft(w), eqMidQ,     eqMidQLbl);
            layoutKnob(c.removeFromLeft(w), eqHighGain, eqHighGainLbl);
            layoutKnob(c,                   eqHighFreq, eqHighFreqLbl);
        }

        // Layout Frequency Shifter
        {
            auto c = fsCard.reduced(10);
            auto hdr = c.removeFromTop(24);
            fsEnableBtn.setBounds(hdr.removeFromRight(46));
            c.removeFromTop(6);
            const int w = c.getWidth() / 5;
            layoutKnob(c.removeFromLeft(w), fsCoarse, fsCoarseLbl);
            layoutKnob(c.removeFromLeft(w), fsFine,   fsFineLbl);
            layoutKnob(c.removeFromLeft(w), fsSpread, fsSpreadLbl);
            layoutKnob(c.removeFromLeft(w), fsFdbk,   fsFdbkLbl);
            layoutKnob(c,                   fsMix,    fsMixLbl);
        }

        // Helper for 2x2 FX cards
        auto layout2x2 = [](juce::Rectangle<int> card, juce::TextButton& enableBtn,
                            juce::Slider& s1, juce::Label& l1, juce::Slider& s2, juce::Label& l2,
                            juce::Slider& s3, juce::Label& l3, juce::Slider& s4, juce::Label& l4) {
            auto c = card.reduced(10);
            auto hdr = c.removeFromTop(24);
            enableBtn.setBounds(hdr.removeFromRight(44));
            c.removeFromTop(6);
            auto row1 = c.removeFromTop(c.getHeight() / 2);
            auto row2 = c;
            layoutKnob(row1.removeFromLeft(row1.getWidth() / 2), s1, l1);
            layoutKnob(row1,                                     s2, l2);
            layoutKnob(row2.removeFromLeft(row2.getWidth() / 2), s3, l3);
            layoutKnob(row2,                                     s4, l4);
        };

        layout2x2(phaserCard, phEnableBtn, phRate, phRateLbl, phDepth, phDepthLbl, phFdbk, phFdbkLbl, phMix, phMixLbl);
        layout2x2(chorusCard, chEnableBtn, chRate, chRateLbl, chDepth, chDepthLbl, chDelay, chDelayLbl, chMix, chMixLbl);
        layout2x2(delayCard,  dlEnableBtn, dlTime, dlTimeLbl, dlFdbk,  dlFdbkLbl,  dlColor, dlColorLbl, dlMix, dlMixLbl);
        layout2x2(reverbCard, rvEnableBtn, rvDecay, rvDecayLbl, rvDamp, rvDampLbl, rvPre, rvPreLbl, rvMix, rvMixLbl);
    }

private:
    void setupBypass(juce::TextButton& b, const juce::String& text, const char* paramId)
    {
        b.setButtonText(text);
        b.setClickingTogglesState(true);
        addAndMakeVisible(b);
        if (apvts.getParameter(paramId) != nullptr)
            buttonAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apvts, paramId, b));
    }

    void setupKnob(juce::Slider& s, juce::Label& l, const juce::String& name, const char* paramId)
    {
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        s.setTooltip(name);
        s.setComponentID(paramId); // Used by global MIDI Learn overlay
        addAndMakeVisible(s);

        l.setText(name, juce::dontSendNotification);
        l.setFont(10.0f);
        l.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(l);

        if (apvts.getParameter(paramId) != nullptr)
            sliderAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, paramId, s));
    }

    void attachCombo(const char* paramId, juce::ComboBox& box)
    {
        if (apvts.getParameter(paramId) != nullptr)
            comboAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apvts, paramId, box));
    }

    static void layoutKnob(juce::Rectangle<int> cell, juce::Slider& s, juce::Label& l)
    {
        l.setBounds(cell.removeFromBottom(14));
        s.setBounds(cell.reduced(3));
    }

    juce::AudioProcessorValueTreeState& apvts;
    CyberThemeEngine& themeEngine;

    juce::Rectangle<int> eqCard, fsCard, phaserCard, chorusCard, delayCard, reverbCard;

    // EQ + Character
    juce::TextButton eqEnableBtn;
    juce::ComboBox charModeBox;
    juce::Slider eqLowGain, eqLowFreq, eqMidGain, eqMidFreq, eqMidQ, eqHighGain, eqHighFreq, charIntKnob;
    juce::Label  eqLowGainLbl, eqLowFreqLbl, eqMidGainLbl, eqMidFreqLbl, eqMidQLbl, eqHighGainLbl, eqHighFreqLbl, charIntLbl;

    // Frequency Shifter
    juce::TextButton fsEnableBtn;
    juce::Slider fsCoarse, fsFine, fsSpread, fsFdbk, fsMix;
    juce::Label  fsCoarseLbl, fsFineLbl, fsSpreadLbl, fsFdbkLbl, fsMixLbl;

    // Phaser / Chorus / Delay / Reverb
    juce::TextButton phEnableBtn, chEnableBtn, dlEnableBtn, rvEnableBtn;
    juce::Slider phRate, phDepth, phFdbk, phMix;
    juce::Label  phRateLbl, phDepthLbl, phFdbkLbl, phMixLbl;
    juce::Slider chRate, chDepth, chDelay, chMix;
    juce::Label  chRateLbl, chDepthLbl, chDelayLbl, chMixLbl;
    juce::Slider dlTime, dlFdbk, dlColor, dlMix;
    juce::Label  dlTimeLbl, dlFdbkLbl, dlColorLbl, dlMixLbl;
    juce::Slider rvDecay, rvDamp, rvPre, rvMix;
    juce::Label  rvDecayLbl, rvDampLbl, rvPreLbl, rvMixLbl;

    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAtts;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>> comboAtts;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> buttonAtts;
};

} // namespace Redtails::UI
