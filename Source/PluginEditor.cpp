#include "PluginEditor.h"

namespace {
SingleSuite::PluginTheme makeHyperIONTheme() {
    SingleSuite::PluginTheme t;
    t.pluginTitle    = "HYPERION16";
    t.pluginSubtitle = "HYPERANALOG SYNTHESIZER // REDTAILS AUDIO LAB";
    t.accentColor    = juce::Colour(0xffe05a47);
    t.accentGlow     = juce::Colour(0x55e05a47);
    t.chassisTop     = juce::Colour(0xff1e222a);
    t.chassisBottom  = juce::Colour(0xff12151a);
    t.endcheekBase   = juce::Colour(0xff4a2c1d);
    t.endcheekStyle  = SingleSuite::EndcheekStyle::WalnutWood;
    return t;
}
} // namespace

// =========================================================================
// WavetableScopeComponent
// =========================================================================
WavetableScopeComponent::WavetableScopeComponent(HyperION16AudioProcessor& processor)
    : audioProcessor(processor)
{
    previewSamples.fill(0.0f);
    startTimerHz(30);
}

void WavetableScopeComponent::paint(juce::Graphics& g) {
    const auto bounds = getLocalBounds().toFloat().reduced(1.0f);
    g.setColour(juce::Colour(0xff101217));
    g.fillRoundedRectangle(bounds, 8.0f);

    g.setColour(isDragHover ? juce::Colour(0xffe05a47) : juce::Colour(0xff232732));
    g.drawHorizontalLine(static_cast<int>(bounds.getCentreY()), bounds.getX() + 8.0f, bounds.getRight() - 8.0f);
    g.drawRoundedRectangle(bounds, 8.0f, isDragHover ? 2.0f : 1.0f);

    const auto bankId = static_cast<Redtails::Synth::SynthBankId>(
        static_cast<int>(audioProcessor.apvts.getRawParameterValue("osc1Bank")->load()));
    const int waveIdx = static_cast<int>(audioProcessor.apvts.getRawParameterValue("osc1Wave")->load());
    const float morphPos = audioProcessor.apvts.getRawParameterValue("wavePos")->load();

    auto activeTable = audioProcessor.getWavetableBank().getWavetable(bankId, waveIdx);
    if (activeTable != nullptr) {
        activeTable->renderPreviewCurve(morphPos, previewSamples);

        const float x0 = bounds.getX() + 12.0f;
        const float w  = bounds.getWidth() - 24.0f;
        const float yMid = bounds.getCentreY();
        const float ampScale = (bounds.getHeight() - 30.0f) * 0.45f;

        juce::Path wavePath;
        for (int i = 0; i < 256; ++i) {
            const float x = x0 + (static_cast<float>(i) / 255.0f) * w;
            const float y = yMid - previewSamples[static_cast<size_t>(i)] * ampScale;
            if (i == 0) wavePath.startNewSubPath(x, y);
            else        wavePath.lineTo(x, y);
        }

        g.setColour(juce::Colour(0x33e05a47));
        g.strokePath(wavePath, juce::PathStrokeType(5.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        g.setColour(juce::Colour(0xffe05a47));
        g.strokePath(wavePath, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        g.setColour(juce::Colour(0xffa8b0bf));
        g.setFont(juce::FontOptions(11.0f, juce::Font::bold));
        const juce::String info = activeTable->name.toUpperCase()
                                + "  [" + juce::String(activeTable->getNumFrames())
                                + (activeTable->getNumFrames() == 1 ? " CYCLE // 10 MIP BANDS]" : " FRAMES // 10 MIP BANDS]");
        g.drawText(info, bounds.reduced(12.0f, 5.0f).removeFromTop(15.0f), juce::Justification::centredLeft);
    }

    g.setColour(juce::Colour(0xff6c7486));
    g.setFont(juce::FontOptions(10.5f));
    g.drawText(statusBanner, bounds.reduced(12.0f, 4.0f).removeFromBottom(14.0f), juce::Justification::centredRight);
}

bool WavetableScopeComponent::isInterestedInFileDrag(const juce::StringArray& files) {
    for (const auto& f : files) {
        if (f.endsWithIgnoreCase(".wav") || f.endsWithIgnoreCase(".aif") || f.endsWithIgnoreCase(".aiff"))
            return true;
    }
    return false;
}

void WavetableScopeComponent::filesDropped(const juce::StringArray& files, int, int) {
    isDragHover = false;
    for (const auto& path : files) {
        const juce::File f(path);
        if (f.hasFileExtension("wav;aif;aiff")) {
            const auto res = audioProcessor.loadCustomWavFile(f);
            setStatusBanner(res.message);
            if (res.success && onCustomWavLoaded)
                onCustomWavLoaded();
            break;
        }
    }
    repaint();
}

// =========================================================================
// HyperION16AudioProcessorEditor
// =========================================================================
HyperION16AudioProcessorEditor::HyperION16AudioProcessorEditor(HyperION16AudioProcessor& p)
    : AudioProcessorEditor(&p),
      audioProcessor(p),
      lookAndFeel(makeHyperIONTheme()),
      waveScope(p)
{
    setLookAndFeel(&lookAndFeel);

    // Header Navigation Tabs & Dual Animate Macros
    auto setupTab = [this](juce::TextButton& btn, ActivePage page) {
        btn.setClickingTogglesState(false);
        btn.onClick = [this, page] { setActivePage(page); };
        addAndMakeVisible(btn);
    };
    setupTab(tabMainBtn,   ActivePage::MainSynth);
    setupTab(tabEnvBtn,    ActivePage::Envelopes);
    setupTab(tabLfoBtn,    ActivePage::LFOsAndXMod);
    setupTab(tabMatrixBtn, ActivePage::ModMatrix);

    auto setupAnimate = [this](juce::Slider& s, juce::Label& l, const juce::String& text) {
        s.setSliderStyle(juce::Slider::LinearHorizontal);
        s.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible(s);

        l.setText(text, juce::dontSendNotification);
        l.setFont(juce::FontOptions(10.0f, juce::Font::bold));
        l.setColour(juce::Label::textColourId, juce::Colour(0xffe05a47));
        l.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(l);
    };
    setupAnimate(animate1Slider, animate1Label, "ANIMATE 1");
    setupAnimate(animate2Slider, animate2Label, "ANIMATE 2");
    animate1Att = std::make_unique<SliderAtt>(audioProcessor.apvts, "animate1", animate1Slider);
    animate2Att = std::make_unique<SliderAtt>(audioProcessor.apvts, "animate2", animate2Slider);

    // =====================================================================
    // PAGE 0: MAIN SYNTH CONTROLS
    // =====================================================================
    addAndMakeVisible(waveScope);
    waveScope.onCustomWavLoaded = [this] { refreshWaveformMenu(); };

    auto setupCombo = [this](juce::ComboBox& box, juce::Label& lbl, const juce::String& text) {
        addAndMakeVisible(box);
        lbl.setText(text, juce::dontSendNotification);
        lbl.setFont(juce::FontOptions(10.5f, juce::Font::bold));
        lbl.setColour(juce::Label::textColourId, juce::Colour(0xff9aa3b2));
        addAndMakeVisible(lbl);
    };

    setupCombo(bankBox,    bankLabel,    "SYNTH BANK");
    bankBox.addItemList({ "Virus TI", "Jupiter-8", "Sequential / OB", "Novation Peak", "Diva Circuit", "User Custom WAV" }, 1);
    bankBox.onChange = [this] { refreshWaveformMenu(); };

    setupCombo(waveBox,    waveLabel,    "RAW WAVEFORM");
    waveBox.addItemList({ "Wave 1", "Wave 2", "Wave 3", "Wave 4" }, 1);

    setupCombo(unisonBox,  unisonLabel,  "HYPERSAW UNISON");
    unisonBox.addItemList({ "1 Voice", "3 Voices", "5 Voices", "7 HyperSaw" }, 1);

    setupCombo(f1ModelBox, f1ModelLabel, "FILTER 1 MODEL");
    f1ModelBox.addItemList({ "Jupiter LP 24dB", "Jupiter LP 12dB", "Oberheim SEM" }, 1);

    setupCombo(routingBox, routingLabel, "DUAL ROUTING");
    routingBox.addItemList({ "Serial (F1->F2)", "Parallel (F1+F2)", "Split (1+2 | 3+Sub)" }, 1);

    setupCombo(f2ModeBox,  f2ModeLabel,  "FILTER 2 MODE");
    f2ModeBox.addItemList({ "LP 12dB", "BP 12dB", "HP 12dB", "Notch" }, 1);

    addAndMakeVisible(loadWavButton);
    loadWavButton.onClick = [this] { openWavFileChooser(); };

    bankAtt    = std::make_unique<ComboAtt>(audioProcessor.apvts, "osc1Bank",      bankBox);
    waveAtt    = std::make_unique<ComboAtt>(audioProcessor.apvts, "osc1Wave",      waveBox);
    unisonAtt  = std::make_unique<ComboAtt>(audioProcessor.apvts, "unisonVoices",  unisonBox);
    f1ModelAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, "filter1Model",  f1ModelBox);
    routingAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, "filterRouting", routingBox);
    f2ModeAtt  = std::make_unique<ComboAtt>(audioProcessor.apvts, "filter2Mode",   f2ModeBox);

    configureKnob(wavePosSlider,      wavePosLabel,      "WAVE POS");
    configureKnob(unisonDetuneSlider, unisonDetuneLabel, "DETUNE");
    configureKnob(osc2MixSlider,      osc2MixLabel,      "OSC 2 MIX");
    configureKnob(osc2SemiSlider,     osc2SemiLabel,     "OSC 2 SEMI");
    configureKnob(osc3MixSlider,      osc3MixLabel,      "OSC 3 MIX");
    configureKnob(subMixSlider,       subMixLabel,       "SUB LEVEL");

    configureKnob(f1CutoffSlider,     f1CutoffLabel,     "F1 CUTOFF");
    configureKnob(f1ResSlider,        f1ResLabel,        "F1 RES");
    configureKnob(f1EnvAmtSlider,     f1EnvAmtLabel,     "F1 ENV AMT");
    configureKnob(f1DriveSlider,      f1DriveLabel,      "F1 DRIVE");
    configureKnob(semMorphSlider,     semMorphLabel,     "SEM MORPH");
    configureKnob(f2CutoffSlider,     f2CutoffLabel,     "F2 CUTOFF");

    configureKnob(f2ResSlider,        f2ResLabel,        "F2 RES");
    configureKnob(vintageSlider,      vintageLabel,      "VINTAGE DRIFT");
    configureKnob(spreadSlider,       spreadLabel,       "VOICE SPREAD");
    configureKnob(chorusMixSlider,    chorusMixLabel,    "CHORUS MIX");
    configureKnob(delayMixSlider,     delayMixLabel,     "DELAY MIX");
    configureKnob(masterGainSlider,   masterGainLabel,   "MASTER");

    wavePosAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "wavePos",       wavePosSlider);
    unisonDetuneAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "unisonDetune",  unisonDetuneSlider);
    osc2MixAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc2Mix",       osc2MixSlider);
    osc2SemiAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc2Semi",      osc2SemiSlider);
    osc3MixAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc3Mix",       osc3MixSlider);
    subMixAtt       = std::make_unique<SliderAtt>(audioProcessor.apvts, "subMix",        subMixSlider);

    f1CutoffAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "filter1Cutoff", f1CutoffSlider);
    f1ResAtt        = std::make_unique<SliderAtt>(audioProcessor.apvts, "filter1Res",    f1ResSlider);
    f1EnvAmtAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "filter1EnvAmt", f1EnvAmtSlider);
    f1DriveAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "filter1Drive",  f1DriveSlider);
    semMorphAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "semMorph",      semMorphSlider);
    f2CutoffAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "filter2Cutoff", f2CutoffSlider);

    f2ResAtt        = std::make_unique<SliderAtt>(audioProcessor.apvts, "filter2Res",    f2ResSlider);
    vintageAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "vintageDrift",  vintageSlider);
    spreadAtt       = std::make_unique<SliderAtt>(audioProcessor.apvts, "voiceSpread",   spreadSlider);
    chorusMixAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "chorusMix",     chorusMixSlider);
    delayMixAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "delayMix",      delayMixSlider);
    masterGainAtt   = std::make_unique<SliderAtt>(audioProcessor.apvts, "masterGain",    masterGainSlider);

    // =====================================================================
    // PAGE 1: 3 ANALOG ADSR ENVELOPES
    // =====================================================================
    static constexpr const char* kEnvIds[12] = {
        "env1A", "env1D", "env1S", "env1R",
        "env2A", "env2D", "env2S", "env2R",
        "env3A", "env3D", "env3S", "env3R"
    };
    static constexpr const char* kEnvNames[12] = {
        "ENV 1 (AMP) ATTACK", "ENV 1 DECAY", "ENV 1 SUSTAIN", "ENV 1 RELEASE",
        "ENV 2 (FLT) ATTACK", "ENV 2 DECAY", "ENV 2 SUSTAIN", "ENV 2 RELEASE",
        "ENV 3 (MOD) ATTACK", "ENV 3 DECAY", "ENV 3 SUSTAIN", "ENV 3 RELEASE"
    };
    for (int i = 0; i < 12; ++i) {
        const auto idx = static_cast<size_t>(i);
        configureKnob(envSliders[idx], envLabels[idx], kEnvNames[i]);
        envAtts[idx] = std::make_unique<SliderAtt>(audioProcessor.apvts, kEnvIds[i], envSliders[idx]);
    }

    // =====================================================================
    // PAGE 2: 3 TEMPO-SYNCED LFOs & AUDIO-RATE POLY-MOD / X-MOD
    // =====================================================================
    const juce::StringArray lfoWaves { "Sine", "Triangle", "Saw Up", "Ramp Down", "Square", "S&H Random", "Smooth Rand" };
    const juce::StringArray lfoDivs  { "4/1", "2/1", "1/1", "1/2D", "1/2", "1/2T", "1/4D", "1/4", "1/4T", "1/8D", "1/8", "1/8T", "1/16", "1/32" };

    for (int i = 0; i < 3; ++i) {
        const auto idx = static_cast<size_t>(i);
        const juce::String prefix = "lfo" + juce::String(i + 1);

        lfoHeaderLabels[idx].setText("LFO " + juce::String(i + 1), juce::dontSendNotification);
        lfoHeaderLabels[idx].setFont(juce::FontOptions(12.0f, juce::Font::bold));
        lfoHeaderLabels[idx].setColour(juce::Label::textColourId, juce::Colour(0xffe05a47));
        addAndMakeVisible(lfoHeaderLabels[idx]);

        lfoWaveBoxes[idx].addItemList(lfoWaves, 1);
        addAndMakeVisible(lfoWaveBoxes[idx]);

        lfoDivBoxes[idx].addItemList(lfoDivs, 1);
        addAndMakeVisible(lfoDivBoxes[idx]);

        lfoSyncToggles[idx].setButtonText("BPM SYNC");
        addAndMakeVisible(lfoSyncToggles[idx]);

        lfoRetrigToggles[idx].setButtonText("KEY RETRIG");
        addAndMakeVisible(lfoRetrigToggles[idx]);

        configureKnob(lfoRateSliders[idx], lfoRateLabels[idx], "FREE RATE (HZ)");

        lfoWaveAtts[idx]   = std::make_unique<ComboAtt> (audioProcessor.apvts, prefix + "Wave",   lfoWaveBoxes[idx]);
        lfoDivAtts[idx]    = std::make_unique<ComboAtt> (audioProcessor.apvts, prefix + "Div",    lfoDivBoxes[idx]);
        lfoSyncAtts[idx]   = std::make_unique<ButtonAtt>(audioProcessor.apvts, prefix + "Sync",   lfoSyncToggles[idx]);
        lfoRetrigAtts[idx] = std::make_unique<ButtonAtt>(audioProcessor.apvts, prefix + "Retrig", lfoRetrigToggles[idx]);
        lfoRateAtts[idx]   = std::make_unique<SliderAtt>(audioProcessor.apvts, prefix + "Rate",   lfoRateSliders[idx]);
    }

    configureKnob(xmodOsc3PitchSlider, xmodOsc3PitchLabel, "OSC 3 -> OSC 1 FM");
    configureKnob(xmodOsc3WaveSlider,  xmodOsc3WaveLabel,  "OSC 3 -> WAVE POS");
    configureKnob(xmodOsc3FiltSlider,  xmodOsc3FiltLabel,  "OSC 3 -> F1 CUTOFF");
    configureKnob(xmodEnv2PitchSlider, xmodEnv2PitchLabel, "ENV 2 -> OSC 1 PITCH");

    xmodOsc3PitchAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "xmodOsc3Pitch", xmodOsc3PitchSlider);
    xmodOsc3WaveAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, "xmodOsc3Wave",  xmodOsc3WaveSlider);
    xmodOsc3FiltAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, "xmodOsc3Filt",  xmodOsc3FiltSlider);
    xmodEnv2PitchAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "xmodEnv2Pitch", xmodEnv2PitchSlider);

    // =====================================================================
    // PAGE 3: 16-SLOT MODULATION MATRIX
    // =====================================================================
    const juce::StringArray modSrcNames {
        "Off", "Env 1 (Amp)", "Env 2 (Filter)", "Env 3 (Mod)",
        "LFO 1", "LFO 2", "LFO 3",
        "Velocity", "Mod Wheel", "Aftertouch", "Key Track",
        "Animate 1", "Animate 2"
    };
    const juce::StringArray modDstNames {
        "Off",
        "Osc 1 Pitch", "Osc 1 Wave Pos", "Osc 2 Pitch", "Osc 3 Pitch",
        "Unison Detune", "Osc 2 Mix", "Osc 3 Mix", "Sub Mix",
        "Filter 1 Cutoff", "Filter 1 Res", "Filter 1 Drive", "SEM Morph",
        "Filter 2 Cutoff", "Filter 2 Res", "Voice Spread",
        "LFO 1 Rate", "LFO 2 Rate", "Chorus Mix", "Delay Mix"
    };

    for (int s = 0; s < 16; ++s) {
        const auto idx = static_cast<size_t>(s);
        const juce::String prefix = "mod" + juce::String(s + 1);

        modSlotLabels[idx].setText("M" + juce::String(s + 1).paddedLeft('0', 2), juce::dontSendNotification);
        modSlotLabels[idx].setFont(juce::FontOptions(11.0f, juce::Font::bold));
        modSlotLabels[idx].setColour(juce::Label::textColourId, juce::Colour(0xffe05a47));
        addAndMakeVisible(modSlotLabels[idx]);

        modSrcBoxes[idx].addItemList(modSrcNames, 1);
        addAndMakeVisible(modSrcBoxes[idx]);

        modDstBoxes[idx].addItemList(modDstNames, 1);
        addAndMakeVisible(modDstBoxes[idx]);

        modAmtSliders[idx].setSliderStyle(juce::Slider::LinearHorizontal);
        modAmtSliders[idx].setTextBoxStyle(juce::Slider::TextBoxRight, false, 44, 18);
        addAndMakeVisible(modAmtSliders[idx]);

        modSrcAtts[idx] = std::make_unique<ComboAtt> (audioProcessor.apvts, prefix + "Src", modSrcBoxes[idx]);
        modDstAtts[idx] = std::make_unique<ComboAtt> (audioProcessor.apvts, prefix + "Dst", modDstBoxes[idx]);
        modAmtAtts[idx] = std::make_unique<SliderAtt>(audioProcessor.apvts, prefix + "Amt", modAmtSliders[idx]);
    }

    refreshWaveformMenu();
    setActivePage(ActivePage::MainSynth);
    setSize(1080, 670);
}

HyperION16AudioProcessorEditor::~HyperION16AudioProcessorEditor() {
    setLookAndFeel(nullptr);
}

void HyperION16AudioProcessorEditor::setActivePage(ActivePage newPage) {
    currentPage = newPage;

    auto styleTab = [this](juce::TextButton& btn, ActivePage page) {
        const bool active = (currentPage == page);
        btn.setColour(juce::TextButton::buttonColourId, active ? juce::Colour(0xffe05a47) : juce::Colour(0xff262b36));
        btn.setColour(juce::TextButton::textColourOffId, active ? juce::Colours::white : juce::Colour(0xffa8b0bf));
    };
    styleTab(tabMainBtn,   ActivePage::MainSynth);
    styleTab(tabEnvBtn,    ActivePage::Envelopes);
    styleTab(tabLfoBtn,    ActivePage::LFOsAndXMod);
    styleTab(tabMatrixBtn, ActivePage::ModMatrix);

    updatePageVisibility();
    resized();
    repaint();
}

void HyperION16AudioProcessorEditor::updatePageVisibility() {
    const bool isMain   = (currentPage == ActivePage::MainSynth);
    const bool isEnv    = (currentPage == ActivePage::Envelopes);
    const bool isLfo    = (currentPage == ActivePage::LFOsAndXMod);
    const bool isMatrix = (currentPage == ActivePage::ModMatrix);

    // Page 0
    waveScope.setVisible(isMain);
    bankBox.setVisible(isMain);      bankLabel.setVisible(isMain);
    waveBox.setVisible(isMain);      waveLabel.setVisible(isMain);
    unisonBox.setVisible(isMain);    unisonLabel.setVisible(isMain);
    f1ModelBox.setVisible(isMain);   f1ModelLabel.setVisible(isMain);
    routingBox.setVisible(isMain);   routingLabel.setVisible(isMain);
    f2ModeBox.setVisible(isMain);    f2ModeLabel.setVisible(isMain);
    loadWavButton.setVisible(isMain);

    wavePosSlider.setVisible(isMain);      wavePosLabel.setVisible(isMain);
    unisonDetuneSlider.setVisible(isMain); unisonDetuneLabel.setVisible(isMain);
    osc2MixSlider.setVisible(isMain);      osc2MixLabel.setVisible(isMain);
    osc2SemiSlider.setVisible(isMain);     osc2SemiLabel.setVisible(isMain);
    osc3MixSlider.setVisible(isMain);      osc3MixLabel.setVisible(isMain);
    subMixSlider.setVisible(isMain);       subMixLabel.setVisible(isMain);

    f1CutoffSlider.setVisible(isMain);     f1CutoffLabel.setVisible(isMain);
    f1ResSlider.setVisible(isMain);        f1ResLabel.setVisible(isMain);
    f1EnvAmtSlider.setVisible(isMain);     f1EnvAmtLabel.setVisible(isMain);
    f1DriveSlider.setVisible(isMain);      f1DriveLabel.setVisible(isMain);
    semMorphSlider.setVisible(isMain);     semMorphLabel.setVisible(isMain);
    f2CutoffSlider.setVisible(isMain);     f2CutoffLabel.setVisible(isMain);

    f2ResSlider.setVisible(isMain);        f2ResLabel.setVisible(isMain);
    vintageSlider.setVisible(isMain);      vintageLabel.setVisible(isMain);
    spreadSlider.setVisible(isMain);       spreadLabel.setVisible(isMain);
    chorusMixSlider.setVisible(isMain);    chorusMixLabel.setVisible(isMain);
    delayMixSlider.setVisible(isMain);     delayMixLabel.setVisible(isMain);
    masterGainSlider.setVisible(isMain);   masterGainLabel.setVisible(isMain);

    // Page 1
    for (size_t i = 0; i < 12; ++i) {
        envSliders[i].setVisible(isEnv);
        envLabels[i].setVisible(isEnv);
    }

    // Page 2
    for (size_t i = 0; i < 3; ++i) {
        lfoHeaderLabels[i].setVisible(isLfo);
        lfoWaveBoxes[i].setVisible(isLfo);
        lfoDivBoxes[i].setVisible(isLfo);
        lfoSyncToggles[i].setVisible(isLfo);
        lfoRetrigToggles[i].setVisible(isLfo);
        lfoRateSliders[i].setVisible(isLfo);
        lfoRateLabels[i].setVisible(isLfo);
    }
    xmodOsc3PitchSlider.setVisible(isLfo); xmodOsc3PitchLabel.setVisible(isLfo);
    xmodOsc3WaveSlider.setVisible(isLfo);  xmodOsc3WaveLabel.setVisible(isLfo);
    xmodOsc3FiltSlider.setVisible(isLfo);  xmodOsc3FiltLabel.setVisible(isLfo);
    xmodEnv2PitchSlider.setVisible(isLfo); xmodEnv2PitchLabel.setVisible(isLfo);

    // Page 3
    for (size_t s = 0; s < 16; ++s) {
        modSlotLabels[s].setVisible(isMatrix);
        modSrcBoxes[s].setVisible(isMatrix);
        modDstBoxes[s].setVisible(isMatrix);
        modAmtSliders[s].setVisible(isMatrix);
    }
}

void HyperION16AudioProcessorEditor::configureKnob(juce::Slider& slider, juce::Label& label, const juce::String& text) {
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 62, 16);
    addAndMakeVisible(slider);

    label.setText(text, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setFont(juce::FontOptions(10.5f, juce::Font::bold));
    addAndMakeVisible(label);
}

void HyperION16AudioProcessorEditor::refreshWaveformMenu() {
    const int bankIdx = static_cast<int>(audioProcessor.apvts.getRawParameterValue("osc1Bank")->load());
    const int currentWave = static_cast<int>(audioProcessor.apvts.getRawParameterValue("osc1Wave")->load());
    const auto bankId = static_cast<Redtails::Synth::SynthBankId>(bankIdx);

    const auto names = audioProcessor.getWavetableBank().getTableNamesForBank(bankId);
    waveBox.clear(juce::dontSendNotification);
    for (int i = 0; i < names.size(); ++i)
        waveBox.addItem(names[i], i + 1);

    const int safeIdx = std::clamp(currentWave, 0, std::max(0, names.size() - 1));
    waveBox.setSelectedId(safeIdx + 1, juce::dontSendNotification);
}

void HyperION16AudioProcessorEditor::openWavFileChooser() {
    fileChooser = std::make_unique<juce::FileChooser>(
        "Select Raw Synth Single-Cycle or Multi-Frame WAV",
        juce::File{},
        "*.wav;*.aif;*.aiff");

    constexpr int flags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;
    fileChooser->launchAsync(flags, [this](const juce::FileChooser& chooser) {
        const auto file = chooser.getResult();
        if (file.existsAsFile()) {
            const auto res = audioProcessor.loadCustomWavFile(file);
            waveScope.setStatusBanner(res.message);
            if (res.success)
                refreshWaveformMenu();
        }
    });
}

void HyperION16AudioProcessorEditor::paint(juce::Graphics& g) {
    const auto& theme = lookAndFeel.getTheme();
    auto bounds = getLocalBounds().toFloat();

    juce::ColourGradient bg(theme.chassisTop, 0.0f, 0.0f,
                            theme.chassisBottom, 0.0f, bounds.getBottom(), false);
    g.setGradientFill(bg);
    g.fillRect(bounds);

    constexpr float cheekW = 28.0f;
    lookAndFeel.drawEndcheek(g, bounds.removeFromLeft(cheekW), true);
    lookAndFeel.drawEndcheek(g, bounds.removeFromRight(cheekW), false);

    auto header = bounds.reduced(22.0f, 12.0f).removeFromTop(44.0f);
    g.setColour(juce::Colours::white);
    g.setFont(juce::FontOptions(21.0f, juce::Font::bold));
    g.drawText(theme.pluginTitle, header.removeFromTop(24.0f), juce::Justification::centredLeft);

    g.setColour(theme.accentColor);
    g.setFont(juce::FontOptions(11.0f, juce::Font::bold));
    g.drawText(theme.pluginSubtitle, header, juce::Justification::centredLeft);

    g.setColour(juce::Colour(0xff2b303c));
    if (currentPage == ActivePage::MainSynth) {
        g.drawHorizontalLine(396, 48.0f, static_cast<float>(getWidth()) - 48.0f);
        g.drawHorizontalLine(524, 48.0f, static_cast<float>(getWidth()) - 48.0f);
    } else if (currentPage == ActivePage::Envelopes) {
        g.drawHorizontalLine(265, 48.0f, static_cast<float>(getWidth()) - 48.0f);
        g.drawHorizontalLine(455, 48.0f, static_cast<float>(getWidth()) - 48.0f);
    } else if (currentPage == ActivePage::LFOsAndXMod) {
        g.drawHorizontalLine(430, 48.0f, static_cast<float>(getWidth()) - 48.0f);
        g.setColour(juce::Colour(0xffe05a47));
        g.setFont(juce::FontOptions(12.0f, juce::Font::bold));
        g.drawText("AUDIO-RATE POLY-MOD // CROSS-MODULATION ENGINE", 50, 438, 460, 20, juce::Justification::centredLeft);
    } else if (currentPage == ActivePage::ModMatrix) {
        g.drawVerticalLine(getWidth() / 2, 74.0f, static_cast<float>(getHeight()) - 20.0f);
    }
}

void HyperION16AudioProcessorEditor::resized() {
    auto inner = getLocalBounds().reduced(44, 14);

    // Header right-aligned tabs + dual Animate macros
    auto headerArea = inner.removeFromTop(48);
    auto rightHeader = headerArea.removeFromRight(680);

    auto animArea = rightHeader.removeFromRight(220);
    auto a1Box = animArea.removeFromLeft(106).reduced(2, 4);
    animate1Label.setBounds(a1Box.removeFromTop(14));
    animate1Slider.setBounds(a1Box);

    auto a2Box = animArea.reduced(2, 4);
    animate2Label.setBounds(a2Box.removeFromTop(14));
    animate2Slider.setBounds(a2Box);

    auto tabArea = rightHeader.reduced(4, 9);
    const int tabW = tabArea.getWidth() / 4;
    tabMainBtn  .setBounds(tabArea.removeFromLeft(tabW).reduced(2, 0));
    tabEnvBtn   .setBounds(tabArea.removeFromLeft(tabW).reduced(2, 0));
    tabLfoBtn   .setBounds(tabArea.removeFromLeft(tabW).reduced(2, 0));
    tabMatrixBtn.setBounds(tabArea.reduced(2, 0));

    inner.removeFromTop(6);

    if (currentPage == ActivePage::MainSynth) {
        auto selectorRow = inner.removeFromTop(44);
        const int btnW = 94;
        const int comboW = (selectorRow.getWidth() - btnW) / 6;

        auto placeCombo = [&](juce::ComboBox& box, juce::Label& lbl, int width) {
            auto slot = selectorRow.removeFromLeft(width).reduced(3, 0);
            lbl.setBounds(slot.removeFromTop(15));
            box.setBounds(slot.removeFromTop(26));
        };

        placeCombo(bankBox,    bankLabel,    comboW);
        placeCombo(waveBox,    waveLabel,    comboW);
        placeCombo(unisonBox,  unisonLabel,  comboW);
        placeCombo(f1ModelBox, f1ModelLabel, comboW);
        placeCombo(routingBox, routingLabel, comboW);
        placeCombo(f2ModeBox,  f2ModeLabel,  comboW);

        auto btnSlot = selectorRow.reduced(3, 0);
        btnSlot.removeFromTop(15);
        loadWavButton.setBounds(btnSlot.removeFromTop(26));

        inner.removeFromTop(8);
        waveScope.setBounds(inner.removeFromTop(104).reduced(3, 0));
        inner.removeFromTop(10);

        const int rowH = inner.getHeight() / 3;
        auto row1 = inner.removeFromTop(rowH);
        auto row2 = inner.removeFromTop(rowH);
        auto row3 = inner;

        auto placeKnob = [](juce::Rectangle<int> row, juce::Slider& s, juce::Label& l, int idx) {
            const int colW = row.getWidth() / 6;
            auto col = row.withX(row.getX() + idx * colW).withWidth(colW).reduced(6, 3);
            l.setBounds(col.removeFromTop(16));
            s.setBounds(col.reduced(8, 1));
        };

        placeKnob(row1, wavePosSlider,      wavePosLabel,      0);
        placeKnob(row1, unisonDetuneSlider, unisonDetuneLabel, 1);
        placeKnob(row1, osc2MixSlider,      osc2MixLabel,      2);
        placeKnob(row1, osc2SemiSlider,     osc2SemiLabel,     3);
        placeKnob(row1, osc3MixSlider,      osc3MixLabel,      4);
        placeKnob(row1, subMixSlider,       subMixLabel,       5);

        placeKnob(row2, f1CutoffSlider,     f1CutoffLabel,     0);
        placeKnob(row2, f1ResSlider,        f1ResLabel,        1);
        placeKnob(row2, f1EnvAmtSlider,     f1EnvAmtLabel,     2);
        placeKnob(row2, f1DriveSlider,      f1DriveLabel,      3);
        placeKnob(row2, semMorphSlider,     semMorphLabel,     4);
        placeKnob(row2, f2CutoffSlider,     f2CutoffLabel,     5);

        placeKnob(row3, f2ResSlider,        f2ResLabel,        0);
        placeKnob(row3, vintageSlider,      vintageLabel,      1);
        placeKnob(row3, spreadSlider,       spreadLabel,       2);
        placeKnob(row3, chorusMixSlider,    chorusMixLabel,    3);
        placeKnob(row3, delayMixSlider,     delayMixLabel,     4);
        placeKnob(row3, masterGainSlider,   masterGainLabel,   5);
    } else if (currentPage == ActivePage::Envelopes) {
        const int rowH = inner.getHeight() / 3;
        for (int r = 0; r < 3; ++r) {
            auto row = inner.removeFromTop(rowH).reduced(10, 8);
            const int colW = row.getWidth() / 4;
            for (int c = 0; c < 4; ++c) {
                const auto idx = static_cast<size_t>(r * 4 + c);
                auto col = row.withX(row.getX() + c * colW).withWidth(colW).reduced(18, 4);
                envLabels[idx].setBounds(col.removeFromTop(18));
                envSliders[idx].setBounds(col.reduced(14, 2));
            }
        }
    } else if (currentPage == ActivePage::LFOsAndXMod) {
        auto lfoArea = inner.removeFromTop(350);
        const int colW = lfoArea.getWidth() / 3;
        for (int i = 0; i < 3; ++i) {
            const auto idx = static_cast<size_t>(i);
            auto col = lfoArea.withX(lfoArea.getX() + i * colW).withWidth(colW).reduced(12, 6);
            lfoHeaderLabels[idx].setBounds(col.removeFromTop(22));
            lfoWaveBoxes[idx].setBounds(col.removeFromTop(28).reduced(0, 2));

            auto syncRow = col.removeFromTop(28);
            lfoSyncToggles[idx].setBounds(syncRow.removeFromLeft(syncRow.getWidth() / 2));
            lfoRetrigToggles[idx].setBounds(syncRow);

            lfoDivBoxes[idx].setBounds(col.removeFromTop(28).reduced(0, 2));
            col.removeFromTop(8);
            lfoRateLabels[idx].setBounds(col.removeFromTop(18));
            lfoRateSliders[idx].setBounds(col.reduced(36, 4));
        }

        inner.removeFromTop(34);
        auto xmodRow = inner.reduced(8, 4);
        const int xColW = xmodRow.getWidth() / 4;
        auto placeX = [&](juce::Slider& s, juce::Label& l, int idx) {
            auto col = xmodRow.withX(xmodRow.getX() + idx * xColW).withWidth(xColW).reduced(16, 2);
            l.setBounds(col.removeFromTop(18));
            s.setBounds(col.reduced(16, 2));
        };
        placeX(xmodOsc3PitchSlider, xmodOsc3PitchLabel, 0);
        placeX(xmodOsc3WaveSlider,  xmodOsc3WaveLabel,  1);
        placeX(xmodOsc3FiltSlider,  xmodOsc3FiltLabel,  2);
        placeX(xmodEnv2PitchSlider, xmodEnv2PitchLabel, 3);
    } else if (currentPage == ActivePage::ModMatrix) {
        // 2 columns x 8 rows = 16 modulation matrix slots
        const int halfW = inner.getWidth() / 2;
        auto leftCol  = inner.removeFromLeft(halfW).reduced(6, 4);
        auto rightCol = inner.reduced(6, 4);

        const int slotH = leftCol.getHeight() / 8;
        for (int s = 0; s < 16; ++s) {
            const auto idx = static_cast<size_t>(s);
            auto& parentCol = (s < 8) ? leftCol : rightCol;
            auto row = parentCol.removeFromTop(slotH).reduced(2, 5);

            modSlotLabels[idx].setBounds(row.removeFromLeft(34));
            modSrcBoxes[idx].setBounds(row.removeFromLeft(126).reduced(2, 2));
            modDstBoxes[idx].setBounds(row.removeFromLeft(134).reduced(2, 2));
            modAmtSliders[idx].setBounds(row.reduced(2, 2));
        }
    }
}
