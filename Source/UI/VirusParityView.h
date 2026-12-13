#pragma once
#include <JuceHeader.h>
#include <memory>
#include <vector>
#include "CyberThemeEngine.h"
#include "../Synth/Phase4ParameterDefs.h"

namespace Redtails::UI {

/**
 * Phase 4 Tab: Access Virus TI2 Parity Control Deck
 * Exposes Osc 3, HyperSaw, FM/Phase/Punch/Formant, 5-Stage ADSTR & LFO Modes,
 * Analog Cascade Filter, Digital Lo-Fi Saturation, Tape Delay (200% Fdbk), and Knob Quantize.
 */
class VirusParityView : public juce::Component
{
public:
    VirusParityView(juce::AudioProcessorValueTreeState& apvtsRef,
                    CyberThemeEngine& theme)
        : apvts(apvtsRef), themeEngine(theme)
    {
        namespace PID = Redtails::Synth::ParamIDs;

        // --- 1. Oscillator 3 & TI2 Osc Parity ---
        osc3ModeBox.addItemList({ "Off", "Slave", "Saw", "Pulse", "Triangle", "Sine" }, 1);
        osc3ModeBox.setSelectedId(1, juce::dontSendNotification);
        addAndMakeVisible(osc3ModeBox);
        attachCombo(PID::osc3Mode, osc3ModeBox);

        setupKnob(osc3Semi,   osc3SemiLbl,   "OSC3 SEMI",  PID::osc3Semi);
        setupKnob(osc3Detune, osc3DetuneLbl, "OSC3 DET",   PID::osc3Detune);
        setupKnob(osc3Level,  osc3LevelLbl,  "OSC3 LVL",   PID::osc3Level);
        setupKnob(oscBal,     oscBalLbl,     "OSC1/2 BAL", PID::oscBalance);

        fmModeBox.addItemList({ "Pos-Tri", "Wave", "Noise", "In L/R" }, 1);
        fmModeBox.setSelectedId(1, juce::dontSendNotification);
        addAndMakeVisible(fmModeBox);
        attachCombo(PID::oscFmMode, fmModeBox);

        setupKnob(fmAmt,      fmAmtLbl,      "FM AMT",     PID::oscFmAmount);
        setupKnob(phaseInit,  phaseInitLbl,  "PHASE INIT", PID::oscPhaseInit);
        setupKnob(punchKnob,  punchLbl,      "PUNCH",      PID::oscPunch);
        setupKnob(wtInterp,   wtInterpLbl,   "WT INTERP",  PID::wtInterpolation);
        setupKnob(wtFormant,  wtFormantLbl,  "FORMANT",    PID::wtFormantShift);

        // --- 2. HyperSaw ---
        setupToggle(hsEnableBtn, "HYPERSAW ON", PID::hypersawEnable);
        setupKnob(hsDensity, hsDensityLbl, "DENSITY",  PID::hypersawDensity);
        setupKnob(hsDetune,  hsDetuneLbl,  "DETUNE",   PID::hypersawDetune);
        setupKnob(hsSubMix,  hsSubMixLbl,  "SUB MIX",  PID::hypersawSubMix);
        setupKnob(hsSync,    hsSyncLbl,    "INT SYNC", PID::hypersawSync);

        // --- 3. 5-Stage ADSTR & Extended LFO Modes ---
        setupKnob(ampSlope, ampSlopeLbl, "AMP SLOPE", PID::ampSustainSlope);
        setupKnob(fltSlope, fltSlopeLbl, "FLT SLOPE", PID::fltSustainSlope);

        lfo1ModeBox.addItemList({ "LFO1: Poly", "LFO1: Mono", "LFO1: Env" }, 1);
        lfo1ModeBox.setSelectedId(1, juce::dontSendNotification);
        addAndMakeVisible(lfo1ModeBox);
        attachCombo(PID::lfo1Mode, lfo1ModeBox);
        setupToggle(lfo1SyncBtn, "SYNC", PID::lfo1Sync);
        setupKnob(lfo1Contour, lfo1ContourLbl, "CONTOUR", PID::lfo1Contour);
        setupKnob(lfo1Key,     lfo1KeyLbl,     "KEYTRK",  PID::lfo1Keyfollow);

        lfo2ModeBox.addItemList({ "LFO2: Poly", "LFO2: Mono", "LFO2: Env" }, 1);
        lfo2ModeBox.setSelectedId(1, juce::dontSendNotification);
        addAndMakeVisible(lfo2ModeBox);
        attachCombo(PID::lfo2Mode, lfo2ModeBox);
        setupToggle(lfo2SyncBtn, "SYNC", PID::lfo2Sync);
        setupKnob(lfo2Contour, lfo2ContourLbl, "CONTOUR", PID::lfo2Contour);
        setupKnob(lfo2Key,     lfo2KeyLbl,     "KEYTRK",  PID::lfo2Keyfollow);

        // --- 4. Analog Cascade Filter & Lo-Fi Saturation ---
        cascadeModeBox.addItemList({ "Cascade: Off", "1-Pole", "2-Pole", "3-Pole", "4-Pole" }, 1);
        cascadeModeBox.setSelectedId(1, juce::dontSendNotification);
        addAndMakeVisible(cascadeModeBox);
        attachCombo(PID::fltCascadeMode, cascadeModeBox);

        setupKnob(cascadeOverload, cascadeOverloadLbl, "OVERLOAD", PID::fltCascadeOverload);
        setupKnob(fltKeyBase,      fltKeyBaseLbl,      "KEY BASE", PID::fltKeyBaseNote);

        lofiModeBox.addItemList({ "Lo-Fi: Off", "Bit Red", "Rate Red", "Rectifier", "Shaper", "LP Sat", "HP Sat" }, 1);
        lofiModeBox.setSelectedId(1, juce::dontSendNotification);
        addAndMakeVisible(lofiModeBox);
        attachCombo(PID::satLoFiMode, lofiModeBox);
        setupKnob(lofiAmt, lofiAmtLbl, "LO-FI AMT", PID::satLoFiAmount);

        // --- 5. Tape Delay (200% Fdbk) & Knob Quantize ---
        tapeModeBox.addItemList({ "Classic Delay", "Tape Clocked", "Tape Free", "Tape Doppler" }, 1);
        tapeModeBox.setSelectedId(1, juce::dontSendNotification);
        addAndMakeVisible(tapeModeBox);
        attachCombo(PID::delayTapeMode, tapeModeBox);
        setupKnob(tapeFdbk200, tapeFdbk200Lbl, "FDBK 200%", PID::delayFeedback200);

        quantizeBox.addItemList({ "Quantize: Off", "1/4 Note", "1/8 Note", "1/16 Note", "1/32 Note" }, 1);
        quantizeBox.setSelectedId(1, juce::dontSendNotification);
        addAndMakeVisible(quantizeBox);
        attachCombo(PID::knobQuantizeMode, quantizeBox);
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

        drawCard(oscCard,    "OSC 3 + TI2 OSCILLATOR PARITY (FM / PHASE / PUNCH / FORMANT)", juce::Colours::cyan);
        drawCard(hsCard,     "HYPERSAW ENGINE",                                              juce::Colours::deepskyblue);
        drawCard(envLfoCard, "5-STAGE ADSTR ENVELOPES & LFO MODES",                          juce::Colours::limegreen);
        drawCard(fltSatCard, "ANALOG CASCADE FILTER & DIGITAL LO-FI SATURATION",             juce::Colours::orange);
        drawCard(tapeCard,   "TAPE DELAY (200% FDBK) & KNOB QUANTIZE",                       juce::Colours::magenta);
    }

    void resized() override
    {
        auto r = getLocalBounds();
        const int gap = 8;

        auto topRow = r.removeFromTop((int)(r.getHeight() * 0.48f));
        r.removeFromTop(gap);
        auto botRow = r;

        oscCard = topRow.removeFromLeft((int)(topRow.getWidth() * 0.68f));
        topRow.removeFromLeft(gap);
        hsCard = topRow;

        const int botW = (botRow.getWidth() - gap * 2) / 3;
        envLfoCard = botRow.removeFromLeft(botW);
        botRow.removeFromLeft(gap);
        fltSatCard = botRow.removeFromLeft(botW);
        botRow.removeFromLeft(gap);
        tapeCard = botRow;

        // 1. Osc 3 + TI2 Osc Parity
        {
            auto c = oscCard.reduced(10);
            c.removeFromTop(20);
            auto row1 = c.removeFromTop(c.getHeight() / 2);
            auto row2 = c;

            osc3ModeBox.setBounds(row1.removeFromLeft(110).reduced(0, 14));
            row1.removeFromLeft(6);
            const int w1 = row1.getWidth() / 4;
            layoutKnob(row1.removeFromLeft(w1), osc3Semi,   osc3SemiLbl);
            layoutKnob(row1.removeFromLeft(w1), osc3Detune, osc3DetuneLbl);
            layoutKnob(row1.removeFromLeft(w1), osc3Level,  osc3LevelLbl);
            layoutKnob(row1,                    oscBal,     oscBalLbl);

            fmModeBox.setBounds(row2.removeFromLeft(110).reduced(0, 14));
            row2.removeFromLeft(6);
            const int w2 = row2.getWidth() / 5;
            layoutKnob(row2.removeFromLeft(w2), fmAmt,     fmAmtLbl);
            layoutKnob(row2.removeFromLeft(w2), phaseInit, phaseInitLbl);
            layoutKnob(row2.removeFromLeft(w2), punchKnob, punchLbl);
            layoutKnob(row2.removeFromLeft(w2), wtInterp,  wtInterpLbl);
            layoutKnob(row2,                    wtFormant, wtFormantLbl);
        }

        // 2. HyperSaw
        {
            auto c = hsCard.reduced(10);
            auto hdr = c.removeFromTop(24);
            hsEnableBtn.setBounds(hdr.removeFromRight(104));
            c.removeFromTop(6);
            auto r1 = c.removeFromTop(c.getHeight() / 2);
            auto r2 = c;
            layoutKnob(r1.removeFromLeft(r1.getWidth() / 2), hsDensity, hsDensityLbl);
            layoutKnob(r1,                                   hsDetune,  hsDetuneLbl);
            layoutKnob(r2.removeFromLeft(r2.getWidth() / 2), hsSubMix,  hsSubMixLbl);
            layoutKnob(r2,                                   hsSync,    hsSyncLbl);
        }

        // 3. ADSTR & LFO Modes
        {
            auto c = envLfoCard.reduced(10);
            c.removeFromTop(20);
            auto top = c.removeFromTop(68);
            layoutKnob(top.removeFromLeft(top.getWidth() / 2), ampSlope, ampSlopeLbl);
            layoutKnob(top,                                    fltSlope, fltSlopeLbl);
            c.removeFromTop(4);

            auto l1 = c.removeFromTop(c.getHeight() / 2);
            auto l2 = c;
            auto l1Left = l1.removeFromLeft(105);
            lfo1ModeBox.setBounds(l1Left.removeFromTop(22));
            lfo1SyncBtn.setBounds(l1Left.removeFromTop(22).reduced(0, 2));
            layoutKnob(l1.removeFromLeft(l1.getWidth() / 2), lfo1Contour, lfo1ContourLbl);
            layoutKnob(l1,                                   lfo1Key,     lfo1KeyLbl);

            auto l2Left = l2.removeFromLeft(105);
            lfo2ModeBox.setBounds(l2Left.removeFromTop(22));
            lfo2SyncBtn.setBounds(l2Left.removeFromTop(22).reduced(0, 2));
            layoutKnob(l2.removeFromLeft(l2.getWidth() / 2), lfo2Contour, lfo2ContourLbl);
            layoutKnob(l2,                                   lfo2Key,     lfo2KeyLbl);
        }

        // 4. Analog Cascade & Lo-Fi Sat
        {
            auto c = fltSatCard.reduced(10);
            c.removeFromTop(22);
            auto r1 = c.removeFromTop(c.getHeight() / 2);
            auto r2 = c;
            cascadeModeBox.setBounds(r1.removeFromLeft(112).reduced(0, 14));
            layoutKnob(r1.removeFromLeft(r1.getWidth() / 2), cascadeOverload, cascadeOverloadLbl);
            layoutKnob(r1,                                   fltKeyBase,      fltKeyBaseLbl);

            lofiModeBox.setBounds(r2.removeFromLeft(112).reduced(0, 14));
            layoutKnob(r2, lofiAmt, lofiAmtLbl);
        }

        // 5. Tape Delay & Knob Quantize
        {
            auto c = tapeCard.reduced(10);
            c.removeFromTop(22);
            auto r1 = c.removeFromTop(c.getHeight() / 2);
            auto r2 = c;
            tapeModeBox.setBounds(r1.removeFromLeft(130).reduced(0, 14));
            layoutKnob(r1, tapeFdbk200, tapeFdbk200Lbl);

            quantizeBox.setBounds(r2.reduced(0, 16));
        }
    }

private:
    void setupToggle(juce::TextButton& b, const juce::String& text, const char* paramId)
    {
        b.setButtonText(text);
        b.setClickingTogglesState(true);
        b.setComponentID(paramId);
        addAndMakeVisible(b);
        if (apvts.getParameter(paramId) != nullptr)
            buttonAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apvts, paramId, b));
    }

    void setupKnob(juce::Slider& s, juce::Label& l, const juce::String& name, const char* paramId)
    {
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        s.setTooltip(name);
        s.setComponentID(paramId);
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

    juce::Rectangle<int> oscCard, hsCard, envLfoCard, fltSatCard, tapeCard;

    // Osc 3 & Parity
    juce::ComboBox osc3ModeBox, fmModeBox;
    juce::Slider osc3Semi, osc3Detune, osc3Level, oscBal, fmAmt, phaseInit, punchKnob, wtInterp, wtFormant;
    juce::Label  osc3SemiLbl, osc3DetuneLbl, osc3LevelLbl, oscBalLbl, fmAmtLbl, phaseInitLbl, punchLbl, wtInterpLbl, wtFormantLbl;

    // HyperSaw
    juce::TextButton hsEnableBtn;
    juce::Slider hsDensity, hsDetune, hsSubMix, hsSync;
    juce::Label  hsDensityLbl, hsDetuneLbl, hsSubMixLbl, hsSyncLbl;

    // ADSTR & LFO Modes
    juce::Slider ampSlope, fltSlope, lfo1Contour, lfo1Key, lfo2Contour, lfo2Key;
    juce::Label  ampSlopeLbl, fltSlopeLbl, lfo1ContourLbl, lfo1KeyLbl, lfo2ContourLbl, lfo2KeyLbl;
    juce::ComboBox lfo1ModeBox, lfo2ModeBox;
    juce::TextButton lfo1SyncBtn, lfo2SyncBtn;

    // Analog Cascade & Lo-Fi Sat
    juce::ComboBox cascadeModeBox, lofiModeBox;
    juce::Slider cascadeOverload, fltKeyBase, lofiAmt;
    juce::Label  cascadeOverloadLbl, fltKeyBaseLbl, lofiAmtLbl;

    // Tape Delay & Quantize
    juce::ComboBox tapeModeBox, quantizeBox;
    juce::Slider tapeFdbk200;
    juce::Label  tapeFdbk200Lbl;

    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAtts;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>> comboAtts;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> buttonAtts;
};

} // namespace Redtails::UI
