#include "PluginEditor.h"

HyperION16AudioProcessorEditor::HyperION16AudioProcessorEditor(HyperION16AudioProcessor& p)
    : AudioProcessorEditor(&p),
      audioProcessor(p),
      lookAndFeel(themeEngine),
      wave3DScope(themeEngine, p.getWavetableBank(), p.apvts),
      dualFilterScope(themeEngine, p.apvts),
      envLfoScope(themeEngine, p.apvts),
      stereoMeter(themeEngine)
{
    setLookAndFeel(&lookAndFeel);

    // =====================================================================
    // TOP HEADER BAR (View Toggle, 5-Theme Selector & Animate 1/2 Macros)
    // =====================================================================
    synthViewBtn.onClick  = [this] { setMatrixOverlayVisible(false); };
    matrixViewBtn.onClick = [this] { setMatrixOverlayVisible(true); };
    addAndMakeVisible(synthViewBtn);
    addAndMakeVisible(matrixViewBtn);

    themeBox.addItemList({ "TI Polar", "Virus Indigo", "Solar Flare", "Acid Matrix", "Chroma Flow" }, 1);
    themeBox.onChange = [this] {
        const int idx = std::clamp(themeBox.getSelectedId() - 1, 0, 4);
        themeEngine.setTheme(static_cast<Redtails::UI::CyberThemeId>(idx));
        lookAndFeel.syncColours();
        repaint();
    };
    addAndMakeVisible(themeBox);
    themeAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, "uiTheme", themeBox);

    themeLabel.setText("COLOR THEME", juce::dontSendNotification);
    themeLabel.setFont(juce::FontOptions(9.0f, juce::Font::bold));
    themeLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(themeLabel);

    auto setupAnimate = [this](juce::Slider& s, juce::Label& l, const juce::String& text, bool secondary) {
        s.setSliderStyle(juce::Slider::LinearHorizontal);
        s.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        s.getProperties().set("secondaryAccent", secondary);
        addAndMakeVisible(s);

        l.setText(text, juce::dontSendNotification);
        l.setFont(juce::FontOptions(9.5f, juce::Font::bold));
        l.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(l);
    };
    setupAnimate(animate1Slider, animate1Label, "ANIMATE 1", false);
    setupAnimate(animate2Slider, animate2Label, "ANIMATE 2", true);
    animate1Att = std::make_unique<SliderAtt>(audioProcessor.apvts, "animate1", animate1Slider);
    animate2Att = std::make_unique<SliderAtt>(audioProcessor.apvts, "animate2", animate2Slider);

    // =====================================================================
    // COLUMN 01: OSCILLATORS, UNISON, SUB & POLY-MOD
    // =====================================================================
    addAndMakeVisible(wave3DScope);
    wave3DScope.onFilesDropped = [this](const juce::StringArray& dropped) {
        for (const auto& path : dropped) {
            const juce::File f(path);
            if (f.hasFileExtension("wav;aif;aiff")) {
                const auto res = audioProcessor.loadCustomWavFile(f);
                wave3DScope.setStatusBanner(res.message);
                if (res.success)
                    refreshWaveformMenu();
                break;
            }
        }
    };

    auto setupCombo = [this](juce::ComboBox& box, juce::Label& lbl, const juce::String& text) {
        addAndMakeVisible(box);
        lbl.setText(text, juce::dontSendNotification);
        lbl.setFont(juce::FontOptions(9.0f, juce::Font::bold));
        addAndMakeVisible(lbl);
    };

    setupCombo(bankBox,   bankLabel,   "BANK");
    bankBox.addItemList({ "Virus TI", "Jupiter-8", "Sequential / OB", "Novation Peak", "Diva Circuit", "User Custom WAV" }, 1);
    bankBox.onChange = [this] { refreshWaveformMenu(); };

    setupCombo(waveBox,   waveLabel,   "WAVEFORM");
    waveBox.addItemList({ "Wave 1", "Wave 2", "Wave 3", "Wave 4" }, 1);

    setupCombo(unisonBox, unisonLabel, "UNISON");
    unisonBox.addItemList({ "1 Voice", "3 Voices", "5 Voices", "7 HyperSaw" }, 1);

    setupCombo(subShapeBox, subShapeLabel, "SUB SHAPE");
    subShapeBox.addItemList({ "Sine", "Triangle", "Pulse" }, 1);

    addAndMakeVisible(loadWavButton);
    loadWavButton.onClick = [this] { openWavFileChooser(); };

    bankAtt     = std::make_unique<ComboAtt>(audioProcessor.apvts, "osc1Bank",     bankBox);
    waveAtt     = std::make_unique<ComboAtt>(audioProcessor.apvts, "osc1Wave",     waveBox);
    unisonAtt   = std::make_unique<ComboAtt>(audioProcessor.apvts, "unisonVoices", unisonBox);
    subShapeAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, "subShape",     subShapeBox);

    configureKnob(wavePosSlider,      wavePosLabel,      "WAVE POS",      false);
    configureKnob(unisonDetuneSlider, unisonDetuneLabel, "DETUNE",        false);
    configureKnob(unisonSpreadSlider, unisonSpreadLabel, "UNISON SPREAD", false);

    configureKnob(osc2MixSlider,      osc2MixLabel,      "OSC 2 MIX",     false);
    configureKnob(osc2SemiSlider,     osc2SemiLabel,     "OSC 2 SEMI",    false);
    configureKnob(osc2FineSlider,     osc2FineLabel,     "OSC 2 FINE",    false);

    configureKnob(osc3MixSlider,      osc3MixLabel,      "OSC 3 MIX",     false);
    configureKnob(osc3SemiSlider,     osc3SemiLabel,     "OSC 3 SEMI",    false);
    configureKnob(osc3FineSlider,     osc3FineLabel,     "OSC 3 FINE",    false);

    configureKnob(subMixSlider,       subMixLabel,       "SUB LEVEL",     false);
    configureKnob(noiseLevelSlider,   noiseLevelLabel,   "NOISE LEVEL",   false);
    configureKnob(noiseColorSlider,   noiseColorLabel,   "NOISE COLOR",   false);

    configureKnob(xmodOsc3PitchSlider, xmodOsc3PitchLabel, "OSC3->1 FM",   true);
    configureKnob(xmodOsc3WaveSlider,  xmodOsc3WaveLabel,  "OSC3->WAVE",   true);
    configureKnob(xmodOsc3FiltSlider,  xmodOsc3FiltLabel,  "OSC3->F1",     true);
    configureKnob(xmodEnv2PitchSlider, xmodEnv2PitchLabel, "ENV2->1 PT",   true);

    wavePosAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "wavePos",       wavePosSlider);
    unisonDetuneAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "unisonDetune",  unisonDetuneSlider);
    unisonSpreadAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "unisonSpread",  unisonSpreadSlider);

    osc2MixAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc2Mix",       osc2MixSlider);
    osc2SemiAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc2Semi",      osc2SemiSlider);
    osc2FineAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc2Fine",      osc2FineSlider);

    osc3MixAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc3Mix",       osc3MixSlider);
    osc3SemiAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc3Semi",      osc3SemiSlider);
    osc3FineAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc3Fine",      osc3FineSlider);

    subMixAtt       = std::make_unique<SliderAtt>(audioProcessor.apvts, "subMix",        subMixSlider);
    noiseLevelAtt   = std::make_unique<SliderAtt>(audioProcessor.apvts, "noiseLevel",    noiseLevelSlider);
    noiseColorAtt   = std::make_unique<SliderAtt>(audioProcessor.apvts, "noiseColor",    noiseColorSlider);

    xmodOsc3PitchAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "xmodOsc3Pitch", xmodOsc3PitchSlider);
    xmodOsc3WaveAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, "xmodOsc3Wave",  xmodOsc3WaveSlider);
    xmodOsc3FiltAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, "xmodOsc3Filt",  xmodOsc3FiltSlider);
    xmodEnv2PitchAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "xmodEnv2Pitch", xmodEnv2PitchSlider);

    // =====================================================================
    // COLUMN 02: DUAL ZDF FILTERS
    // =====================================================================
    addAndMakeVisible(dualFilterScope);

    auto setFilterRouting = [this](int routeIdx) {
        if (auto* routeParam = audioProcessor.apvts.getParameter("filterRouting"))
            routeParam->setValueNotifyingHost(routeParam->convertTo0to1(static_cast<float>(routeIdx)));
    };
    routeSerialBtn.onClick   = [setFilterRouting] { setFilterRouting(0); };
    routeParallelBtn.onClick = [setFilterRouting] { setFilterRouting(1); };
    routeSplitBtn.onClick    = [setFilterRouting] { setFilterRouting(2); };
    routeParallelBtn.getProperties().set("secondaryAccent", true);
    addAndMakeVisible(routeSerialBtn);
    addAndMakeVisible(routeParallelBtn);
    addAndMakeVisible(routeSplitBtn);

    setupCombo(f1ModelBox, f1ModelLabel, "F1 MODEL");
    f1ModelBox.addItemList({ "Jupiter LP 24dB", "Jupiter LP 12dB", "Oberheim SEM" }, 1);
    f1ModelAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, "filter1Model", f1ModelBox);

    setupCombo(f2ModeBox, f2ModeLabel, "F2 MODE");
    f2ModeBox.addItemList({ "LP 12dB", "BP 12dB", "HP 12dB", "Notch" }, 1);
    f2ModeAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, "filter2Mode", f2ModeBox);

    configureKnob(f1CutoffSlider, f1CutoffLabel, "F1 CUTOFF",  false);
    configureKnob(f1ResSlider,    f1ResLabel,    "F1 RES",     false);
    configureKnob(f1EnvAmtSlider, f1EnvAmtLabel, "F1 ENV AMT", false);
    configureKnob(f1DriveSlider,  f1DriveLabel,  "F1 DRIVE",   false);
    configureKnob(semMorphSlider, semMorphLabel, "SEM MORPH",  false);
    configureKnob(keyTrackSlider, keyTrackLabel, "KEY TRACK",  false);

    configureKnob(f2CutoffSlider, f2CutoffLabel, "F2 CUTOFF",  true);
    configureKnob(f2ResSlider,    f2ResLabel,    "F2 RES",     true);
    configureKnob(f2EnvAmtSlider, f2EnvAmtLabel, "F2 ENV AMT", true);
    configureKnob(f2SpreadSlider, f2SpreadLabel, "F2 SPREAD",  true);

    f1CutoffAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "filter1Cutoff", f1CutoffSlider);
    f1ResAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "filter1Res",    f1ResSlider);
    f1EnvAmtAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "filter1EnvAmt", f1EnvAmtSlider);
    f1DriveAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, "filter1Drive",  f1DriveSlider);
    semMorphAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "semMorph",      semMorphSlider);
    keyTrackAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "keyTrack",      keyTrackSlider);

    f2CutoffAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "filter2Cutoff", f2CutoffSlider);
    f2ResAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "filter2Res",    f2ResSlider);
    f2EnvAmtAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "f2EnvAmt",      f2EnvAmtSlider);
    f2SpreadAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "f2Spread",      f2SpreadSlider);

    // =====================================================================
    // COLUMN 03: 3 ANALOG ADSR ENVELOPES & 3 TEMPO-SYNCED LFOs
    // =====================================================================
    addAndMakeVisible(envLfoScope);

    static constexpr const char* kEnvIds[12] = {
        "env1A", "env1D", "env1S", "env1R",
        "env2A", "env2D", "env2S", "env2R",
        "env3A", "env3D", "env3S", "env3R"
    };
    static constexpr const char* kEnvShortNames[4] = { "ATTACK", "DECAY", "SUSTAIN", "RELEASE" };
    for (int i = 0; i < 12; ++i) {
        const auto idx = static_cast<size_t>(i);
        const bool isSecondary = (i >= 4 && i < 8);
        configureKnob(envSliders[idx], envLabels[idx], kEnvShortNames[i % 4], isSecondary);
        envAtts[idx] = std::make_unique<SliderAtt>(audioProcessor.apvts, kEnvIds[i], envSliders[idx]);
    }

    const juce::StringArray lfoWaves { "Sine", "Triangle", "Saw Up", "Ramp Down", "Square", "S&H Random", "Smooth Rand" };
    const juce::StringArray lfoDivs  { "4/1", "2/1", "1/1", "1/2D", "1/2", "1/2T", "1/4D", "1/4", "1/4T", "1/8D", "1/8", "1/8T", "1/16", "1/32" };

    for (int i = 0; i < 3; ++i) {
        const auto idx = static_cast<size_t>(i);
        const juce::String prefix = "lfo" + juce::String(i + 1);

        lfoTabBtns[idx].onClick = [this, i] { setSelectedLfoTab(i); };
        addAndMakeVisible(lfoTabBtns[idx]);

        lfoWaveBoxes[idx].addItemList(lfoWaves, 1);
        addAndMakeVisible(lfoWaveBoxes[idx]);

        lfoDivBoxes[idx].addItemList(lfoDivs, 1);
        addAndMakeVisible(lfoDivBoxes[idx]);

        lfoSyncToggles[idx].setButtonText("SYNC");
        addAndMakeVisible(lfoSyncToggles[idx]);

        lfoRetrigToggles[idx].setButtonText("RETRIG");
        addAndMakeVisible(lfoRetrigToggles[idx]);

        configureKnob(lfoRateSliders[idx], lfoRateLabels[idx], "RATE", i == 1);

        lfoWaveAtts[idx]   = std::make_unique<ComboAtt> (audioProcessor.apvts, prefix + "Wave",   lfoWaveBoxes[idx]);
        lfoDivAtts[idx]    = std::make_unique<ComboAtt> (audioProcessor.apvts, prefix + "Div",    lfoDivBoxes[idx]);
        lfoSyncAtts[idx]   = std::make_unique<ButtonAtt>(audioProcessor.apvts, prefix + "Sync",   lfoSyncToggles[idx]);
        lfoRetrigAtts[idx] = std::make_unique<ButtonAtt>(audioProcessor.apvts, prefix + "Retrig", lfoRetrigToggles[idx]);
        lfoRateAtts[idx]   = std::make_unique<SliderAtt>(audioProcessor.apvts, prefix + "Rate",   lfoRateSliders[idx]);
    }

    // =====================================================================
    // COLUMN 04: EXPANDED FX RACK, ANALOG DRIFT, MASTER DYNAMICS & METERS
    // =====================================================================
    auto configureMasterKnob = [this](juce::Slider& s, juce::Label& l, const juce::String& text, bool secondary) {
        configureKnob(s, l, text, secondary, 44, 11, 8.0f);
    };

    // Sub-card 1: Phaser (secondaryAccent = false)
    configureMasterKnob(phaserMixSlider,      phaserMixLabel,      "PHASER MIX", false);
    configureMasterKnob(phaserRateSlider,     phaserRateLabel,     "RATE",       false);
    configureMasterKnob(phaserDepthSlider,    phaserDepthLabel,    "SWEEP",      false);
    configureMasterKnob(phaserFeedbackSlider, phaserFeedbackLabel, "FEEDBACK",   false);

    // Sub-card 2: Chorus
    configureMasterKnob(chorusMixSlider,   chorusMixLabel,   "CHORUS MIX",  false);
    configureMasterKnob(chorusRateSlider,  chorusRateLabel,  "CHORUS RATE", false);
    configureMasterKnob(chorusDepthSlider, chorusDepthLabel, "DEPTH",       false);

    // Sub-card 3: Delay
    configureMasterKnob(delayMixSlider,      delayMixLabel,      "DELAY MIX", false);
    configureMasterKnob(delayTimeSlider,     delayTimeLabel,     "TIME (MS)", false);
    configureMasterKnob(delayFeedbackSlider, delayFeedbackLabel, "FEEDBACK",  false);

    // Sub-card 4: Reverb (secondaryAccent = true)
    configureMasterKnob(reverbMixSlider,   reverbMixLabel,   "REVERB MIX", true);
    configureMasterKnob(reverbDecaySlider, reverbDecayLabel, "DECAY",      true);
    configureMasterKnob(reverbSizeSlider,  reverbSizeLabel,  "SIZE",       true);
    configureMasterKnob(reverbDampSlider,  reverbDampLabel,  "DAMPING",    true);

    // Sub-card 5: Analog & Master (2-row grid)
    configureMasterKnob(vintageSlider,    vintageLabel,    "VINTAGE DRIFT", true);
    configureMasterKnob(spreadSlider,     spreadLabel,     "VOICE SPREAD",  true);
    configureMasterKnob(masterGainSlider, masterGainLabel, "MASTER GAIN",   false);

    configureMasterKnob(glueThreshSlider,     glueThreshLabel,     "GLUE THR", false);
    configureMasterKnob(glueRatioSlider,      glueRatioLabel,      "RATIO",    false);
    configureMasterKnob(glueMakeupSlider,     glueMakeupLabel,     "MAKEUP",   false);
    configureMasterKnob(limiterCeilingSlider, limiterCeilingLabel, "CEILING",  false);

    phaserMixAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "phaserMix",      phaserMixSlider);
    phaserRateAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "phaserRate",     phaserRateSlider);
    phaserDepthAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "phaserDepth",    phaserDepthSlider);
    phaserFeedbackAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "phaserFeedback", phaserFeedbackSlider);

    chorusMixAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "chorusMix",      chorusMixSlider);
    chorusRateAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "chorusRate",     chorusRateSlider);
    chorusDepthAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "chorusDepth",    chorusDepthSlider);

    delayMixAtt       = std::make_unique<SliderAtt>(audioProcessor.apvts, "delayMix",       delayMixSlider);
    delayTimeAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "delayTime",      delayTimeSlider);
    delayFeedbackAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, "delayFeedback",  delayFeedbackSlider);

    reverbMixAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "reverbMix",      reverbMixSlider);
    reverbDecayAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "reverbDecay",    reverbDecaySlider);
    reverbSizeAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "reverbSize",     reverbSizeSlider);
    reverbDampAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "reverbDamp",     reverbDampSlider);

    vintageAtt        = std::make_unique<SliderAtt>(audioProcessor.apvts, "vintageDrift",   vintageSlider);
    spreadAtt         = std::make_unique<SliderAtt>(audioProcessor.apvts, "voiceSpread",    spreadSlider);
    masterGainAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "masterGain",     masterGainSlider);

    glueThreshAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "glueThresh",     glueThreshSlider);
    glueRatioAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "glueRatio",      glueRatioSlider);
    glueMakeupAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "glueMakeup",     glueMakeupSlider);
    limiterCeilingAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "limiterCeiling", limiterCeilingSlider);

    addAndMakeVisible(stereoMeter);

    // =====================================================================
    // MODULATION MATRIX OVERLAY (16 SLOTS)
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

    // Sync initial theme from APVTS
    const int initTheme = static_cast<int>(audioProcessor.apvts.getRawParameterValue("uiTheme")->load());
    themeEngine.setTheme(static_cast<Redtails::UI::CyberThemeId>(std::clamp(initTheme, 0, 4)));
    lookAndFeel.syncColours();

    refreshWaveformMenu();
    setSelectedLfoTab(0);
    setMatrixOverlayVisible(false);

    setSize(1340, 750);
    startTimerHz(30);
}

HyperION16AudioProcessorEditor::~HyperION16AudioProcessorEditor() {
    stopTimer();
    setLookAndFeel(nullptr);
}

void HyperION16AudioProcessorEditor::timerCallback() {
    // Advance Chroma Flow slow hue cycle if active
    if (themeEngine.getThemeId() == Redtails::UI::CyberThemeId::ChromaFlow) {
        themeEngine.advance(1.0 / 30.0);
        lookAndFeel.syncColours();
    }

    // Update dual filter routing button highlights
    const int routing = static_cast<int>(audioProcessor.apvts.getRawParameterValue("filterRouting")->load());
    routeSerialBtn.setToggleState(routing == 0, juce::dontSendNotification);
    routeParallelBtn.setToggleState(routing == 1, juce::dontSendNotification);
    routeSplitBtn.setToggleState(routing == 2, juce::dontSendNotification);

    // Update stereo peak meter & master gain reduction meter
    stereoMeter.setLevels(audioProcessor.getOutputPeakLeft(), audioProcessor.getOutputPeakRight());

    const float rawGrDb = std::max(0.0f, audioProcessor.getGainReductionDb());
    currentGainReductionDb = std::max(rawGrDb, currentGainReductionDb * 0.84f);

    repaint();
}

void HyperION16AudioProcessorEditor::setMatrixOverlayVisible(bool showMatrix) {
    showingMatrixOverlay = showMatrix;
    synthViewBtn.setToggleState(!showMatrix, juce::dontSendNotification);
    matrixViewBtn.setToggleState(showMatrix, juce::dontSendNotification);

    const bool showMain = !showMatrix;

    // Column 01
    wave3DScope.setVisible(showMain);
    bankBox.setVisible(showMain);        bankLabel.setVisible(showMain);
    waveBox.setVisible(showMain);        waveLabel.setVisible(showMain);
    unisonBox.setVisible(showMain);      unisonLabel.setVisible(showMain);
    subShapeBox.setVisible(showMain);    subShapeLabel.setVisible(showMain);
    loadWavButton.setVisible(showMain);

    wavePosSlider.setVisible(showMain);       wavePosLabel.setVisible(showMain);
    unisonDetuneSlider.setVisible(showMain);  unisonDetuneLabel.setVisible(showMain);
    unisonSpreadSlider.setVisible(showMain);  unisonSpreadLabel.setVisible(showMain);
    osc2MixSlider.setVisible(showMain);       osc2MixLabel.setVisible(showMain);
    osc2SemiSlider.setVisible(showMain);      osc2SemiLabel.setVisible(showMain);
    osc2FineSlider.setVisible(showMain);      osc2FineLabel.setVisible(showMain);
    osc3MixSlider.setVisible(showMain);       osc3MixLabel.setVisible(showMain);
    osc3SemiSlider.setVisible(showMain);      osc3SemiLabel.setVisible(showMain);
    osc3FineSlider.setVisible(showMain);      osc3FineLabel.setVisible(showMain);
    subMixSlider.setVisible(showMain);        subMixLabel.setVisible(showMain);
    noiseLevelSlider.setVisible(showMain);    noiseLevelLabel.setVisible(showMain);
    noiseColorSlider.setVisible(showMain);    noiseColorLabel.setVisible(showMain);
    xmodOsc3PitchSlider.setVisible(showMain); xmodOsc3PitchLabel.setVisible(showMain);
    xmodOsc3WaveSlider.setVisible(showMain);  xmodOsc3WaveLabel.setVisible(showMain);
    xmodOsc3FiltSlider.setVisible(showMain);  xmodOsc3FiltLabel.setVisible(showMain);
    xmodEnv2PitchSlider.setVisible(showMain); xmodEnv2PitchLabel.setVisible(showMain);

    // Column 02
    dualFilterScope.setVisible(showMain);
    routeSerialBtn.setVisible(showMain);
    routeParallelBtn.setVisible(showMain);
    routeSplitBtn.setVisible(showMain);
    f1ModelBox.setVisible(showMain);     f1ModelLabel.setVisible(showMain);
    f2ModeBox.setVisible(showMain);      f2ModeLabel.setVisible(showMain);
    f1CutoffSlider.setVisible(showMain); f1CutoffLabel.setVisible(showMain);
    f1ResSlider.setVisible(showMain);    f1ResLabel.setVisible(showMain);
    f1EnvAmtSlider.setVisible(showMain); f1EnvAmtLabel.setVisible(showMain);
    f1DriveSlider.setVisible(showMain);  f1DriveLabel.setVisible(showMain);
    semMorphSlider.setVisible(showMain); semMorphLabel.setVisible(showMain);
    keyTrackSlider.setVisible(showMain); keyTrackLabel.setVisible(showMain);
    f2CutoffSlider.setVisible(showMain); f2CutoffLabel.setVisible(showMain);
    f2ResSlider.setVisible(showMain);    f2ResLabel.setVisible(showMain);
    f2EnvAmtSlider.setVisible(showMain); f2EnvAmtLabel.setVisible(showMain);
    f2SpreadSlider.setVisible(showMain); f2SpreadLabel.setVisible(showMain);

    // Column 03
    envLfoScope.setVisible(showMain);
    for (size_t i = 0; i < 12; ++i) {
        envSliders[i].setVisible(showMain);
        envLabels[i].setVisible(showMain);
    }
    for (int i = 0; i < 3; ++i) {
        const auto idx = static_cast<size_t>(i);
        const bool isLfoVisible = showMain && (i == selectedLfoTab);
        lfoTabBtns[idx].setVisible(showMain);
        lfoWaveBoxes[idx].setVisible(isLfoVisible);
        lfoDivBoxes[idx].setVisible(isLfoVisible);
        lfoSyncToggles[idx].setVisible(isLfoVisible);
        lfoRetrigToggles[idx].setVisible(isLfoVisible);
        lfoRateSliders[idx].setVisible(isLfoVisible);
        lfoRateLabels[idx].setVisible(isLfoVisible);
    }

    // Column 04 (Expanded Master FX Rack & Dynamics)
    phaserMixSlider.setVisible(showMain);      phaserMixLabel.setVisible(showMain);
    phaserRateSlider.setVisible(showMain);     phaserRateLabel.setVisible(showMain);
    phaserDepthSlider.setVisible(showMain);    phaserDepthLabel.setVisible(showMain);
    phaserFeedbackSlider.setVisible(showMain); phaserFeedbackLabel.setVisible(showMain);

    chorusMixSlider.setVisible(showMain);      chorusMixLabel.setVisible(showMain);
    chorusRateSlider.setVisible(showMain);     chorusRateLabel.setVisible(showMain);
    chorusDepthSlider.setVisible(showMain);    chorusDepthLabel.setVisible(showMain);

    delayMixSlider.setVisible(showMain);       delayMixLabel.setVisible(showMain);
    delayTimeSlider.setVisible(showMain);      delayTimeLabel.setVisible(showMain);
    delayFeedbackSlider.setVisible(showMain);  delayFeedbackLabel.setVisible(showMain);

    reverbMixSlider.setVisible(showMain);      reverbMixLabel.setVisible(showMain);
    reverbDecaySlider.setVisible(showMain);    reverbDecayLabel.setVisible(showMain);
    reverbSizeSlider.setVisible(showMain);     reverbSizeLabel.setVisible(showMain);
    reverbDampSlider.setVisible(showMain);     reverbDampLabel.setVisible(showMain);

    vintageSlider.setVisible(showMain);        vintageLabel.setVisible(showMain);
    spreadSlider.setVisible(showMain);         spreadLabel.setVisible(showMain);
    masterGainSlider.setVisible(showMain);     masterGainLabel.setVisible(showMain);

    glueThreshSlider.setVisible(showMain);     glueThreshLabel.setVisible(showMain);
    glueRatioSlider.setVisible(showMain);      glueRatioLabel.setVisible(showMain);
    glueMakeupSlider.setVisible(showMain);     glueMakeupLabel.setVisible(showMain);
    limiterCeilingSlider.setVisible(showMain); limiterCeilingLabel.setVisible(showMain);

    stereoMeter.setVisible(showMain);

    // Matrix Overlay
    for (size_t s = 0; s < 16; ++s) {
        modSlotLabels[s].setVisible(showMatrix);
        modSrcBoxes[s].setVisible(showMatrix);
        modDstBoxes[s].setVisible(showMatrix);
        modAmtSliders[s].setVisible(showMatrix);
    }

    resized();
    repaint();
}

void HyperION16AudioProcessorEditor::setSelectedLfoTab(int lfoIndex) {
    selectedLfoTab = std::clamp(lfoIndex, 0, 2);
    for (int i = 0; i < 3; ++i) {
        const auto idx = static_cast<size_t>(i);
        lfoTabBtns[idx].setToggleState(i == selectedLfoTab, juce::dontSendNotification);
        const bool vis = (!showingMatrixOverlay) && (i == selectedLfoTab);
        lfoWaveBoxes[idx].setVisible(vis);
        lfoDivBoxes[idx].setVisible(vis);
        lfoSyncToggles[idx].setVisible(vis);
        lfoRetrigToggles[idx].setVisible(vis);
        lfoRateSliders[idx].setVisible(vis);
        lfoRateLabels[idx].setVisible(vis);
    }
    resized();
    repaint();
}

void HyperION16AudioProcessorEditor::configureKnob(juce::Slider& slider, juce::Label& label,
                                                   const juce::String& text, bool secondaryAccent,
                                                   int textBoxWidth, int textBoxHeight,
                                                   float labelFontSize)
{
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, textBoxWidth, textBoxHeight);
    slider.getProperties().set("secondaryAccent", secondaryAccent);
    addAndMakeVisible(slider);

    label.setText(text, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setFont(juce::FontOptions(labelFontSize, juce::Font::bold));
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

    constexpr int chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;
    fileChooser->launchAsync(chooserFlags, [this](const juce::FileChooser& chooser) {
        const auto file = chooser.getResult();
        if (file.existsAsFile()) {
            const auto res = audioProcessor.loadCustomWavFile(file);
            wave3DScope.setStatusBanner(res.message);
            if (res.success)
                refreshWaveformMenu();
        }
    });
}

void HyperION16AudioProcessorEditor::paint(juce::Graphics& g) {
    const auto pal = themeEngine.getCurrentPalette();
    const auto bounds = getLocalBounds().toFloat();

    // Cyberpunk hardware chassis gradient
    juce::ColourGradient bg(pal.chassisTop, 0.0f, 0.0f,
                            pal.chassisBottom, 0.0f, bounds.getBottom(), false);
    g.setGradientFill(bg);
    g.fillRect(bounds);

    // Outer neon frame border
    g.setColour(pal.borderGlow);
    g.drawRoundedRectangle(bounds.reduced(3.0f), 8.0f, 1.4f);

    // Top Header Bar Background
    auto headerArea = bounds.reduced(12.0f, 10.0f).removeFromTop(54.0f);
    g.setColour(pal.moduleBg);
    g.fillRoundedRectangle(headerArea, 6.0f);
    g.setColour(pal.borderSubtle);
    g.drawRoundedRectangle(headerArea, 6.0f, 1.0f);

    // HYPERION16 Glowing Title & Status Pill
    auto titleBox = headerArea.reduced(12.0f, 5.0f).removeFromLeft(365.0f);
    g.setColour(pal.accentPrimary.withAlpha(0.28f));
    g.setFont(juce::FontOptions(23.0f, juce::Font::bold));
    g.drawText("HYPERION16", titleBox.withTrimmedTop(0.0f).removeFromTop(24.0f).translated(1.0f, 1.0f), juce::Justification::centredLeft);

    g.setColour(pal.accentPrimary);
    g.drawText("HYPERION16", titleBox.removeFromTop(24.0f), juce::Justification::centredLeft);

    g.setColour(pal.textMuted);
    g.setFont(juce::FontOptions(9.5f, juce::Font::bold));
    g.drawText("HYPERANALOG SYNTHESIZER // REDTAILS AUDIO LAB", titleBox.removeFromTop(12.0f), juce::Justification::centredLeft);

    // Neon Status Pill
    auto pill = titleBox.withTrimmedTop(2.0f).removeFromLeft(280.0f);
    g.setColour(pal.accentPrimary.withAlpha(0.14f));
    g.fillRoundedRectangle(pill, 3.0f);
    g.setColour(pal.accentPrimary.withAlpha(0.55f));
    g.drawRoundedRectangle(pill, 3.0f, 0.9f);
    g.setColour(pal.accentPrimary);
    g.setFont(juce::FontOptions(8.8f, juce::Font::bold));
    g.drawText("MODE: " + pal.tag + " [16-VOICE]", pill, juce::Justification::centred);

    // Sync label text colours dynamically to current theme
    themeLabel.setColour(juce::Label::textColourId, pal.accentPrimary);
    animate1Label.setColour(juce::Label::textColourId, pal.accentPrimary);
    animate2Label.setColour(juce::Label::textColourId, pal.accentSecondary);

    auto body = bounds.reduced(12.0f, 10.0f).withTrimmedTop(62.0f);

    if (showingMatrixOverlay) {
        g.setColour(pal.moduleBg);
        g.fillRoundedRectangle(body, 6.0f);
        g.setColour(pal.borderGlow);
        g.drawRoundedRectangle(body, 6.0f, 1.2f);

        g.setColour(pal.accentPrimary);
        g.setFont(juce::FontOptions(12.0f, juce::Font::bold));
        g.drawText("[16-SLOT POLYPHONIC & GLOBAL MODULATION MATRIX]", body.reduced(14.0f, 8.0f).removeFromTop(20.0f),
                   juce::Justification::centredLeft);

        g.setColour(pal.borderSubtle);
        g.drawVerticalLine(static_cast<int>(body.getCentreX()), body.getY() + 34.0f, body.getBottom() - 12.0f);
        return;
    }

    // 4 Left-to-Right Signal-Flow Module Columns
    const float gap = 8.0f;
    const float totalW = body.getWidth() - gap * 3.0f;
    const float colWidths[4] = {
        totalW * 0.30f, // [01 // OSCILLATORS & UNISON]
        totalW * 0.25f, // [02 // DUAL ZDF FILTERS]
        totalW * 0.27f, // [03 // ENVELOPES & LFOS]
        totalW * 0.18f  // [04 // AMP & MASTER FX]
    };
    const char* colTitles[4] = {
        "[01 // OSCILLATORS & UNISON]",
        "[02 // DUAL ZDF FILTERS]",
        "[03 // ENVELOPES & LFOS]",
        "[04 // AMP & MASTER FX]"
    };

    float curX = body.getX();
    for (int c = 0; c < 4; ++c) {
        juce::Rectangle<float> colRect(curX, body.getY(), colWidths[c], body.getHeight());
        g.setColour(pal.moduleBg);
        g.fillRoundedRectangle(colRect, 6.0f);
        g.setColour(pal.borderSubtle);
        g.drawRoundedRectangle(colRect, 6.0f, 1.0f);

        // Module header strip
        auto modHeader = colRect.removeFromTop(24.0f);
        g.setColour(pal.subCardBg);
        g.fillRoundedRectangle(modHeader, 5.0f);
        g.setColour(pal.accentPrimary);
        g.setFont(juce::FontOptions(10.5f, juce::Font::bold));
        g.drawText(colTitles[c], modHeader.reduced(10.0f, 0.0f), juce::Justification::centredLeft);

        // Signal-flow arrow between columns
        if (c < 3) {
            const float arrowX = curX + colWidths[c] + gap * 0.5f;
            const float arrowY = body.getY() + 12.0f;
            g.setColour(pal.accentSecondary);
            g.fillEllipse(arrowX - 2.5f, arrowY - 2.5f, 5.0f, 5.0f);
        }

        // Draw inner sub-cards per column for authentic Virus / Hive-2 hardware grouping
        auto innerCol = colRect.reduced(6.0f, 6.0f);
        if (c == 0) {
            innerCol.removeFromTop(168.0f); // Scope + selector row
            auto drawRowTag = [&](juce::Rectangle<float> r, const juce::String& tag, juce::Colour col) {
                g.setColour(pal.subCardBg.withAlpha(0.75f));
                g.fillRoundedRectangle(r, 4.0f);
                g.setColour(col);
                g.setFont(juce::FontOptions(8.5f, juce::Font::bold));
                g.drawText(tag, r.reduced(5.0f, 2.0f).removeFromLeft(56.0f), juce::Justification::centredLeft);
            };
            const float rH = (innerCol.getHeight() - 16.0f) / 5.0f;
            drawRowTag(innerCol.removeFromTop(rH), "OSC 1", pal.accentPrimary);
            innerCol.removeFromTop(4.0f);
            drawRowTag(innerCol.removeFromTop(rH), "OSC 2", pal.accentPrimary);
            innerCol.removeFromTop(4.0f);
            drawRowTag(innerCol.removeFromTop(rH), "OSC 3", pal.accentPrimary);
            innerCol.removeFromTop(4.0f);
            drawRowTag(innerCol.removeFromTop(rH), "SUB/NOISE", pal.accentTertiary);
            innerCol.removeFromTop(4.0f);
            drawRowTag(innerCol, "POLY-MOD", pal.accentSecondary);
        } else if (c == 1) {
            innerCol.removeFromTop(160.0f); // Dual filter scope + routing bar
            const float f1H = innerCol.getHeight() * 0.56f;
            auto f1Card = innerCol.removeFromTop(f1H);
            g.setColour(pal.subCardBg.withAlpha(0.75f));
            g.fillRoundedRectangle(f1Card, 4.0f);
            g.setColour(pal.accentPrimary);
            g.setFont(juce::FontOptions(9.0f, juce::Font::bold));
            g.drawText("FILTER 1", f1Card.reduced(6.0f, 4.0f).removeFromTop(14.0f), juce::Justification::centredLeft);

            innerCol.removeFromTop(6.0f);
            g.setColour(pal.subCardBg.withAlpha(0.75f));
            g.fillRoundedRectangle(innerCol, 4.0f);
            g.setColour(pal.accentSecondary);
            g.drawText("FILTER 2", innerCol.reduced(6.0f, 4.0f).removeFromTop(14.0f), juce::Justification::centredLeft);
        } else if (c == 2) {
            innerCol.removeFromTop(128.0f); // Env + LFO scope
            const float eH = 84.0f;
            const char* eTags[3] = { "ENV 1\n(AMP)", "ENV 2\n(FLT)", "ENV 3\n(MOD)" };
            for (int e = 0; e < 3; ++e) {
                auto eCard = innerCol.removeFromTop(eH);
                g.setColour(pal.subCardBg.withAlpha(0.75f));
                g.fillRoundedRectangle(eCard, 4.0f);
                g.setColour((e == 1) ? pal.accentSecondary : pal.accentPrimary);
                g.setFont(juce::FontOptions(8.5f, juce::Font::bold));
                g.drawFittedText(eTags[e], eCard.reduced(4.0f, 4.0f).removeFromLeft(42.0f).toNearestInt(),
                                 juce::Justification::centred, 2);
                innerCol.removeFromTop(4.0f);
            }
            g.setColour(pal.subCardBg.withAlpha(0.75f));
            g.fillRoundedRectangle(innerCol, 4.0f);
        } else if (c == 3) {
            // 5 compact stacked sub-cards next to the 6 px GR bar + 22 px stereo meter
            auto leftSub = innerCol.withTrimmedRight(32.0f);
            const char* fxTitles[5] = { "PHASER", "CHORUS", "DELAY", "REVERB", "ANALOG & MASTER" };
            constexpr float cardGap = 4.0f;
            const float unitH = (leftSub.getHeight() - cardGap * 4.0f) / 6.0f;

            for (int k = 0; k < 5; ++k) {
                const float h = (k == 4) ? (unitH * 2.0f) : unitH;
                auto card = (k == 4) ? leftSub : leftSub.removeFromTop(h);
                g.setColour(pal.subCardBg.withAlpha(0.75f));
                g.fillRoundedRectangle(card, 4.0f);
                g.setColour((k == 3) ? pal.accentSecondary : pal.accentPrimary);
                g.setFont(juce::FontOptions(8.2f, juce::Font::bold));
                g.drawText(fxTitles[k], card.reduced(5.0f, 1.0f).removeFromTop(12.0f), juce::Justification::centredLeft);
                if (k < 4)
                    leftSub.removeFromTop(cardGap);
            }

            // Slim 6 px Gain Reduction bar next to Stereo Level Meter
            if (!grMeterBounds.isEmpty()) {
                const auto grRect = grMeterBounds.toFloat().reduced(0.5f, 1.0f);
                g.setColour(pal.scopeBg);
                g.fillRoundedRectangle(grRect, 2.5f);

                const auto grInner = grRect.reduced(1.2f, 3.0f);
                const float grNorm = std::clamp(currentGainReductionDb / 18.0f, 0.0f, 1.0f);
                if (grNorm > 0.002f) {
                    const float fillH = grInner.getHeight() * grNorm;
                    auto fillRect = grInner.withHeight(fillH);
                    g.setColour(pal.accentSecondary.withAlpha(0.30f));
                    g.fillRoundedRectangle(fillRect.expanded(0.5f, 0.0f), 1.5f);
                    g.setColour(pal.accentSecondary);
                    g.fillRoundedRectangle(fillRect, 1.5f);
                }

                g.setColour(pal.borderSubtle);
                g.drawRoundedRectangle(grRect, 2.5f, 0.8f);
            }
        }

        curX += colWidths[c] + gap;
    }
}

void HyperION16AudioProcessorEditor::resized() {
    auto bounds = getLocalBounds().reduced(12, 10);

    // Top Header Bar
    auto header = bounds.removeFromTop(54).reduced(10, 6);
    header.removeFromLeft(375); // Title & status pill

    // View Switcher Buttons (Signal Flow vs Mod Matrix 16)
    auto viewArea = header.removeFromLeft(240).reduced(4, 5);
    synthViewBtn .setBounds(viewArea.removeFromLeft(viewArea.getWidth() / 2).reduced(2, 0));
    matrixViewBtn.setBounds(viewArea.reduced(2, 0));

    // 5-Theme Selector
    auto themeArea = header.removeFromLeft(155).reduced(6, 2);
    themeLabel.setBounds(themeArea.removeFromTop(13));
    themeBox.setBounds(themeArea.removeFromTop(24));

    // Dual Animate 1 & 2 Performance Macros on top-right
    auto animArea = header.reduced(6, 2);
    const int halfAnimW = animArea.getWidth() / 2;
    auto a1Box = animArea.removeFromLeft(halfAnimW).reduced(4, 0);
    animate1Label.setBounds(a1Box.removeFromTop(14));
    animate1Slider.setBounds(a1Box);

    auto a2Box = animArea.reduced(4, 0);
    animate2Label.setBounds(a2Box.removeFromTop(14));
    animate2Slider.setBounds(a2Box);

    bounds.removeFromTop(8);

    // If Mod Matrix Overlay is active, lay out the 16 slots across 2 columns
    if (showingMatrixOverlay) {
        auto matrixBody = bounds.reduced(14, 34);
        const int halfW = matrixBody.getWidth() / 2;
        auto leftCol  = matrixBody.removeFromLeft(halfW).reduced(6, 2);
        auto rightCol = matrixBody.reduced(6, 2);

        const int slotH = leftCol.getHeight() / 8;
        for (int s = 0; s < 16; ++s) {
            const auto idx = static_cast<size_t>(s);
            auto& parentCol = (s < 8) ? leftCol : rightCol;
            auto row = parentCol.removeFromTop(slotH).reduced(2, 6);

            modSlotLabels[idx].setBounds(row.removeFromLeft(36));
            modSrcBoxes[idx].setBounds(row.removeFromLeft(145).reduced(2, 2));
            modDstBoxes[idx].setBounds(row.removeFromLeft(155).reduced(2, 2));
            modAmtSliders[idx].setBounds(row.reduced(2, 2));
        }
        return;
    }

    // 4 Left-to-Right Signal-Flow Columns
    constexpr int gap = 8;
    const int totalW = bounds.getWidth() - gap * 3;
    const int wCol1 = static_cast<int>(totalW * 0.30f);
    const int wCol2 = static_cast<int>(totalW * 0.25f);
    const int wCol3 = static_cast<int>(totalW * 0.27f);
    const int wCol4 = totalW - wCol1 - wCol2 - wCol3;

    auto col1 = bounds.removeFromLeft(wCol1);
    bounds.removeFromLeft(gap);
    auto col2 = bounds.removeFromLeft(wCol2);
    bounds.removeFromLeft(gap);
    auto col3 = bounds.removeFromLeft(wCol3);
    bounds.removeFromLeft(gap);
    auto col4 = bounds;

    auto placeKnob = [](juce::Rectangle<int> cell, juce::Slider& s, juce::Label& l, int labelH = 12) {
        l.setBounds(cell.removeFromTop(labelH));
        s.setBounds(cell.reduced(1, 0));
    };

    // =====================================================================
    // COLUMN 01 LAYOUT: OSCILLATORS & UNISON
    // =====================================================================
    {
        auto inner = col1.withTrimmedTop(24).reduced(6, 6);
        wave3DScope.setBounds(inner.removeFromTop(124));
        inner.removeFromTop(4);

        auto selRow = inner.removeFromTop(36);
        const int btnW = 66;
        const int cbW = (selRow.getWidth() - btnW) / 3;
        auto placeCb = [&](juce::ComboBox& b, juce::Label& l, int w) {
            auto s = selRow.removeFromLeft(w).reduced(2, 0);
            l.setBounds(s.removeFromTop(12));
            b.setBounds(s.removeFromTop(22));
        };
        placeCb(bankBox,   bankLabel,   cbW);
        placeCb(waveBox,   waveLabel,   cbW);
        placeCb(unisonBox, unisonLabel, cbW);
        auto bSlot = selRow.reduced(2, 0);
        bSlot.removeFromTop(12);
        loadWavButton.setBounds(bSlot.removeFromTop(22));

        inner.removeFromTop(4);
        const int rowH = (inner.getHeight() - 16) / 5;

        // Row A: Osc 1 Wave Pos, Detune, Unison Spread
        auto rA = inner.removeFromTop(rowH).withTrimmedLeft(54).reduced(2, 2);
        const int w3 = rA.getWidth() / 3;
        placeKnob(rA.removeFromLeft(w3), wavePosSlider,      wavePosLabel);
        placeKnob(rA.removeFromLeft(w3), unisonDetuneSlider, unisonDetuneLabel);
        placeKnob(rA,                    unisonSpreadSlider, unisonSpreadLabel);
        inner.removeFromTop(4);

        // Row B: Osc 2 Mix, Semi, Fine
        auto rB = inner.removeFromTop(rowH).withTrimmedLeft(54).reduced(2, 2);
        placeKnob(rB.removeFromLeft(w3), osc2MixSlider,  osc2MixLabel);
        placeKnob(rB.removeFromLeft(w3), osc2SemiSlider, osc2SemiLabel);
        placeKnob(rB,                    osc2FineSlider, osc2FineLabel);
        inner.removeFromTop(4);

        // Row C: Osc 3 Mix, Semi, Fine
        auto rC = inner.removeFromTop(rowH).withTrimmedLeft(54).reduced(2, 2);
        placeKnob(rC.removeFromLeft(w3), osc3MixSlider,  osc3MixLabel);
        placeKnob(rC.removeFromLeft(w3), osc3SemiSlider, osc3SemiLabel);
        placeKnob(rC,                    osc3FineSlider, osc3FineLabel);
        inner.removeFromTop(4);

        // Row D: Sub Level, Sub Shape, Noise Level, Noise Color
        auto rD = inner.removeFromTop(rowH).withTrimmedLeft(54).reduced(2, 2);
        const int w4 = rD.getWidth() / 4;
        placeKnob(rD.removeFromLeft(w4), subMixSlider, subMixLabel);
        auto subShSlot = rD.removeFromLeft(w4).reduced(2, 6);
        subShapeLabel.setBounds(subShSlot.removeFromTop(12));
        subShapeBox.setBounds(subShSlot.removeFromTop(22));
        placeKnob(rD.removeFromLeft(w4), noiseLevelSlider, noiseLevelLabel);
        placeKnob(rD,                    noiseColorSlider, noiseColorLabel);
        inner.removeFromTop(4);

        // Row E: Audio-Rate Poly-Mod (4 knobs)
        auto rE = inner.withTrimmedLeft(54).reduced(2, 2);
        placeKnob(rE.removeFromLeft(w4), xmodOsc3PitchSlider, xmodOsc3PitchLabel);
        placeKnob(rE.removeFromLeft(w4), xmodOsc3WaveSlider,  xmodOsc3WaveLabel);
        placeKnob(rE.removeFromLeft(w4), xmodOsc3FiltSlider,  xmodOsc3FiltLabel);
        placeKnob(rE,                    xmodEnv2PitchSlider, xmodEnv2PitchLabel);
    }

    // =====================================================================
    // COLUMN 02 LAYOUT: DUAL ZDF FILTERS
    // =====================================================================
    {
        auto inner = col2.withTrimmedTop(24).reduced(6, 6);
        dualFilterScope.setBounds(inner.removeFromTop(124));
        inner.removeFromTop(4);

        auto routeBar = inner.removeFromTop(26);
        const int rBtnW = routeBar.getWidth() / 3;
        routeSerialBtn  .setBounds(routeBar.removeFromLeft(rBtnW).reduced(2, 0));
        routeParallelBtn.setBounds(routeBar.removeFromLeft(rBtnW).reduced(2, 0));
        routeSplitBtn   .setBounds(routeBar.reduced(2, 0));

        inner.removeFromTop(6);
        const int f1H = static_cast<int>(inner.getHeight() * 0.56f);
        auto f1Area = inner.removeFromTop(f1H).reduced(4, 3);

        // Filter 1 Header + Model Selector
        auto f1Top = f1Area.removeFromTop(22);
        f1Top.removeFromLeft(66);
        f1ModelLabel.setBounds(f1Top.removeFromLeft(54));
        f1ModelBox.setBounds(f1Top);
        f1Area.removeFromTop(4);

        const int f1RowH = f1Area.getHeight() / 2;
        auto f1R1 = f1Area.removeFromTop(f1RowH);
        const int kW3 = f1R1.getWidth() / 3;
        placeKnob(f1R1.removeFromLeft(kW3), f1CutoffSlider, f1CutoffLabel);
        placeKnob(f1R1.removeFromLeft(kW3), f1ResSlider,    f1ResLabel);
        placeKnob(f1R1,                     f1EnvAmtSlider, f1EnvAmtLabel);

        auto f1R2 = f1Area;
        placeKnob(f1R2.removeFromLeft(kW3), f1DriveSlider,  f1DriveLabel);
        placeKnob(f1R2.removeFromLeft(kW3), semMorphSlider, semMorphLabel);
        placeKnob(f1R2,                     keyTrackSlider, keyTrackLabel);

        inner.removeFromTop(6);
        auto f2Area = inner.reduced(4, 3);
        auto f2Top = f2Area.removeFromTop(22);
        f2Top.removeFromLeft(66);
        f2ModeLabel.setBounds(f2Top.removeFromLeft(50));
        f2ModeBox.setBounds(f2Top);
        f2Area.removeFromTop(6);

        const int kW4 = f2Area.getWidth() / 4;
        placeKnob(f2Area.removeFromLeft(kW4), f2CutoffSlider, f2CutoffLabel);
        placeKnob(f2Area.removeFromLeft(kW4), f2ResSlider,    f2ResLabel);
        placeKnob(f2Area.removeFromLeft(kW4), f2EnvAmtSlider, f2EnvAmtLabel);
        placeKnob(f2Area,                     f2SpreadSlider, f2SpreadLabel);
    }

    // =====================================================================
    // COLUMN 03 LAYOUT: 3 ANALOG ADSR ENVELOPES & 3 TEMPO-SYNCED LFOs
    // =====================================================================
    {
        auto inner = col3.withTrimmedTop(24).reduced(6, 6);
        envLfoScope.setBounds(inner.removeFromTop(124));
        inner.removeFromTop(4);

        const int eH = 84;
        for (int e = 0; e < 3; ++e) {
            auto eRow = inner.removeFromTop(eH).withTrimmedLeft(44).reduced(2, 2);
            const int kW = eRow.getWidth() / 4;
            for (int c = 0; c < 4; ++c) {
                const auto idx = static_cast<size_t>(e * 4 + c);
                placeKnob(eRow.removeFromLeft(kW), envSliders[idx], envLabels[idx]);
            }
            inner.removeFromTop(4);
        }

        // LFO Section at bottom of Column 3
        auto lfoBox = inner.reduced(4, 4);
        auto tabRow = lfoBox.removeFromTop(22);
        const int tW = tabRow.getWidth() / 3;
        lfoTabBtns[0].setBounds(tabRow.removeFromLeft(tW).reduced(2, 0));
        lfoTabBtns[1].setBounds(tabRow.removeFromLeft(tW).reduced(2, 0));
        lfoTabBtns[2].setBounds(tabRow.reduced(2, 0));
        lfoBox.removeFromTop(4);

        const auto idx = static_cast<size_t>(selectedLfoTab);
        auto rateSlot = lfoBox.removeFromLeft(78);
        placeKnob(rateSlot, lfoRateSliders[idx], lfoRateLabels[idx]);

        auto rightLfo = lfoBox.reduced(4, 2);
        auto topControls = rightLfo.removeFromTop(24);
        lfoWaveBoxes[idx].setBounds(topControls.removeFromLeft(topControls.getWidth() / 2).reduced(2, 0));
        lfoDivBoxes[idx].setBounds(topControls.reduced(2, 0));

        rightLfo.removeFromTop(4);
        auto botControls = rightLfo.removeFromTop(24);
        lfoSyncToggles[idx].setBounds(botControls.removeFromLeft(botControls.getWidth() / 2).reduced(2, 0));
        lfoRetrigToggles[idx].setBounds(botControls.reduced(2, 0));
    }

    // =====================================================================
    // COLUMN 04 LAYOUT: 5 STACKED MASTER FX SUB-CARDS + GR & STEREO METERS
    // =====================================================================
    {
        auto inner = col4.withTrimmedTop(24).reduced(6, 6);

        // Right strip: 22 px stereoMeter + 2 px gap + 6 px Gain Reduction bar
        stereoMeter.setBounds(inner.removeFromRight(22));
        inner.removeFromRight(2);
        grMeterBounds = inner.removeFromRight(6);
        inner.removeFromRight(2);

        constexpr int cardGap = 4;
        const int unitH = (inner.getHeight() - cardGap * 4) / 6;

        // Card 1: Phaser (4 knobs)
        auto c1 = inner.removeFromTop(unitH).withTrimmedTop(12).reduced(1, 1);
        const int w4 = c1.getWidth() / 4;
        placeKnob(c1.removeFromLeft(w4), phaserMixSlider,      phaserMixLabel,      10);
        placeKnob(c1.removeFromLeft(w4), phaserRateSlider,     phaserRateLabel,     10);
        placeKnob(c1.removeFromLeft(w4), phaserDepthSlider,    phaserDepthLabel,    10);
        placeKnob(c1,                    phaserFeedbackSlider, phaserFeedbackLabel, 10);
        inner.removeFromTop(cardGap);

        // Card 2: Chorus (3 knobs)
        auto c2 = inner.removeFromTop(unitH).withTrimmedTop(12).reduced(1, 1);
        const int w3 = c2.getWidth() / 3;
        placeKnob(c2.removeFromLeft(w3), chorusMixSlider,   chorusMixLabel,   10);
        placeKnob(c2.removeFromLeft(w3), chorusRateSlider,  chorusRateLabel,  10);
        placeKnob(c2,                    chorusDepthSlider, chorusDepthLabel, 10);
        inner.removeFromTop(cardGap);

        // Card 3: Delay (3 knobs)
        auto c3 = inner.removeFromTop(unitH).withTrimmedTop(12).reduced(1, 1);
        placeKnob(c3.removeFromLeft(w3), delayMixSlider,      delayMixLabel,      10);
        placeKnob(c3.removeFromLeft(w3), delayTimeSlider,     delayTimeLabel,     10);
        placeKnob(c3,                    delayFeedbackSlider, delayFeedbackLabel, 10);
        inner.removeFromTop(cardGap);

        // Card 4: Reverb (4 knobs)
        auto c4 = inner.removeFromTop(unitH).withTrimmedTop(12).reduced(1, 1);
        placeKnob(c4.removeFromLeft(w4), reverbMixSlider,   reverbMixLabel,   10);
        placeKnob(c4.removeFromLeft(w4), reverbDecaySlider, reverbDecayLabel, 10);
        placeKnob(c4.removeFromLeft(w4), reverbSizeSlider,  reverbSizeLabel,  10);
        placeKnob(c4,                    reverbDampSlider,  reverbDampLabel,  10);
        inner.removeFromTop(cardGap);

        // Card 5: Analog & Master (2-row grid: Vintage Drift, Voice Spread, Master Gain / Glue Thr, Ratio, Makeup, Ceiling)
        auto c5 = inner.withTrimmedTop(12).reduced(1, 1);
        const int halfC5H = c5.getHeight() / 2;

        auto c5Row1 = c5.removeFromTop(halfC5H);
        const int r1W = c5Row1.getWidth() / 3;
        placeKnob(c5Row1.removeFromLeft(r1W), vintageSlider,    vintageLabel,    10);
        placeKnob(c5Row1.removeFromLeft(r1W), spreadSlider,     spreadLabel,     10);
        placeKnob(c5Row1,                     masterGainSlider, masterGainLabel, 10);

        auto c5Row2 = c5;
        const int r2W = c5Row2.getWidth() / 4;
        placeKnob(c5Row2.removeFromLeft(r2W), glueThreshSlider,     glueThreshLabel,     10);
        placeKnob(c5Row2.removeFromLeft(r2W), glueRatioSlider,      glueRatioLabel,      10);
        placeKnob(c5Row2.removeFromLeft(r2W), glueMakeupSlider,     glueMakeupLabel,     10);
        placeKnob(c5Row2,                     limiterCeilingSlider, limiterCeilingLabel, 10);
    }
}