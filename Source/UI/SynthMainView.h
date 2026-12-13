#pragma once
#include <JuceHeader.h>
#include <functional>
#include <memory>
#include <vector>
#include "CyberThemeEngine.h"
#include "DualFilterSaturationPanel.h"
#include "../Synth/Phase2ParameterDefs.h"

namespace Redtails::UI {

/**
 * Drag-and-Drop Multi-Format Wavetable Loader Zone (RawWavLoader.h)
 * Supports AKWF (600), Virus TI (2048), Novation Peak (5x512), and auto-detect.
 */
class WavetableDropZone : public juce::Component,
                          public juce::FileDragAndDropTarget
{
public:
    using OnWavDroppedFn = std::function<void(const juce::File& file, int frameStrideOverride, bool normalize)>;

    explicit WavetableDropZone(OnWavDroppedFn onDrop = nullptr)
        : onWavDropped(std::move(onDrop))
    {
        strideBox.addItem("Auto Stride", 1);
        strideBox.addItem("Virus TI (2048)", 2048);
        strideBox.addItem("AKWF (600)", 600);
        strideBox.addItem("Peak (512)", 512);
        strideBox.setSelectedId(1, juce::dontSendNotification);
        addAndMakeVisible(strideBox);

        normalizeBtn.setButtonText("NORM");
        normalizeBtn.setClickingTogglesState(true);
        normalizeBtn.setToggleState(true, juce::dontSendNotification);
        addAndMakeVisible(normalizeBtn);
    }

    void setOnWavDropped(OnWavDroppedFn fn) { onWavDropped = std::move(fn); }

    bool isInterestedInFileDrag(const juce::StringArray& files) override
    {
        for (const auto& f : files)
            if (f.endsWithIgnoreCase(".wav") || f.endsWithIgnoreCase(".aif") || f.endsWithIgnoreCase(".aiff"))
                return true;
        return false;
    }

    void fileDragEnter(const juce::StringArray&, int, int) override { isDraggingOver = true; repaint(); }
    void fileDragExit(const juce::StringArray&) override            { isDraggingOver = false; repaint(); }

    void filesDropped(const juce::StringArray& files, int, int) override
    {
        isDraggingOver = false;
        if (!files.isEmpty())
        {
            juce::File dropped(files[0]);
            loadedName = dropped.getFileName();
            const int strideId = strideBox.getSelectedId();
            const int strideOverride = (strideId == 1 ? 0 : strideId);
            if (onWavDropped)
                onWavDropped(dropped, strideOverride, normalizeBtn.getToggleState());
        }
        repaint();
    }

    void paint(juce::Graphics& g) override
    {
        auto b = getLocalBounds().toFloat().reduced(1.0f);
        g.setColour(isDraggingOver ? juce::Colours::cyan.withAlpha(0.18f) : juce::Colours::black.withAlpha(0.45f));
        g.fillRoundedRectangle(b, 6.0f);
        g.setColour(isDraggingOver ? juce::Colours::cyan : juce::Colours::white.withAlpha(0.18f));
        g.drawRoundedRectangle(b, 6.0f, isDraggingOver ? 2.0f : 1.0f);

        auto textArea = getLocalBounds().reduced(8, 4);
        textArea.removeFromBottom(24);
        g.setColour(juce::Colours::white.withAlpha(0.8f));
        g.setFont(11.0f);
        const juce::String msg = loadedName.isEmpty()
            ? "DROP WAVETABLE (.WAV — AKWF / VIRUS TI / PEAK)"
            : ("LOADED: " + loadedName);
        g.drawText(msg, textArea, juce::Justification::centred, true);
    }

    void resized() override
    {
        auto bottom = getLocalBounds().reduced(6, 4).removeFromBottom(22);
        normalizeBtn.setBounds(bottom.removeFromRight(54));
        bottom.removeFromRight(6);
        strideBox.setBounds(bottom.removeFromRight(124));
    }

private:
    OnWavDroppedFn onWavDropped;
    bool isDraggingOver = false;
    juce::String loadedName;
    juce::ComboBox strideBox;
    juce::TextButton normalizeBtn;
};

/**
 * Phase 2 Left-to-Right Main Synth View:
 *  - Left Column:   Oscillators 1 & 2, Drag-and-Drop WAV Import, Sub/Noise/RingMod Mixer, Hero HyperionUnisonEngine
 *  - Center Column: DualFilterSaturationPanel (Filter 1 -> Per-Voice Saturation -> Filter 2 + Routing)
 *  - Right Column:  Amp & Filter ADSR, LFO 1 & 2, PortamentoGlide, HyperAnalog Drift (AnalogDriftEngine)
 */
class SynthMainView : public juce::Component
{
public:
    SynthMainView(juce::AudioProcessorValueTreeState& apvtsRef,
                  CyberThemeEngine& theme,
                  WavetableDropZone::OnWavDroppedFn onWavDrop = nullptr)
        : apvts(apvtsRef),
          themeEngine(theme),
          wavDropZone(std::move(onWavDrop)),
          filterSatPanel(apvtsRef, theme)
    {
        namespace PID = Redtails::Synth::ParamIDs;

        // --- Column 1: Oscillators + Drag-Drop WAV + Sub/Noise/RingMod + Unison ---
        setupKnob(osc1PosKnob,  osc1PosLbl,  "OSC1 POS",   PID::osc1WavePos);
        setupKnob(osc1SemiKnob, osc1SemiLbl, "OSC1 SEMI",  PID::osc1Semi);
        setupKnob(osc1DetKnob,  osc1DetLbl,  "OSC1 DET",   PID::osc1Detune);

        setupKnob(osc2PosKnob,  osc2PosLbl,  "OSC2 POS",   PID::osc2WavePos);
        setupKnob(osc2SemiKnob, osc2SemiLbl, "OSC2 SEMI",  PID::osc2Semi);
        setupKnob(osc2DetKnob,  osc2DetLbl,  "OSC2 DET",   PID::osc2Detune);

        addAndMakeVisible(wavDropZone);

        // Sub / Noise / Ring Mod Mixer (SubNoiseRingMod.h)
        setupKnob(oscMixKnob,   oscMixLbl,   "OSC 1/2",    PID::oscMix);
        setupKnob(subLvlKnob,   subLvlLbl,   "SUB LVL",    PID::subLevel);
        subShapeBtn.setButtonText("SQR / TRI");
        subShapeBtn.setClickingTogglesState(true);
        addAndMakeVisible(subShapeBtn);
        attachButton(PID::subShape, subShapeBtn);

        setupKnob(noiseLvlKnob, noiseLvlLbl, "NOISE LVL",  PID::noiseLevel);
        setupKnob(noiseColKnob, noiseColLbl, "NOISE COL",  PID::noiseColor);
        setupKnob(ringModKnob,  ringModLbl,  "RING MOD",   PID::ringModMix);

        // Hero Hyperion Unison Engine (HyperionUnisonEngine.h)
        setupKnob(uniVoicesKnob, uniVoicesLbl, "VOICES",   PID::unisonVoices);
        setupKnob(uniDetuneKnob, uniDetuneLbl, "DETUNE",   PID::unisonDetune);
        setupKnob(uniSpreadKnob, uniSpreadLbl, "SPREAD",   PID::unisonSpread);
        setupKnob(uniCenterKnob, uniCenterLbl, "CENTER",   PID::unisonCenterMix);

        // --- Column 2: Dual Filter + Per-Voice Saturation ---
        addAndMakeVisible(filterSatPanel);

        // --- Column 3: Envelopes, LFOs, PortamentoGlide & AnalogDrift ---
        setupKnob(ampAKnob, ampALbl, "A", PID::ampAttack);
        setupKnob(ampDKnob, ampDLbl, "D", PID::ampDecay);
        setupKnob(ampSKnob, ampSLbl, "S", PID::ampSustain);
        setupKnob(ampRKnob, ampRLbl, "R", PID::ampRelease);

        setupKnob(fltAKnob, fltALbl, "A", PID::fltAttack);
        setupKnob(fltDKnob, fltDLbl, "D", PID::fltDecay);
        setupKnob(fltSKnob, fltSLbl, "S", PID::fltSustain);
        setupKnob(fltRKnob, fltRLbl, "R", PID::fltRelease);

        setupKnob(lfo1RateKnob,  lfo1RateLbl,  "LFO1 RATE", PID::lfo1Rate);
        setupKnob(lfo1DepthKnob, lfo1DepthLbl, "LFO1 AMT",  PID::lfo1Depth);
        setupKnob(lfo2RateKnob,  lfo2RateLbl,  "LFO2 RATE", PID::lfo2Rate);
        setupKnob(lfo2DepthKnob, lfo2DepthLbl, "LFO2 AMT",  PID::lfo2Depth);

        // PortamentoGlide.h
        glideModeBox.addItemList({ "Off", "Const Time", "Const Rate", "Legato Only" }, 1);
        glideModeBox.setSelectedId(1, juce::dontSendNotification);
        addAndMakeVisible(glideModeBox);
        attachCombo(PID::glideMode, glideModeBox);
        setupKnob(glideTimeKnob, glideTimeLbl, "GLIDE MS", PID::glideTimeMs);

        // AnalogDriftEngine.h
        setupKnob(driftAmtKnob,  driftAmtLbl,  "DRIFT AMT", PID::analogDriftAmt);
        setupKnob(driftRateKnob, driftRateLbl, "RATE",      PID::analogDriftRate);
        setupKnob(driftVarKnob,  driftVarLbl,  "VARIANCE",  PID::analogDriftVar);
    }

    void paint(juce::Graphics& g) override
    {
        auto drawPanel = [&](juce::Rectangle<int> area, const juce::String& title, juce::Colour accent) {
            if (area.isEmpty()) return;
            g.setColour(juce::Colour(0xff131720));
            g.fillRoundedRectangle(area.toFloat(), 8.0f);
            g.setColour(accent.withAlpha(0.35f));
            g.drawRoundedRectangle(area.toFloat().reduced(0.5f), 8.0f, 1.0f);
            g.setColour(accent);
            g.setFont(juce::Font(11.0f, juce::Font::bold));
            g.drawText(title, area.reduced(10, 5).removeFromTop(16), juce::Justification::centredLeft, false);
        };

        drawPanel(oscBounds,   "OSCILLATORS 1 & 2 + WAVETABLE IMPORT", juce::Colours::cyan);
        drawPanel(mixBounds,   "MIXER — SUB / NOISE / RING MOD",       juce::Colours::deepskyblue);
        drawPanel(uniBounds,   "HYPERION JP-8000 UNISON ENGINE",       juce::Colours::mediumpurple);
        drawPanel(envBounds,   "AMP & FILTER ENVELOPES",               juce::Colours::limegreen);
        drawPanel(lfoBounds,   "LFO 1 & 2",                            juce::Colours::yellow);
        drawPanel(playBounds,  "PORTAMENTO GLIDE & HYPERANALOG DRIFT", juce::Colours::coral);
    }

    void resized() override
    {
        auto r = getLocalBounds();
        const int colGap = 8;
        const int colW = (r.getWidth() - colGap * 2) / 3;

        auto col1 = r.removeFromLeft(colW);
        r.removeFromLeft(colGap);
        auto col2 = r.removeFromLeft(colW);
        r.removeFromLeft(colGap);
        auto col3 = r;

        // --- Column 1 Layout ---
        oscBounds = col1.removeFromTop((int)(col1.getHeight() * 0.44f));
        col1.removeFromTop(6);
        mixBounds = col1.removeFromTop((int)(col1.getHeight() * 0.52f));
        col1.removeFromTop(6);
        uniBounds = col1;

        {
            auto c = oscBounds.reduced(8);
            c.removeFromTop(18);
            wavDropZone.setBounds(c.removeFromTop(58));
            c.removeFromTop(6);
            auto row1 = c.removeFromTop(c.getHeight() / 2);
            auto row2 = c;
            const int w = row1.getWidth() / 3;
            layoutKnob(row1.removeFromLeft(w), osc1PosKnob,  osc1PosLbl);
            layoutKnob(row1.removeFromLeft(w), osc1SemiKnob, osc1SemiLbl);
            layoutKnob(row1,                   osc1DetKnob,  osc1DetLbl);
            layoutKnob(row2.removeFromLeft(w), osc2PosKnob,  osc2PosLbl);
            layoutKnob(row2.removeFromLeft(w), osc2SemiKnob, osc2SemiLbl);
            layoutKnob(row2,                   osc2DetKnob,  osc2DetLbl);
        }

        {
            auto c = mixBounds.reduced(8);
            c.removeFromTop(18);
            auto topRow = c.removeFromTop(c.getHeight() / 2);
            auto botRow = c;
            const int w = topRow.getWidth() / 3;
            layoutKnob(topRow.removeFromLeft(w), oscMixKnob,   oscMixLbl);
            layoutKnob(topRow.removeFromLeft(w), subLvlKnob,   subLvlLbl);
            subShapeBtn.setBounds(topRow.reduced(6, 16));

            layoutKnob(botRow.removeFromLeft(w), noiseLvlKnob, noiseLvlLbl);
            layoutKnob(botRow.removeFromLeft(w), noiseColKnob, noiseColLbl);
            layoutKnob(botRow,                   ringModKnob,  ringModLbl);
        }

        {
            auto c = uniBounds.reduced(8);
            c.removeFromTop(18);
            const int w = c.getWidth() / 4;
            layoutKnob(c.removeFromLeft(w), uniVoicesKnob, uniVoicesLbl);
            layoutKnob(c.removeFromLeft(w), uniDetuneKnob, uniDetuneLbl);
            layoutKnob(c.removeFromLeft(w), uniSpreadKnob, uniSpreadLbl);
            layoutKnob(c,                   uniCenterKnob, uniCenterLbl);
        }

        // --- Column 2 Layout ---
        filterSatPanel.setBounds(col2);

        // --- Column 3 Layout ---
        envBounds = col3.removeFromTop((int)(col3.getHeight() * 0.44f));
        col3.removeFromTop(6);
        lfoBounds = col3.removeFromTop((int)(col3.getHeight() * 0.40f));
        col3.removeFromTop(6);
        playBounds = col3;

        {
            auto c = envBounds.reduced(8);
            c.removeFromTop(18);
            auto ampRow = c.removeFromTop(c.getHeight() / 2);
            auto fltRow = c;
            const int w = ampRow.getWidth() / 4;
            layoutKnob(ampRow.removeFromLeft(w), ampAKnob, ampALbl);
            layoutKnob(ampRow.removeFromLeft(w), ampDKnob, ampDLbl);
            layoutKnob(ampRow.removeFromLeft(w), ampSKnob, ampSLbl);
            layoutKnob(ampRow,                   ampRKnob, ampRLbl);

            layoutKnob(fltRow.removeFromLeft(w), fltAKnob, fltALbl);
            layoutKnob(fltRow.removeFromLeft(w), fltDKnob, fltDLbl);
            layoutKnob(fltRow.removeFromLeft(w), fltSKnob, fltSLbl);
            layoutKnob(fltRow,                   fltRKnob, fltRLbl);
        }

        {
            auto c = lfoBounds.reduced(8);
            c.removeFromTop(18);
            const int w = c.getWidth() / 4;
            layoutKnob(c.removeFromLeft(w), lfo1RateKnob,  lfo1RateLbl);
            layoutKnob(c.removeFromLeft(w), lfo1DepthKnob, lfo1DepthLbl);
            layoutKnob(c.removeFromLeft(w), lfo2RateKnob,  lfo2RateLbl);
            layoutKnob(c,                   lfo2DepthKnob, lfo2DepthLbl);
        }

        {
            auto c = playBounds.reduced(8);
            c.removeFromTop(20);
            auto glideCol = c.removeFromLeft((int)(c.getWidth() * 0.42f));
            glideModeBox.setBounds(glideCol.removeFromTop(24).reduced(2, 0));
            glideCol.removeFromTop(4);
            layoutKnob(glideCol, glideTimeKnob, glideTimeLbl);

            c.removeFromLeft(6);
            const int w = c.getWidth() / 3;
            layoutKnob(c.removeFromLeft(w), driftAmtKnob,  driftAmtLbl);
            layoutKnob(c.removeFromLeft(w), driftRateKnob, driftRateLbl);
            layoutKnob(c,                   driftVarKnob,  driftVarLbl);
        }
    }

private:
    void setupKnob(juce::Slider& s, juce::Label& l, const juce::String& text, const char* paramId)
    {
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        s.setTooltip(text);
        addAndMakeVisible(s);

        l.setText(text, juce::dontSendNotification);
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

    void attachButton(const char* paramId, juce::Button& btn)
    {
        if (apvts.getParameter(paramId) != nullptr)
            buttonAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apvts, paramId, btn));
    }

    static void layoutKnob(juce::Rectangle<int> cell, juce::Slider& s, juce::Label& l)
    {
        l.setBounds(cell.removeFromBottom(14));
        s.setBounds(cell.reduced(2));
    }

    juce::AudioProcessorValueTreeState& apvts;
    CyberThemeEngine& themeEngine;

    juce::Rectangle<int> oscBounds, mixBounds, uniBounds, envBounds, lfoBounds, playBounds;

    // Oscillators & WAV Import
    WavetableDropZone wavDropZone;
    juce::Slider osc1PosKnob, osc1SemiKnob, osc1DetKnob;
    juce::Label  osc1PosLbl,  osc1SemiLbl,  osc1DetLbl;
    juce::Slider osc2PosKnob, osc2SemiKnob, osc2DetKnob;
    juce::Label  osc2PosLbl,  osc2SemiLbl,  osc2DetLbl;

    // Sub / Noise / Ring Mod
    juce::Slider oscMixKnob, subLvlKnob, noiseLvlKnob, noiseColKnob, ringModKnob;
    juce::Label  oscMixLbl,  subLvlLbl,  noiseLvlLbl,  noiseColLbl,  ringModLbl;
    juce::TextButton subShapeBtn;

    // Hyperion Unison Engine
    juce::Slider uniVoicesKnob, uniDetuneKnob, uniSpreadKnob, uniCenterKnob;
    juce::Label  uniVoicesLbl,  uniDetuneLbl,  uniSpreadLbl,  uniCenterLbl;

    // Center Filter + Saturation Panel
    DualFilterSaturationPanel filterSatPanel;

    // Envelopes & LFOs
    juce::Slider ampAKnob, ampDKnob, ampSKnob, ampRKnob;
    juce::Label  ampALbl,  ampDLbl,  ampSLbl,  ampRLbl;
    juce::Slider fltAKnob, fltDKnob, fltSKnob, fltRKnob;
    juce::Label  fltALbl,  fltDLbl,  fltSLbl,  fltRLbl;
    juce::Slider lfo1RateKnob, lfo1DepthKnob, lfo2RateKnob, lfo2DepthKnob;
    juce::Label  lfo1RateLbl,  lfo1DepthLbl,  lfo2RateLbl,  lfo2DepthLbl;

    // Glide & Analog Drift
    juce::ComboBox glideModeBox;
    juce::Slider glideTimeKnob, driftAmtKnob, driftRateKnob, driftVarKnob;
    juce::Label  glideTimeLbl,  driftAmtLbl,  driftRateLbl,  driftVarLbl;

    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAtts;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>> comboAtts;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> buttonAtts;
};

} // namespace Redtails::UI
