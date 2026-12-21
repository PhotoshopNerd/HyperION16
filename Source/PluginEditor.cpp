#include "PluginEditor.h"

namespace {

void setParameterWithGesture(juce::RangedAudioParameter* parameter, float normalizedValue) {
    if (parameter == nullptr)
        return;
    parameter->beginChangeGesture();
    parameter->setValueNotifyingHost(normalizedValue);
    parameter->endChangeGesture();
}

struct HardwareChassisCache {
    juce::Image image;
    int width = 0;
    int height = 0;
    juce::uint32 topArgb = 0;
    juce::uint32 botArgb = 0;

    const juce::Image& get(int w, int h, juce::Colour topCol, juce::Colour botCol) {
        if (w <= 0 || h <= 0)
            return image;

        const auto tArgb = topCol.getARGB();
        const auto bArgb = botCol.getARGB();
        if (image.isValid() && width == w && height == h && topArgb == tArgb && botArgb == bArgb)
            return image;

        width = w;
        height = h;
        topArgb = tArgb;
        botArgb = bArgb;
        image = juce::Image(juce::Image::ARGB, w, h, true);

        juce::Graphics g(image);
        juce::ColourGradient bg(topCol, 0.0f, 0.0f, botCol, 0.0f, static_cast<float>(h), false);
        bg.addColour(0.48, topCol.interpolatedWith(botCol, 0.42f));
        g.setGradientFill(bg);
        g.fillAll();

        // Horizontal brushed-aluminum micro-grain
        juce::Random rng(1616);
        for (int y = 0; y < h; ++y) {
            const float delta = (rng.nextFloat() - 0.5f) * 0.042f;
            g.setColour(delta > 0.0f ? juce::Colours::white.withAlpha(delta)
                                     : juce::Colours::black.withAlpha(-delta));
            g.drawHorizontalLine(y, 0.0f, static_cast<float>(w));
        }

        // Soft studio top-down metallic sheen
        juce::ColourGradient sheen(juce::Colours::white.withAlpha(0.055f), static_cast<float>(w) * 0.30f, 0.0f,
                                   juce::Colours::transparentWhite, static_cast<float>(w) * 0.30f, static_cast<float>(h) * 0.42f, false);
        g.setGradientFill(sheen);
        g.fillAll();

        // Gentle outer chassis vignette for 3D depth
        juce::ColourGradient vignette(juce::Colours::transparentBlack, static_cast<float>(w) * 0.5f, static_cast<float>(h) * 0.45f,
                                      juce::Colours::black.withAlpha(0.24f), 0.0f, static_cast<float>(h), true);
        g.setGradientFill(vignette);
        g.fillAll();

        return image;
    }
};

void drawBeveledPanel(juce::Graphics& g, juce::Rectangle<float> r, float corner,
                      juce::Colour fillCol, juce::Colour borderCol)
{
    g.setColour(juce::Colours::black.withAlpha(0.34f));
    g.fillRoundedRectangle(r.translated(0.0f, 1.5f), corner);

    juce::ColourGradient grad(fillCol.brighter(0.06f), r.getX(), r.getY(),
                              fillCol.darker(0.10f), r.getX(), r.getBottom(), false);
    g.setGradientFill(grad);
    g.fillRoundedRectangle(r, corner);

    g.setColour(juce::Colours::white.withAlpha(0.06f));
    g.drawRoundedRectangle(r.reduced(0.8f), std::max(1.0f, corner - 0.8f), 0.8f);

    g.setColour(borderCol);
    g.drawRoundedRectangle(r, corner, 1.0f);
}

void drawRecessedSubCard(juce::Graphics& g, juce::Rectangle<float> r, float corner,
                         juce::Colour fillCol, juce::Colour borderCol)
{
    juce::ColourGradient grad(fillCol.darker(0.08f), r.getX(), r.getY(),
                              fillCol.brighter(0.04f), r.getX(), r.getBottom(), false);
    g.setGradientFill(grad);
    g.fillRoundedRectangle(r, corner);

    g.setColour(juce::Colours::black.withAlpha(0.45f));
    g.drawRoundedRectangle(r, corner, 1.0f);

    g.setColour(borderCol.withAlpha(0.32f));
    g.drawRoundedRectangle(r.reduced(0.8f), std::max(1.0f, corner - 0.8f), 0.7f);
}

} // namespace

HyperION16AudioProcessorEditor::HyperION16AudioProcessorEditor(HyperION16AudioProcessor& p)
    : AudioProcessorEditor(&p),
      audioProcessor(p),
      lookAndFeel(themeEngine),
      wave3DScope(themeEngine, p.getWavetableBank(), p.apvts),
      dualFilterScope(themeEngine, p.apvts),
      envLfoScope(themeEngine, p.apvts),
      singleLfoScope(themeEngine, p.apvts),
      stereoMeter(themeEngine),
      presetBrowser(p, themeEngine),
      multiMixerView(p.getMultiEngine(), themeEngine, [this](int partIdx) {
          audioProcessor.selectActiveEditPart(partIdx);
          refreshPresetMenu();
          refreshWaveformMenu();
          setActiveView(ActiveView::SignalFlow);
      }),
      arpGridView(p.getMultiEngine(), themeEngine)
{
    namespace PID = Redtails::Synth::ParamIDs;

    setLookAndFeel(&lookAndFeel);
    logoImage = juce::ImageFileFormat::loadFrom(
        Redtails::UI::kHyperion16LogoPng,
        static_cast<size_t>(Redtails::UI::kHyperion16LogoPngSize));

    // =====================================================================
    // TOP HEADER BAR (View Toggle, Preset Browser, Theme + Auto-Sync, Animate 1/2)
    // =====================================================================
    synthViewBtn.onClick  = [this] { setActiveView(ActiveView::SignalFlow); };
    matrixViewBtn.onClick = [this] { setActiveView(ActiveView::ModMatrix); };
    presetViewBtn.onClick = [this] {
        setActiveView(activeView == ActiveView::PresetBrowser
            ? ActiveView::SignalFlow
            : ActiveView::PresetBrowser);
    };
    presetViewBtn.getProperties().set("secondaryAccent", true);
    multiViewBtn.onClick = [this] {
        setActiveView(activeView == ActiveView::MultiMixer
            ? ActiveView::SignalFlow
            : ActiveView::MultiMixer);
    };
    arpViewBtn.onClick = [this] {
        setActiveView(activeView == ActiveView::ArpGrid
            ? ActiveView::SignalFlow
            : ActiveView::ArpGrid);
    };
    addAndMakeVisible(synthViewBtn);
    addAndMakeVisible(matrixViewBtn);
    addAndMakeVisible(presetViewBtn);
    addAndMakeVisible(multiViewBtn);
    addAndMakeVisible(arpViewBtn);

    multiMixerView.getAllPresets = [this] {
        Redtails::Synth::PresetManager::FilterQuery allQuery;
        return audioProcessor.getPresetManager().getFilteredPresets(allQuery);
    };
    multiMixerView.onPartPatchSelected = [this](int partIdx, const juce::String& presetId) {
        if (audioProcessor.loadPresetForPart(partIdx, presetId)) {
            if (partIdx == audioProcessor.getMultiEngine().getActiveEditPart()) {
                refreshPresetMenu();
                refreshWaveformMenu();
                presetBrowser.refreshAll();
                const int bankIdx = static_cast<int>(audioProcessor.apvts.getRawParameterValue("osc1Bank")->load());
                syncThemeToSelectedBank(bankIdx);
            }
            multiMixerView.refreshFromEngine();
        }
    };
    multiMixerView.onOpenPresetBrowserForPart = [this](int partIdx) {
        audioProcessor.selectActiveEditPart(partIdx);
        refreshPresetMenu();
        refreshWaveformMenu();
        presetBrowser.refreshAll();
        setActiveView(ActiveView::PresetBrowser);
    };
    multiMixerView.getMultiName = [this] {
        return audioProcessor.getActiveMultiName();
    };
    multiMixerView.onLoadMultiClicked = [this] { openLoadMultiChooser(); };
    multiMixerView.onSaveMultiClicked = [this] { openSaveMultiChooser(); };

    addChildComponent(multiMixerView);
    addChildComponent(arpGridView);

    presetBrowser.onPresetChanged = [this](const juce::String& statusMsg) {
        refreshPresetMenu();
        refreshWaveformMenu();
        const int bankIdx = static_cast<int>(audioProcessor.apvts.getRawParameterValue("osc1Bank")->load());
        syncThemeToSelectedBank(bankIdx);
        wave3DScope.setStatusBanner(statusMsg);
    };
    addChildComponent(presetBrowser);

    // Bank-Aware Preset & External Patch Translator Browser
    prevPresetBtn.onClick = [this] {
        if (audioProcessor.stepActivePreset(-1, presetBrowser.getActiveFilter())) {
            refreshPresetMenu();
            refreshWaveformMenu();
            presetBrowser.refreshAll();
            wave3DScope.setStatusBanner("PRESET: " + audioProcessor.getActivePresetName()
                                        + " [" + audioProcessor.getActiveBankName() + "]");
        }
    };
    nextPresetBtn.onClick = [this] {
        if (audioProcessor.stepActivePreset(+1, presetBrowser.getActiveFilter())) {
            refreshPresetMenu();
            refreshWaveformMenu();
            presetBrowser.refreshAll();
            wave3DScope.setStatusBanner("PRESET: " + audioProcessor.getActivePresetName()
                                        + " [" + audioProcessor.getActiveBankName() + "]");
        }
    };
    addAndMakeVisible(prevPresetBtn);
    addAndMakeVisible(nextPresetBtn);

    presetBox.onChange = [this] {
        const int selIdx = presetBox.getSelectedId() - 1;
        if (selIdx >= 0 && selIdx < static_cast<int>(topBarPresets.size())) {
            if (audioProcessor.loadPresetById(topBarPresets[static_cast<size_t>(selIdx)].id)) {
                refreshWaveformMenu();
                presetBrowser.refreshAll();
                wave3DScope.setStatusBanner("PRESET: " + audioProcessor.getActivePresetName()
                                            + " [" + audioProcessor.getActiveBankName() + "]");
            }
        }
    };
    addAndMakeVisible(presetBox);
    refreshPresetMenu();

    importPatchBtn.onClick = [this] { openImportPatchChooser(); };
    savePresetBtn.onClick  = [this] { openSavePresetChooser(); };
    batchPatchBtn.onClick  = [this] { openBatchConvertChooser(); };
    savePresetBtn.getProperties().set("secondaryAccent", true);
    addAndMakeVisible(importPatchBtn);
    addAndMakeVisible(savePresetBtn);
    addAndMakeVisible(batchPatchBtn);

    // 5-Theme Selector + Auto-Sync Toggle
    themeBox.addItemList({ "TI Polar", "Virus Indigo", "Solar Flare", "Acid Matrix", "Chroma Flow" }, 1);
    themeBox.onChange = [this] {
        const int idx = std::clamp(themeBox.getSelectedId() - 1, 0, 4);
        themeEngine.setTheme(static_cast<Redtails::UI::CyberThemeId>(idx));
        lookAndFeel.syncColours();
        syncHeaderLabelColours();
        repaint();
    };
    addAndMakeVisible(themeBox);
    themeAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, "uiTheme", themeBox);

    themeLabel.setText("THEME", juce::dontSendNotification);
    themeLabel.setFont(juce::FontOptions(8.5f, juce::Font::bold));
    themeLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(themeLabel);

    autoThemeToggle.setButtonText("AUTO");
    autoThemeToggle.onClick = [this] {
        if (autoThemeToggle.getToggleState()) {
            const int bankIdx = static_cast<int>(audioProcessor.apvts.getRawParameterValue("osc1Bank")->load());
            syncThemeToSelectedBank(bankIdx);
        }
    };
    addAndMakeVisible(autoThemeToggle);
    autoThemeAtt = std::make_unique<ButtonAtt>(audioProcessor.apvts, "autoTheme", autoThemeToggle);

    // Dual Animate 1 & 2 Performance Macros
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
    // COLUMN 01: OSCILLATORS, UNISON, TI2 PARITY & POLY-MOD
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
            } else if (f.hasFileExtension("h16m")) {
                if (audioProcessor.loadMultiPerformanceFile(f)) {
                    refreshPresetMenu();
                    refreshWaveformMenu();
                    presetBrowser.refreshAll();
                    multiMixerView.refreshFromEngine();
                    arpGridView.refreshFromEngine();
                    const int bankIdx = static_cast<int>(audioProcessor.apvts.getRawParameterValue("osc1Bank")->load());
                    syncThemeToSelectedBank(bankIdx);
                    wave3DScope.setStatusBanner("LOADED MULTI: " + audioProcessor.getActiveMultiName());
                } else {
                    wave3DScope.setStatusBanner("ERROR: Failed to load " + f.getFileName());
                }
                break;
            } else if (f.hasFileExtension("h16;h2p;syx;mid;midi")) {
                const auto res = audioProcessor.importExternalPatchFile(f);
                wave3DScope.setStatusBanner(res.message);
                if (res.success) {
                    presetBox.setText(audioProcessor.getActivePresetName(), juce::dontSendNotification);
                    refreshWaveformMenu();
                }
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
    bankBox.onChange = [this] {
        refreshWaveformMenu();
        const int bankIdx = std::clamp(bankBox.getSelectedId() - 1, 0, 5);
        syncThemeToSelectedBank(bankIdx);
    };

    const juce::StringArray defaultWaveItems {
        "Wave 1",  "Wave 2",  "Wave 3",  "Wave 4",
        "Wave 5",  "Wave 6",  "Wave 7",  "Wave 8",
        "Wave 9",  "Wave 10", "Wave 11", "Wave 12",
        "Wave 13", "Wave 14", "Wave 15", "Wave 16"
    };

    setupCombo(waveBox,     waveLabel,     "OSC 1 WAVE");
    waveBox.addItemList(defaultWaveItems, 1);

    setupCombo(osc2WaveBox, osc2WaveLabel, "OSC 2 WAVE");
    osc2WaveBox.addItemList(defaultWaveItems, 1);

    setupCombo(osc3WaveBox, osc3WaveLabel, "OSC 3 WAVE");
    osc3WaveBox.addItemList(defaultWaveItems, 1);

    setupCombo(unisonBox, unisonLabel, "UNISON");
    unisonBox.addItemList({ "1 Voice", "3 Voices", "5 Voices", "7 SuperSaw", "9 HyperSaw" }, 1);

    setupCombo(subShapeBox, subShapeLabel, "SUB SHAPE");
    subShapeBox.addItemList({ "Sine", "Triangle", "Pulse" }, 1);

    addAndMakeVisible(loadWavButton);
    loadWavButton.onClick = [this] { openWavFileChooser(); };

    bankAtt     = std::make_unique<ComboAtt>(audioProcessor.apvts, "osc1Bank",     bankBox);
    waveAtt     = std::make_unique<ComboAtt>(audioProcessor.apvts, "osc1Wave",     waveBox);
    osc2WaveAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, "osc2Wave",     osc2WaveBox);
    osc3WaveAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, "osc3Wave",     osc3WaveBox);
    unisonAtt   = std::make_unique<ComboAtt>(audioProcessor.apvts, "unisonVoices", unisonBox);
    subShapeAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, "subShape",     subShapeBox);

    configureKnob(wavePosSlider,      wavePosLabel,      "WAVE POS",      false);
    configureKnob(unisonDetuneSlider, unisonDetuneLabel, "DETUNE",        false);
    configureKnob(unisonSpreadSlider, unisonSpreadLabel, "UNISON SPREAD", false);
    configureKnob(unisonMixSlider,    unisonMixLabel,    "UNISON MIX",    false);

    configureKnob(osc2MixSlider,      osc2MixLabel,      "OSC 2 MIX",     false);
    configureKnob(osc2SemiSlider,     osc2SemiLabel,     "OSC 2 SEMI",    false);
    configureKnob(osc2FineSlider,     osc2FineLabel,     "OSC 2 FINE",    false);

    configureKnob(osc3MixSlider,      osc3MixLabel,      "OSC 3 MIX",     false);
    configureKnob(osc3SemiSlider,     osc3SemiLabel,     "OSC 3 SEMI",    false);
    configureKnob(osc3FineSlider,     osc3FineLabel,     "OSC 3 FINE",    false);

    configureKnob(subMixSlider,       subMixLabel,       "SUB LEVEL",     false);
    configureKnob(noiseLevelSlider,   noiseLevelLabel,   "NOISE LEVEL",   false);
    configureKnob(noiseColorSlider,   noiseColorLabel,   "NOISE COLOR",   false);
    configureKnob(ringModSlider,      ringModLabel,      "RING MOD",      true);

    configureKnob(xmodOsc3PitchSlider, xmodOsc3PitchLabel, "OSC3->1 FM",   true);
    configureKnob(xmodOsc3WaveSlider,  xmodOsc3WaveLabel,  "OSC3->WAVE",   true);
    configureKnob(xmodOsc3FiltSlider,  xmodOsc3FiltLabel,  "OSC3->F1",     true);
    configureKnob(xmodEnv2PitchSlider, xmodEnv2PitchLabel, "ENV2->1 PT",   true);

    wavePosAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "wavePos",       wavePosSlider);
    unisonDetuneAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "unisonDetune",  unisonDetuneSlider);
    unisonSpreadAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "unisonSpread",  unisonSpreadSlider);
    unisonMixAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "unisonMix",     unisonMixSlider);

    osc2MixAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc2Mix",       osc2MixSlider);
    osc2SemiAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc2Semi",      osc2SemiSlider);
    osc2FineAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc2Fine",      osc2FineSlider);

    osc3MixAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc3Mix",       osc3MixSlider);
    osc3SemiAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc3Semi",      osc3SemiSlider);
    osc3FineAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc3Fine",      osc3FineSlider);

    subMixAtt       = std::make_unique<SliderAtt>(audioProcessor.apvts, "subMix",        subMixSlider);
    noiseLevelAtt   = std::make_unique<SliderAtt>(audioProcessor.apvts, "noiseLevel",    noiseLevelSlider);
    noiseColorAtt   = std::make_unique<SliderAtt>(audioProcessor.apvts, "noiseColor",    noiseColorSlider);
    ringModAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "ringModMix",    ringModSlider);

    xmodOsc3PitchAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "xmodOsc3Pitch", xmodOsc3PitchSlider);
    xmodOsc3WaveAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, "xmodOsc3Wave",  xmodOsc3WaveSlider);
    xmodOsc3FiltAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, "xmodOsc3Filt",  xmodOsc3FiltSlider);
    xmodEnv2PitchAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "xmodEnv2Pitch", xmodEnv2PitchSlider);

    // Phase 4 TI2 Oscillator & HyperSaw Controls
    setupCombo(osc3ModeBox, osc3ModeLabel, "TI2 O3 MODE");
    osc3ModeBox.addItemList({ "Off", "Slave", "Saw", "Pulse", "Triangle", "Sine" }, 1);
    osc3ModeAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, PID::osc3Mode, osc3ModeBox);

    setupCombo(oscFmModeBox, oscFmModeLabel, "FM MODE");
    oscFmModeBox.addItemList({ "Pos-Tri", "Wave", "Noise", "In L/R" }, 1);
    oscFmModeAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, PID::oscFmMode, oscFmModeBox);

    configureKnob(oscBalanceSlider,   oscBalanceLabel,   "OSC1/2 BAL", false);
    configureKnob(oscFmAmtSlider,     oscFmAmtLabel,     "FM AMT",     true);
    configureKnob(oscPhaseInitSlider, oscPhaseInitLabel, "PHASE INIT", false);
    configureKnob(oscPunchSlider,     oscPunchLabel,     "PUNCH",      true);
    configureKnob(wtInterpSlider,     wtInterpLabel,     "WT INTERP",  false);
    configureKnob(wtFormantSlider,    wtFormantLabel,    "FORMANT",    false);

    oscBalanceAtt   = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::oscBalance,      oscBalanceSlider);
    oscFmAmtAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::oscFmAmount,     oscFmAmtSlider);
    oscPhaseInitAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::oscPhaseInit,    oscPhaseInitSlider);
    oscPunchAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::oscPunch,        oscPunchSlider);
    wtInterpAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::wtInterpolation, wtInterpSlider);
    wtFormantAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::wtFormantShift,  wtFormantSlider);

    addAndMakeVisible(hypersawEnableToggle);
    hypersawEnableAtt = std::make_unique<ButtonAtt>(audioProcessor.apvts, PID::hypersawEnable, hypersawEnableToggle);

    configureKnob(hypersawDensitySlider, hypersawDensityLabel, "HS DENS", true);
    configureKnob(hypersawDetuneSlider,  hypersawDetuneLabel,  "HS DET",  true);
    configureKnob(hypersawSubMixSlider,  hypersawSubMixLabel,  "HS SUB",  true);
    configureKnob(hypersawSyncSlider,    hypersawSyncLabel,    "HS SYNC", true);

    hypersawDensityAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::hypersawDensity, hypersawDensitySlider);
    hypersawDetuneAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::hypersawDetune,  hypersawDetuneSlider);
    hypersawSubMixAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::hypersawSubMix,  hypersawSubMixSlider);
    hypersawSyncAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::hypersawSync,    hypersawSyncSlider);

    // Phase 5 TI2 Osc 1 & Voice Controls
    setupCombo(monoModeBox, monoModeLabel, "KEY MODE");
    monoModeBox.addItemList({ "Poly", "Mono 1", "Mono 2", "Mono 3", "Mono 4" }, 1);
    monoModeAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, PID::monoMode, monoModeBox);

    addAndMakeVisible(oscSyncToggle);
    oscSyncAtt = std::make_unique<ButtonAtt>(audioProcessor.apvts, PID::oscSync, oscSyncToggle);

    configureKnob(osc1SemiSlider,      osc1SemiLabel,      "OSC 1 SEMI", false);
    configureKnob(osc1FineSlider,      osc1FineLabel,      "OSC 1 FINE", false);
    configureKnob(portamentoSlider,    portamentoLabel,    "GLIDE",      true);
    configureKnob(pitchBendUpSlider,   pitchBendUpLabel,   "PB UP",      false);
    configureKnob(pitchBendDownSlider, pitchBendDownLabel, "PB DN",      false);

    osc1SemiAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::osc1Semi,       osc1SemiSlider);
    osc1FineAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::osc1Fine,       osc1FineSlider);
    portamentoAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::portamentoTime, portamentoSlider);
    pitchBendUpAtt   = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::pitchBendUp,    pitchBendUpSlider);
    pitchBendDownAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::pitchBendDown,  pitchBendDownSlider);

    // =====================================================================
    // COLUMN 02: DUAL ZDF FILTERS + ANALOG CASCADE + LO-FI SATURATION
    // =====================================================================
    addAndMakeVisible(dualFilterScope);

    auto setFilterRouting = [this](int routeIdx) {
        if (auto* routeParam = audioProcessor.apvts.getParameter("filterRouting"))
            setParameterWithGesture(routeParam,
                                    routeParam->convertTo0to1(static_cast<float>(routeIdx)));
    };
    routeSerialBtn.onClick   = [setFilterRouting] { setFilterRouting(0); };
    routeParallelBtn.onClick = [setFilterRouting] { setFilterRouting(1); };
    routeSplitBtn.onClick    = [setFilterRouting] { setFilterRouting(2); };
    routeParallelBtn.getProperties().set("secondaryAccent", true);
    addAndMakeVisible(routeSerialBtn);
    addAndMakeVisible(routeParallelBtn);
    addAndMakeVisible(routeSplitBtn);

    setupCombo(f1ModelBox, f1ModelLabel, "F1 MODEL");
    setupCombo(f2ModeBox, f2ModeLabel, "F2 MODE");

    const int initBankIdx = std::clamp(static_cast<int>(audioProcessor.apvts.getRawParameterValue("osc1Bank")->load()), 0, 5);
    populateFilterMenusForBank(initBankIdx);

    const auto prevBankOnChange = bankBox.onChange;
    bankBox.onChange = [this, prevBankOnChange] {
        if (prevBankOnChange)
            prevBankOnChange();
        const int bankIdx = std::clamp(bankBox.getSelectedId() - 1, 0, 5);
        populateFilterMenusForBank(bankIdx);
    };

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

    // Phase 4 Analog Cascade & Lo-Fi Saturation Controls
    setupCombo(fltCascadeModeBox, fltCascadeModeLabel, "CASCADE");
    fltCascadeModeBox.addItemList({ "Off", "1-Pole", "2-Pole", "3-Pole", "4-Pole" }, 1);
    fltCascadeModeAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, PID::fltCascadeMode, fltCascadeModeBox);

    setupCombo(satLoFiModeBox, satLoFiModeLabel, "LO-FI SAT");
    satLoFiModeBox.addItemList({ "Off", "Bit Reducer", "Rate Reducer", "Rectifier", "WaveShaper", "LP Sat", "HP Sat" }, 1);
    satLoFiModeAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, PID::satLoFiMode, satLoFiModeBox);

    configureKnob(fltCascadeOverloadSlider, fltCascadeOverloadLabel, "OVERLOAD", false);
    configureKnob(fltKeyBaseSlider,         fltKeyBaseLabel,         "KEY BASE", false);
    configureKnob(satLoFiAmtSlider,         satLoFiAmtLabel,         "SAT AMT",  true);

    fltCascadeOverloadAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::fltCascadeOverload, fltCascadeOverloadSlider);
    fltKeyBaseAtt         = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::fltKeyBaseNote,     fltKeyBaseSlider);
    satLoFiAmtAtt         = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::satLoFiAmount,      satLoFiAmtSlider);

    // =====================================================================
    // COLUMN 03: 5-STAGE ADSTR ENVELOPES & EXTENDED TI2 LFOs
    // =====================================================================
    addAndMakeVisible(envLfoScope);
    addAndMakeVisible(singleLfoScope);

    static constexpr const char* kEnvIds[16] = {
        "env1A", "env1D", "env1S", "env1R",
        "env2A", "env2D", "env2S", "env2R",
        "env3A", "env3D", "env3S", "env3R",
        "env4A", "env4D", "env4S", "env4R"
    };
    static constexpr const char* kEnvShortNames[4] = { "ATTACK", "DECAY", "SUSTAIN", "RELEASE" };
    for (int i = 0; i < 16; ++i) {
        const auto idx = static_cast<size_t>(i);
        const bool isSecondary = (i >= 4 && i < 8);
        const bool isTertiary  = (i >= 8);
        configureKnob(envSliders[idx], envLabels[idx], kEnvShortNames[i % 4], isSecondary);
        if (isTertiary)
            envSliders[idx].getProperties().set("tertiaryAccent", true);
        envAtts[idx] = std::make_unique<SliderAtt>(audioProcessor.apvts, kEnvIds[i], envSliders[idx]);
    }

    configureKnob(ampSustainSlopeSlider, ampSustainSlopeLabel, "SLOPE", false);
    configureKnob(fltSustainSlopeSlider, fltSustainSlopeLabel, "SLOPE", true);
    ampSustainSlopeAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::ampSustainSlope, ampSustainSlopeSlider);
    fltSustainSlopeAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::fltSustainSlope, fltSustainSlopeSlider);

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

    // Phase 4 Extended TI2 LFO 1 & LFO 2 Controls
    const juce::StringArray ti2LfoModes { "Mode: Poly", "Mode: Mono", "Mode: Env" };
    for (int i = 0; i < 2; ++i) {
        const auto idx = static_cast<size_t>(i);
        lfoTi2ModeBoxes[idx].addItemList(ti2LfoModes, 1);
        addAndMakeVisible(lfoTi2ModeBoxes[idx]);


        configureKnob(lfoContourSliders[idx],   lfoContourLabels[idx],   "CONTOUR", i == 1);
        configureKnob(lfoKeyfollowSliders[idx], lfoKeyfollowLabels[idx], "KEYTRK",  i == 1);

        lfoTi2ModeAtts[idx]   = std::make_unique<ComboAtt> (audioProcessor.apvts, (i == 0) ? PID::lfo1Mode      : PID::lfo2Mode,      lfoTi2ModeBoxes[idx]);
        lfoContourAtts[idx]   = std::make_unique<SliderAtt>(audioProcessor.apvts, (i == 0) ? PID::lfo1Contour   : PID::lfo2Contour,   lfoContourSliders[idx]);
        lfoKeyfollowAtts[idx] = std::make_unique<SliderAtt>(audioProcessor.apvts, (i == 0) ? PID::lfo1Keyfollow : PID::lfo2Keyfollow, lfoKeyfollowSliders[idx]);
    }

    // =====================================================================
    // COLUMN 04: TABBED FX RACK, TAPE DELAY 200%, MASTER DYNAMICS & QUANTIZE
    // =====================================================================
    chorusTabBtn.onClick = [this] { setModFxTab(0); };
    phaserTabBtn.onClick = [this] { setModFxTab(1); };
    phaserTabBtn.getProperties().set("secondaryAccent", true);
    addAndMakeVisible(chorusTabBtn);
    addAndMakeVisible(phaserTabBtn);

    delayTabBtn.onClick  = [this] { setTimeFxTab(0); };
    reverbTabBtn.onClick = [this] { setTimeFxTab(1); };
    reverbTabBtn.getProperties().set("secondaryAccent", true);
    addAndMakeVisible(delayTabBtn);
    addAndMakeVisible(reverbTabBtn);

    distTabBtn.onClick = [this] { setToneFxTab(0); };
    eqTabBtn.onClick   = [this] { setToneFxTab(1); };
    eqTabBtn.getProperties().set("secondaryAccent", true);
    addAndMakeVisible(distTabBtn);
    addAndMakeVisible(eqTabBtn);

    driftTabBtn.onClick = [this] { setDynFxTab(0); };
    glueTabBtn.onClick  = [this] { setDynFxTab(1); };
    glueTabBtn.getProperties().set("secondaryAccent", true);
    addAndMakeVisible(driftTabBtn);
    addAndMakeVisible(glueTabBtn);

    // Card 1: Chorus & Phaser
    configureKnob(chorusMixSlider,   chorusMixLabel,   "MIX",   false);
    configureKnob(chorusRateSlider,  chorusRateLabel,  "RATE",  false);
    configureKnob(chorusDepthSlider, chorusDepthLabel, "DEPTH", false);

    configureKnob(phaserMixSlider,      phaserMixLabel,      "MIX",      true);
    configureKnob(phaserRateSlider,     phaserRateLabel,     "RATE",     true);
    configureKnob(phaserDepthSlider,    phaserDepthLabel,    "SWEEP",    true);
    configureKnob(phaserFeedbackSlider, phaserFeedbackLabel, "FEEDBACK", true);

    // Card 2: Tape Delay (with 200% Self-Oscillation) & Reverb
    delayTapeModeBox.addItemList({ "Classic", "Tape Clocked", "Tape Free", "Tape Doppler" }, 1);
    addAndMakeVisible(delayTapeModeBox);
    delayTapeModeAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, PID::delayTapeMode, delayTapeModeBox);
    delayClockDivBox.addItemList({ "Off", "1/16", "1/8", "1/4", "1/2", "3/16", "3/8", "1/8T", "1/4T" }, 1);
    addAndMakeVisible(delayClockDivBox);
    delayClockDivAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, PID::delayClockDiv, delayClockDivBox);

    configureKnob(delayMixSlider,         delayMixLabel,         "MIX",       false);
    configureKnob(delayTimeSlider,        delayTimeLabel,        "TIME",      false);
    configureKnob(delayFeedbackSlider,    delayFeedbackLabel,    "FEEDBACK",  false);
    configureKnob(delayTapeFdbk200Slider, delayTapeFdbk200Label, "TAPE 200%", true);

    configureKnob(reverbMixSlider,   reverbMixLabel,   "MIX",     true);
    configureKnob(reverbDecaySlider, reverbDecayLabel, "DECAY",   true);
    configureKnob(reverbSizeSlider,  reverbSizeLabel,  "SIZE",    true);
    configureKnob(reverbDampSlider,  reverbDampLabel,  "DAMPING", true);

    // Card 3: Virus Distortion / Analog Boost & 3-Band Parametric EQ
    distTypeBox.addItemList({ "Off", "Light", "Soft", "Middle", "Hard", "Digital", "Shaper", "Rectifier", "BitReducer", "RateReducer" }, 1);
    addAndMakeVisible(distTypeBox);
    distTypeAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, PID::distortionType, distTypeBox);

    configureKnob(distIntensitySlider,   distIntensityLabel,   "DIST AMT",   true);
    configureKnob(analogBoostSlider,     analogBoostLabel,     "ANLG BST",   true);
    configureKnob(analogBoostTuneSlider, analogBoostTuneLabel, "BST TUNE",   true);
    distIntensityAtt   = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::distortionIntensity, distIntensitySlider);
    analogBoostAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::analogBoost,         analogBoostSlider);
    analogBoostTuneAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::analogBoostTune,     analogBoostTuneSlider);

    configureKnob(eqLowGainSlider,  eqLowGainLabel,  "LOW dB",  false);
    configureKnob(eqMidGainSlider,  eqMidGainLabel,  "MID dB",  false);
    configureKnob(eqHighGainSlider, eqHighGainLabel, "HIGH dB", false);
    configureKnob(eqLowFreqSlider,  eqLowFreqLabel,  "LOW FRQ", true);
    configureKnob(eqMidFreqSlider,  eqMidFreqLabel,  "MID FRQ", true);
    configureKnob(eqMidQSlider,     eqMidQLabel,     "MID Q",   true);
    configureKnob(eqHighFreqSlider, eqHighFreqLabel, "HI FRQ",  true);
    eqLowGainAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::eqLowGain,  eqLowGainSlider);
    eqMidGainAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::eqMidGain,  eqMidGainSlider);
    eqHighGainAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::eqHighGain, eqHighGainSlider);
    eqLowFreqAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::eqLowFreq,  eqLowFreqSlider);
    eqMidFreqAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::eqMidFreq,  eqMidFreqSlider);
    eqMidQAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::eqMidQ,     eqMidQSlider);
    eqHighFreqAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::eqHighFreq, eqHighFreqSlider);

    // Card 4: Analog Drift & Mastering Glue / Limiter
    configureKnob(vintageSlider, vintageLabel, "VINTAGE DRIFT", false);
    configureKnob(spreadSlider,  spreadLabel,  "VOICE SPREAD",  false);

    configureKnob(glueThreshSlider,     glueThreshLabel,     "GLUE THR", true);
    configureKnob(glueRatioSlider,      glueRatioLabel,      "RATIO",    true);
    configureKnob(glueMakeupSlider,     glueMakeupLabel,     "MAKEUP",   true);
    configureKnob(limiterCeilingSlider, limiterCeilingLabel, "CEILING",  true);

    // Card 4: Knob Quantize, Master Gain & Gain Reduction Readout
    setupCombo(knobQuantizeBox, knobQuantizeLabel, "QUANTIZE");
    knobQuantizeBox.addItemList({ "Off", "1/4", "1/8", "1/16", "1/32" }, 1);
    knobQuantizeAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, PID::knobQuantizeMode, knobQuantizeBox);
    knobQuantizeParam = audioProcessor.apvts.getRawParameterValue(PID::knobQuantizeMode);

    configureKnob(masterGainSlider, masterGainLabel, "MASTER GAIN", false);

    grReadoutLabel.setText("GR: 0.0 dB", juce::dontSendNotification);
    grReadoutLabel.setFont(juce::FontOptions(9.5f, juce::Font::bold));
    grReadoutLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(grReadoutLabel);

    chorusMixAtt         = std::make_unique<SliderAtt>(audioProcessor.apvts, "chorusMix",          chorusMixSlider);
    chorusRateAtt        = std::make_unique<SliderAtt>(audioProcessor.apvts, "chorusRate",         chorusRateSlider);
    chorusDepthAtt       = std::make_unique<SliderAtt>(audioProcessor.apvts, "chorusDepth",        chorusDepthSlider);

    phaserMixAtt         = std::make_unique<SliderAtt>(audioProcessor.apvts, "phaserMix",          phaserMixSlider);
    phaserRateAtt        = std::make_unique<SliderAtt>(audioProcessor.apvts, "phaserRate",         phaserRateSlider);
    phaserDepthAtt       = std::make_unique<SliderAtt>(audioProcessor.apvts, "phaserDepth",        phaserDepthSlider);
    phaserFeedbackAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "phaserFeedback",     phaserFeedbackSlider);

    delayMixAtt          = std::make_unique<SliderAtt>(audioProcessor.apvts, "delayMix",           delayMixSlider);
    delayTimeAtt         = std::make_unique<SliderAtt>(audioProcessor.apvts, "delayTime",          delayTimeSlider);
    delayFeedbackAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "delayFeedback",      delayFeedbackSlider);
    delayTapeFdbk200Att  = std::make_unique<SliderAtt>(audioProcessor.apvts, PID::delayFeedback200, delayTapeFdbk200Slider);

    reverbMixAtt         = std::make_unique<SliderAtt>(audioProcessor.apvts, "reverbMix",          reverbMixSlider);
    reverbDecayAtt       = std::make_unique<SliderAtt>(audioProcessor.apvts, "reverbDecay",        reverbDecaySlider);
    reverbSizeAtt        = std::make_unique<SliderAtt>(audioProcessor.apvts, "reverbSize",         reverbSizeSlider);
    reverbDampAtt        = std::make_unique<SliderAtt>(audioProcessor.apvts, "reverbDamp",         reverbDampSlider);

    vintageAtt           = std::make_unique<SliderAtt>(audioProcessor.apvts, "vintageDrift",       vintageSlider);
    spreadAtt            = std::make_unique<SliderAtt>(audioProcessor.apvts, "voiceSpread",        spreadSlider);

    glueThreshAtt        = std::make_unique<SliderAtt>(audioProcessor.apvts, "glueThresh",         glueThreshSlider);
    glueRatioAtt         = std::make_unique<SliderAtt>(audioProcessor.apvts, "glueRatio",          glueRatioSlider);
    glueMakeupAtt        = std::make_unique<SliderAtt>(audioProcessor.apvts, "glueMakeup",         glueMakeupSlider);
    limiterCeilingAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "limiterCeiling",     limiterCeilingSlider);

    masterGainAtt        = std::make_unique<SliderAtt>(audioProcessor.apvts, "masterGain",         masterGainSlider);

    addAndMakeVisible(stereoMeter);

    // =====================================================================
    // MODULATION MATRIX OVERLAY (32 SLOTS — 23 DESTINATIONS)
    // =====================================================================
    const juce::StringArray modSrcNames {
        "Off", "Env 1 (Amp)", "Env 2 (Filter)", "Env 3 (Mod)",
        "LFO 1", "LFO 2", "LFO 3",
        "Velocity", "Mod Wheel", "Aftertouch", "Key Track",
        "Animate 1", "Animate 2", "Env 4 (Mod)"
    };
    const juce::StringArray modDstNames {
        "Off",
        "Osc 1 Pitch", "Osc 1 Wave Pos", "Osc 2 Pitch", "Osc 3 Pitch",
        "Unison Detune", "Osc 2 Mix", "Osc 3 Mix", "Sub Mix",
        "Filter 1 Cutoff", "Filter 1 Res", "Filter 1 Drive", "SEM Morph",
        "Filter 2 Cutoff", "Filter 2 Res", "Voice Spread",
        "LFO 1 Rate", "LFO 2 Rate", "Chorus Mix", "Delay Mix",
        "Phaser Mix", "Reverb Mix", "Master Gain"
    };

    for (int s = 0; s < 32; ++s) {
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
        modAmtSliders[idx].setTextBoxStyle(juce::Slider::TextBoxRight, false, 44, 16);
        addAndMakeVisible(modAmtSliders[idx]);

        modSrcAtts[idx] = std::make_unique<ComboAtt> (audioProcessor.apvts, prefix + "Src", modSrcBoxes[idx]);
        modDstAtts[idx] = std::make_unique<ComboAtt> (audioProcessor.apvts, prefix + "Dst", modDstBoxes[idx]);
        modAmtAtts[idx] = std::make_unique<SliderAtt>(audioProcessor.apvts, prefix + "Amt", modAmtSliders[idx]);
    }

    // Sync initial theme from APVTS
    const int initTheme = static_cast<int>(audioProcessor.apvts.getRawParameterValue("uiTheme")->load());
    themeEngine.setTheme(static_cast<Redtails::UI::CyberThemeId>(std::clamp(initTheme, 0, 4)));
    lookAndFeel.syncColours();
    syncHeaderLabelColours();

    refreshWaveformMenu();
    setSelectedLfoTab(0);
    setModFxTab(0);
    setTimeFxTab(0);
    setToneFxTab(0);
    setDynFxTab(0);
    setActiveView(ActiveView::SignalFlow);

    // Horizontally expanded chassis while preserving crisp original label font sizes
    setSize(1540, 830);
    startTimerHz(30);
}

HyperION16AudioProcessorEditor::~HyperION16AudioProcessorEditor() {
    stopTimer();
    setLookAndFeel(nullptr);
}

void HyperION16AudioProcessorEditor::syncHeaderLabelColours() {
    const auto pal = themeEngine.getCurrentPalette();
    themeLabel.setColour(juce::Label::textColourId, pal.accentPrimary);
    animate1Label.setColour(juce::Label::textColourId, pal.accentPrimary);
    animate2Label.setColour(juce::Label::textColourId, pal.accentSecondary);
    presetBrowser.applyThemeColours();
}

void HyperION16AudioProcessorEditor::populateFilterMenusForBank(int bankIdx) {
    const int clampedBank = std::clamp(bankIdx, 0, 5);
    const auto prevF1ParamIdx = static_cast<int>(audioProcessor.apvts.getRawParameterValue("filter1Model")->load());
    const auto prevF2ParamIdx = static_cast<int>(audioProcessor.apvts.getRawParameterValue("filter2Mode")->load());

    f1ModelAtt.reset();
    f2ModeAtt.reset();

    f1ModelBox.clear(juce::dontSendNotification);
    const auto f1Choices = Redtails::Synth::getFilter1ChoicesPrioritizedForBank(clampedBank);
    int f1SelectedItemId = 1;
    for (size_t i = 0; i < f1Choices.size(); ++i) {
        const int itemId = static_cast<int>(i) + 1;
        f1ModelBox.addItem(f1Choices[i].label, itemId);
        if (f1Choices[i].canonicalIndex == prevF1ParamIdx)
            f1SelectedItemId = itemId;
    }
    f1ModelBox.setSelectedId(f1SelectedItemId, juce::dontSendNotification);
    f1ModelBox.onChange = [this, f1Choices] {
        const int sel = f1ModelBox.getSelectedId() - 1;
        if (sel >= 0 && sel < static_cast<int>(f1Choices.size())) {
            if (auto* param = audioProcessor.apvts.getParameter("filter1Model")) {
                const int targetIdx = f1Choices[static_cast<size_t>(sel)].canonicalIndex;
                lastFilter1Model = targetIdx;
                setParameterWithGesture(param, param->convertTo0to1(static_cast<float>(targetIdx)));
            }
        }
    };

    f2ModeBox.clear(juce::dontSendNotification);
    const auto f2Choices = Redtails::Synth::getFilter2ChoicesPrioritizedForBank(clampedBank);
    int f2SelectedItemId = 1;
    for (size_t i = 0; i < f2Choices.size(); ++i) {
        const int itemId = static_cast<int>(i) + 1;
        f2ModeBox.addItem(f2Choices[i].label, itemId);
        if (f2Choices[i].canonicalIndex == prevF2ParamIdx)
            f2SelectedItemId = itemId;
    }
    f2ModeBox.setSelectedId(f2SelectedItemId, juce::dontSendNotification);
    f2ModeBox.onChange = [this, f2Choices] {
        const int sel = f2ModeBox.getSelectedId() - 1;
        if (sel >= 0 && sel < static_cast<int>(f2Choices.size())) {
            if (auto* param = audioProcessor.apvts.getParameter("filter2Mode")) {
                const int targetIdx = f2Choices[static_cast<size_t>(sel)].canonicalIndex;
                lastFilter2Mode = targetIdx;
                setParameterWithGesture(param, param->convertTo0to1(static_cast<float>(targetIdx)));
            }
        }
    };

    lastOsc1Bank     = clampedBank;
    lastFilter1Model = prevF1ParamIdx;
    lastFilter2Mode  = prevF2ParamIdx;
}

void HyperION16AudioProcessorEditor::syncFilterMenusFromAPVTS() {
    const int bankIdx = std::clamp(static_cast<int>(audioProcessor.apvts.getRawParameterValue("osc1Bank")->load()), 0, 5);
    const int f1Idx   = static_cast<int>(audioProcessor.apvts.getRawParameterValue("filter1Model")->load());
    const int f2Idx   = static_cast<int>(audioProcessor.apvts.getRawParameterValue("filter2Mode")->load());

    if (bankIdx != lastOsc1Bank) {
        populateFilterMenusForBank(bankIdx);
        return;
    }

    if (f1Idx != lastFilter1Model) {
        lastFilter1Model = f1Idx;
        const auto f1Choices = Redtails::Synth::getFilter1ChoicesPrioritizedForBank(bankIdx);
        for (size_t i = 0; i < f1Choices.size(); ++i) {
            if (f1Choices[i].canonicalIndex == f1Idx) {
                f1ModelBox.setSelectedId(static_cast<int>(i) + 1, juce::dontSendNotification);
                break;
            }
        }
    }

    if (f2Idx != lastFilter2Mode) {
        lastFilter2Mode = f2Idx;
        const auto f2Choices = Redtails::Synth::getFilter2ChoicesPrioritizedForBank(bankIdx);
        for (size_t i = 0; i < f2Choices.size(); ++i) {
            if (f2Choices[i].canonicalIndex == f2Idx) {
                f2ModeBox.setSelectedId(static_cast<int>(i) + 1, juce::dontSendNotification);
                break;
            }
        }
    }
}

void HyperION16AudioProcessorEditor::timerCallback() {
    const bool isChromaFlow = (themeEngine.getThemeId() == Redtails::UI::CyberThemeId::ChromaFlow);
    if (isChromaFlow) {
        themeEngine.advance(1.0 / 30.0);
        lookAndFeel.syncColours();
        syncHeaderLabelColours();
    }

    const auto activeName = audioProcessor.getActivePresetName();
    if (activeName.isNotEmpty() && presetBox.getText() != activeName) {
        refreshPresetMenu();
    }

    const int routing = static_cast<int>(audioProcessor.apvts.getRawParameterValue("filterRouting")->load());
    if (routing != lastFilterRouting) {
        lastFilterRouting = routing;
        routeSerialBtn.setToggleState(routing == 0, juce::dontSendNotification);
        routeParallelBtn.setToggleState(routing == 1, juce::dontSendNotification);
        routeSplitBtn.setToggleState(routing == 2, juce::dontSendNotification);
    }

    syncFilterMenusFromAPVTS();

    const float peakL = audioProcessor.getOutputPeakLeft();
    const float peakR = audioProcessor.getOutputPeakRight();
    stereoMeter.setLevels(peakL, peakR);
    if (peakL > 1.0e-4f || peakR > 1.0e-4f)
        meterDecayTicks = 45;

    const float grDb = std::max(0.0f, audioProcessor.getGainReductionDb());
    const bool grChanged = (std::abs(grDb - lastGrDb) > 0.05f) || isChromaFlow;
    if (grChanged) {
        lastGrDb = grDb;
        const auto pal = themeEngine.getCurrentPalette();
        grReadoutLabel.setColour(juce::Label::textColourId, grDb > 0.25f ? pal.accentSecondary : pal.textMuted);
        grReadoutLabel.setText(grDb > 0.05f
            ? ("GR -" + juce::String(grDb, 1) + " dB")
            : "GR 0.0 dB",
            juce::dontSendNotification);
    }

    if (isChromaFlow) {
        repaint();
        return;
    }

    if (showingMatrixOverlay)
        return;

    if (meterDecayTicks > 0) {
        --meterDecayTicks;
        stereoMeter.repaint();
    }

    if (grChanged && !grBarBounds.isEmpty())
        repaint(grBarBounds);

    const float waveHash = audioProcessor.apvts.getRawParameterValue("osc1Bank")->load() * 13.0f
                         + audioProcessor.apvts.getRawParameterValue("osc1Wave")->load() * 31.0f
                         + audioProcessor.apvts.getRawParameterValue("osc2Wave")->load() * 43.0f
                         + audioProcessor.apvts.getRawParameterValue("osc3Wave")->load() * 61.0f
                         + audioProcessor.apvts.getRawParameterValue("wavePos")->load() * 101.0f
                         + audioProcessor.apvts.getRawParameterValue("unisonVoices")->load() * 7.0f;
    if (std::abs(waveHash - lastWaveHash) > 1.0e-4f) {
        lastWaveHash = waveHash;
        wave3DScope.repaint();
    }

    const float filterHash = audioProcessor.apvts.getRawParameterValue("filter1Model")->load() * 17.0f
                           + audioProcessor.apvts.getRawParameterValue("filter1Cutoff")->load() * 0.01f
                           + audioProcessor.apvts.getRawParameterValue("filter1Res")->load() * 53.0f
                           + audioProcessor.apvts.getRawParameterValue("semMorph")->load() * 71.0f
                           + audioProcessor.apvts.getRawParameterValue("filter2Mode")->load() * 23.0f
                           + audioProcessor.apvts.getRawParameterValue("filter2Cutoff")->load() * 0.013f
                           + audioProcessor.apvts.getRawParameterValue("filter2Res")->load() * 59.0f;
    if (std::abs(filterHash - lastFilterHash) > 1.0e-4f) {
        lastFilterHash = filterHash;
        dualFilterScope.repaint();
    }

    float envLfoHash = 0.0f;
    static constexpr const char* kEnvLfoKeys[21] = {
        "env1A", "env1D", "env1S", "env1R",
        "env2A", "env2D", "env2S", "env2R",
        "env3A", "env3D", "env3S", "env3R",
        "env4A", "env4D", "env4S", "env4R",
        "lfo1Wave", "lfo2Wave", "lfo3Wave",
        "lfo1_contour", "lfo2_contour"
    };
    for (int i = 0; i < 21; ++i)
        envLfoHash += audioProcessor.apvts.getRawParameterValue(kEnvLfoKeys[i])->load() * static_cast<float>(i + 3);
    if (std::abs(envLfoHash - lastEnvLfoHash) > 1.0e-4f) {
        lastEnvLfoHash = envLfoHash;
        envLfoScope.repaint();
        singleLfoScope.repaint();
    }
}

void HyperION16AudioProcessorEditor::refreshPresetMenu() {
    Redtails::Synth::PresetManager::FilterQuery q;
    q.bankFilter = audioProcessor.getActiveBankName();
    topBarPresets = audioProcessor.getPresetManager().getFilteredPresets(q);

    presetBox.clear(juce::dontSendNotification);
    const auto curId = audioProcessor.getActivePresetId();
    int matchId = 0;

    for (size_t i = 0; i < topBarPresets.size(); ++i) {
        presetBox.addItem(topBarPresets[i].name, static_cast<int>(i) + 1);
        if (topBarPresets[i].id == curId)
            matchId = static_cast<int>(i) + 1;
    }

    if (matchId > 0)
        presetBox.setSelectedId(matchId, juce::dontSendNotification);
    else
        presetBox.setText(audioProcessor.getActivePresetName(), juce::dontSendNotification);
}

void HyperION16AudioProcessorEditor::setActiveView(ActiveView newView) {
    activeView = newView;
    const bool showMain   = (activeView == ActiveView::SignalFlow);
    const bool showMatrix = (activeView == ActiveView::ModMatrix);
    const bool showPreset = (activeView == ActiveView::PresetBrowser);
    const bool showMulti  = (activeView == ActiveView::MultiMixer);
    const bool showArp    = (activeView == ActiveView::ArpGrid);

    showingMatrixOverlay = !showMain;

    synthViewBtn .setToggleState(showMain,   juce::dontSendNotification);
    matrixViewBtn.setToggleState(showMatrix, juce::dontSendNotification);
    presetViewBtn.setToggleState(showPreset, juce::dontSendNotification);
    multiViewBtn .setToggleState(showMulti,  juce::dontSendNotification);
    arpViewBtn   .setToggleState(showArp,    juce::dontSendNotification);

    presetBrowser.setVisible(showPreset);
    if (showPreset)
        presetBrowser.refreshAll();

    multiMixerView.setVisible(showMulti);
    if (showMulti)
        multiMixerView.refreshFromEngine();

    arpGridView.setVisible(showArp);
    if (showArp)
        arpGridView.refreshFromEngine();

    // Column 01
    wave3DScope.setVisible(showMain);
    bankBox.setVisible(showMain);        bankLabel.setVisible(showMain);
    waveBox.setVisible(showMain);        waveLabel.setVisible(showMain);
    osc2WaveBox.setVisible(showMain);    osc2WaveLabel.setVisible(showMain);
    osc3WaveBox.setVisible(showMain);    osc3WaveLabel.setVisible(showMain);
    unisonBox.setVisible(showMain);      unisonLabel.setVisible(showMain);
    subShapeBox.setVisible(showMain);    subShapeLabel.setVisible(showMain);
    loadWavButton.setVisible(showMain);

    wavePosSlider.setVisible(showMain);       wavePosLabel.setVisible(showMain);
    unisonDetuneSlider.setVisible(showMain);  unisonDetuneLabel.setVisible(showMain);
    unisonSpreadSlider.setVisible(showMain);  unisonSpreadLabel.setVisible(showMain);
    unisonMixSlider.setVisible(showMain);     unisonMixLabel.setVisible(showMain);
    osc2MixSlider.setVisible(showMain);       osc2MixLabel.setVisible(showMain);
    osc2SemiSlider.setVisible(showMain);      osc2SemiLabel.setVisible(showMain);
    osc2FineSlider.setVisible(showMain);      osc2FineLabel.setVisible(showMain);
    osc3MixSlider.setVisible(showMain);       osc3MixLabel.setVisible(showMain);
    osc3SemiSlider.setVisible(showMain);      osc3SemiLabel.setVisible(showMain);
    osc3FineSlider.setVisible(showMain);      osc3FineLabel.setVisible(showMain);
    subMixSlider.setVisible(showMain);        subMixLabel.setVisible(showMain);
    noiseLevelSlider.setVisible(showMain);    noiseLevelLabel.setVisible(showMain);
    noiseColorSlider.setVisible(showMain);    noiseColorLabel.setVisible(showMain);
    ringModSlider.setVisible(showMain);       ringModLabel.setVisible(showMain);
    xmodOsc3PitchSlider.setVisible(showMain); xmodOsc3PitchLabel.setVisible(showMain);
    xmodOsc3WaveSlider.setVisible(showMain);  xmodOsc3WaveLabel.setVisible(showMain);
    xmodOsc3FiltSlider.setVisible(showMain);  xmodOsc3FiltLabel.setVisible(showMain);
    xmodEnv2PitchSlider.setVisible(showMain); xmodEnv2PitchLabel.setVisible(showMain);

    osc3ModeBox.setVisible(showMain);           osc3ModeLabel.setVisible(showMain);
    oscFmModeBox.setVisible(showMain);          oscFmModeLabel.setVisible(showMain);
    oscBalanceSlider.setVisible(showMain);      oscBalanceLabel.setVisible(showMain);
    oscFmAmtSlider.setVisible(showMain);        oscFmAmtLabel.setVisible(showMain);
    oscPhaseInitSlider.setVisible(showMain);    oscPhaseInitLabel.setVisible(showMain);
    oscPunchSlider.setVisible(showMain);        oscPunchLabel.setVisible(showMain);
    wtInterpSlider.setVisible(showMain);        wtInterpLabel.setVisible(showMain);
    wtFormantSlider.setVisible(showMain);       wtFormantLabel.setVisible(showMain);
    hypersawEnableToggle.setVisible(showMain);
    hypersawDensitySlider.setVisible(showMain); hypersawDensityLabel.setVisible(showMain);
    hypersawDetuneSlider.setVisible(showMain);  hypersawDetuneLabel.setVisible(showMain);
    hypersawSubMixSlider.setVisible(showMain);  hypersawSubMixLabel.setVisible(showMain);
    hypersawSyncSlider.setVisible(showMain);    hypersawSyncLabel.setVisible(showMain);
    monoModeBox.setVisible(showMain);           monoModeLabel.setVisible(showMain);
    oscSyncToggle.setVisible(showMain);
    osc1SemiSlider.setVisible(showMain);        osc1SemiLabel.setVisible(showMain);
    osc1FineSlider.setVisible(showMain);        osc1FineLabel.setVisible(showMain);
    portamentoSlider.setVisible(showMain);      portamentoLabel.setVisible(showMain);
    pitchBendUpSlider.setVisible(showMain);     pitchBendUpLabel.setVisible(showMain);
    pitchBendDownSlider.setVisible(showMain);   pitchBendDownLabel.setVisible(showMain);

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

    fltCascadeModeBox.setVisible(showMain);        fltCascadeModeLabel.setVisible(showMain);
    satLoFiModeBox.setVisible(showMain);           satLoFiModeLabel.setVisible(showMain);
    fltCascadeOverloadSlider.setVisible(showMain); fltCascadeOverloadLabel.setVisible(showMain);
    fltKeyBaseSlider.setVisible(showMain);         fltKeyBaseLabel.setVisible(showMain);
    satLoFiAmtSlider.setVisible(showMain);         satLoFiAmtLabel.setVisible(showMain);

    // Column 03
    envLfoScope.setVisible(showMain);
    singleLfoScope.setVisible(showMain);
    for (size_t i = 0; i < 16; ++i) {
        envSliders[i].setVisible(showMain);
        envLabels[i].setVisible(showMain);
    }
    ampSustainSlopeSlider.setVisible(showMain); ampSustainSlopeLabel.setVisible(showMain);
    fltSustainSlopeSlider.setVisible(showMain); fltSustainSlopeLabel.setVisible(showMain);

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
    for (int i = 0; i < 2; ++i) {
        const auto idx = static_cast<size_t>(i);
        const bool isTi2LfoVis = showMain && (i == selectedLfoTab);
        lfoTi2ModeBoxes[idx].setVisible(isTi2LfoVis);
        lfoContourSliders[idx].setVisible(isTi2LfoVis);
        lfoContourLabels[idx].setVisible(isTi2LfoVis);
        lfoKeyfollowSliders[idx].setVisible(isTi2LfoVis);
        lfoKeyfollowLabels[idx].setVisible(isTi2LfoVis);
    }

    // Column 04 (Tabbed Sub-Cards & Master Output)
    chorusTabBtn.setVisible(showMain);
    phaserTabBtn.setVisible(showMain);
    delayTabBtn.setVisible(showMain);
    reverbTabBtn.setVisible(showMain);
    distTabBtn.setVisible(showMain);
    eqTabBtn.setVisible(showMain);
    driftTabBtn.setVisible(showMain);
    glueTabBtn.setVisible(showMain);

    const bool showChorus = showMain && (modFxTab == 0);
    const bool showPhaser = showMain && (modFxTab == 1);
    chorusMixSlider.setVisible(showChorus);      chorusMixLabel.setVisible(showChorus);
    chorusRateSlider.setVisible(showChorus);     chorusRateLabel.setVisible(showChorus);
    chorusDepthSlider.setVisible(showChorus);    chorusDepthLabel.setVisible(showChorus);
    phaserMixSlider.setVisible(showPhaser);      phaserMixLabel.setVisible(showPhaser);
    phaserRateSlider.setVisible(showPhaser);     phaserRateLabel.setVisible(showPhaser);
    phaserDepthSlider.setVisible(showPhaser);    phaserDepthLabel.setVisible(showPhaser);
    phaserFeedbackSlider.setVisible(showPhaser); phaserFeedbackLabel.setVisible(showPhaser);

    const bool showDelay  = showMain && (timeFxTab == 0);
    const bool showReverb = showMain && (timeFxTab == 1);
    delayTapeModeBox.setVisible(showDelay);
    delayClockDivBox.setVisible(showDelay);
    delayMixSlider.setVisible(showDelay);          delayMixLabel.setVisible(showDelay);
    delayTimeSlider.setVisible(showDelay);         delayTimeLabel.setVisible(showDelay);
    delayFeedbackSlider.setVisible(showDelay);     delayFeedbackLabel.setVisible(showDelay);
    delayTapeFdbk200Slider.setVisible(showDelay);  delayTapeFdbk200Label.setVisible(showDelay);
    reverbMixSlider.setVisible(showReverb);        reverbMixLabel.setVisible(showReverb);
    reverbDecaySlider.setVisible(showReverb);      reverbDecayLabel.setVisible(showReverb);
    reverbSizeSlider.setVisible(showReverb);       reverbSizeLabel.setVisible(showReverb);
    reverbDampSlider.setVisible(showReverb);       reverbDampLabel.setVisible(showReverb);

    const bool showDist = showMain && (toneFxTab == 0);
    const bool showEq   = showMain && (toneFxTab == 1);
    distTypeBox.setVisible(showDist);
    distIntensitySlider.setVisible(showDist);   distIntensityLabel.setVisible(showDist);
    analogBoostSlider.setVisible(showDist);     analogBoostLabel.setVisible(showDist);
    analogBoostTuneSlider.setVisible(showDist); analogBoostTuneLabel.setVisible(showDist);
    eqLowGainSlider.setVisible(showEq);         eqLowGainLabel.setVisible(showEq);
    eqMidGainSlider.setVisible(showEq);         eqMidGainLabel.setVisible(showEq);
    eqHighGainSlider.setVisible(showEq);        eqHighGainLabel.setVisible(showEq);
    eqLowFreqSlider.setVisible(showEq);         eqLowFreqLabel.setVisible(showEq);
    eqMidFreqSlider.setVisible(showEq);         eqMidFreqLabel.setVisible(showEq);
    eqMidQSlider.setVisible(showEq);            eqMidQLabel.setVisible(showEq);
    eqHighFreqSlider.setVisible(showEq);        eqHighFreqLabel.setVisible(showEq);

    const bool showDrift = showMain && (dynFxTab == 0);
    const bool showGlue  = showMain && (dynFxTab == 1);
    vintageSlider.setVisible(showDrift);         vintageLabel.setVisible(showDrift);
    spreadSlider.setVisible(showDrift);          spreadLabel.setVisible(showDrift);
    glueThreshSlider.setVisible(showGlue);       glueThreshLabel.setVisible(showGlue);
    glueRatioSlider.setVisible(showGlue);        glueRatioLabel.setVisible(showGlue);
    glueMakeupSlider.setVisible(showGlue);       glueMakeupLabel.setVisible(showGlue);
    limiterCeilingSlider.setVisible(showGlue);   limiterCeilingLabel.setVisible(showGlue);

    knobQuantizeBox.setVisible(showMain);
    knobQuantizeLabel.setVisible(showMain);
    masterGainSlider.setVisible(showMain);
    masterGainLabel.setVisible(showMain);
    grReadoutLabel.setVisible(showMain);
    stereoMeter.setVisible(showMain);

    // Matrix Overlay
    for (size_t s = 0; s < 32; ++s) {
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
    singleLfoScope.setSelectedLfo(selectedLfoTab);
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
    for (int i = 0; i < 2; ++i) {
        const auto idx = static_cast<size_t>(i);
        const bool ti2Vis = (!showingMatrixOverlay) && (i == selectedLfoTab);
        lfoTi2ModeBoxes[idx].setVisible(ti2Vis);
        lfoContourSliders[idx].setVisible(ti2Vis);
        lfoContourLabels[idx].setVisible(ti2Vis);
        lfoKeyfollowSliders[idx].setVisible(ti2Vis);
        lfoKeyfollowLabels[idx].setVisible(ti2Vis);
    }
    resized();
    repaint();
}

void HyperION16AudioProcessorEditor::setModFxTab(int tabIndex) {
    modFxTab = std::clamp(tabIndex, 0, 1);
    chorusTabBtn.setToggleState(modFxTab == 0, juce::dontSendNotification);
    phaserTabBtn.setToggleState(modFxTab == 1, juce::dontSendNotification);

    const bool showChorus = (!showingMatrixOverlay) && (modFxTab == 0);
    const bool showPhaser = (!showingMatrixOverlay) && (modFxTab == 1);

    chorusMixSlider.setVisible(showChorus);      chorusMixLabel.setVisible(showChorus);
    chorusRateSlider.setVisible(showChorus);     chorusRateLabel.setVisible(showChorus);
    chorusDepthSlider.setVisible(showChorus);    chorusDepthLabel.setVisible(showChorus);

    phaserMixSlider.setVisible(showPhaser);      phaserMixLabel.setVisible(showPhaser);
    phaserRateSlider.setVisible(showPhaser);     phaserRateLabel.setVisible(showPhaser);
    phaserDepthSlider.setVisible(showPhaser);    phaserDepthLabel.setVisible(showPhaser);
    phaserFeedbackSlider.setVisible(showPhaser); phaserFeedbackLabel.setVisible(showPhaser);

    resized();
    repaint();
}

void HyperION16AudioProcessorEditor::setTimeFxTab(int tabIndex) {
    timeFxTab = std::clamp(tabIndex, 0, 1);
    delayTabBtn.setToggleState(timeFxTab == 0, juce::dontSendNotification);
    reverbTabBtn.setToggleState(timeFxTab == 1, juce::dontSendNotification);

    const bool showDelay  = (!showingMatrixOverlay) && (timeFxTab == 0);
    const bool showReverb = (!showingMatrixOverlay) && (timeFxTab == 1);

    delayTapeModeBox.setVisible(showDelay);
    delayClockDivBox.setVisible(showDelay);
    delayMixSlider.setVisible(showDelay);          delayMixLabel.setVisible(showDelay);
    delayTimeSlider.setVisible(showDelay);         delayTimeLabel.setVisible(showDelay);
    delayFeedbackSlider.setVisible(showDelay);     delayFeedbackLabel.setVisible(showDelay);
    delayTapeFdbk200Slider.setVisible(showDelay);  delayTapeFdbk200Label.setVisible(showDelay);

    reverbMixSlider.setVisible(showReverb);        reverbMixLabel.setVisible(showReverb);
    reverbDecaySlider.setVisible(showReverb);      reverbDecayLabel.setVisible(showReverb);
    reverbSizeSlider.setVisible(showReverb);       reverbSizeLabel.setVisible(showReverb);
    reverbDampSlider.setVisible(showReverb);       reverbDampLabel.setVisible(showReverb);

    resized();
    repaint();
}

void HyperION16AudioProcessorEditor::setToneFxTab(int tabIndex) {
    toneFxTab = std::clamp(tabIndex, 0, 1);
    distTabBtn.setToggleState(toneFxTab == 0, juce::dontSendNotification);
    eqTabBtn  .setToggleState(toneFxTab == 1, juce::dontSendNotification);

    const bool showDist = (!showingMatrixOverlay) && (toneFxTab == 0);
    const bool showEq   = (!showingMatrixOverlay) && (toneFxTab == 1);

    distTypeBox.setVisible(showDist);
    distIntensitySlider.setVisible(showDist);   distIntensityLabel.setVisible(showDist);
    analogBoostSlider.setVisible(showDist);     analogBoostLabel.setVisible(showDist);
    analogBoostTuneSlider.setVisible(showDist); analogBoostTuneLabel.setVisible(showDist);

    eqLowGainSlider.setVisible(showEq);         eqLowGainLabel.setVisible(showEq);
    eqMidGainSlider.setVisible(showEq);         eqMidGainLabel.setVisible(showEq);
    eqHighGainSlider.setVisible(showEq);        eqHighGainLabel.setVisible(showEq);
    eqLowFreqSlider.setVisible(showEq);         eqLowFreqLabel.setVisible(showEq);
    eqMidFreqSlider.setVisible(showEq);         eqMidFreqLabel.setVisible(showEq);
    eqMidQSlider.setVisible(showEq);            eqMidQLabel.setVisible(showEq);
    eqHighFreqSlider.setVisible(showEq);        eqHighFreqLabel.setVisible(showEq);

    resized();
    repaint();
}

void HyperION16AudioProcessorEditor::setDynFxTab(int tabIndex) {
    dynFxTab = std::clamp(tabIndex, 0, 1);
    driftTabBtn.setToggleState(dynFxTab == 0, juce::dontSendNotification);
    glueTabBtn.setToggleState(dynFxTab == 1, juce::dontSendNotification);

    const bool showDrift = (!showingMatrixOverlay) && (dynFxTab == 0);
    const bool showGlue  = (!showingMatrixOverlay) && (dynFxTab == 1);

    vintageSlider.setVisible(showDrift);         vintageLabel.setVisible(showDrift);
    spreadSlider.setVisible(showDrift);          spreadLabel.setVisible(showDrift);

    glueThreshSlider.setVisible(showGlue);       glueThreshLabel.setVisible(showGlue);
    glueRatioSlider.setVisible(showGlue);        glueRatioLabel.setVisible(showGlue);
    glueMakeupSlider.setVisible(showGlue);       glueMakeupLabel.setVisible(showGlue);
    limiterCeilingSlider.setVisible(showGlue);   limiterCeilingLabel.setVisible(showGlue);

    resized();
    repaint();
}

void HyperION16AudioProcessorEditor::configureKnob(juce::Slider& slider, juce::Label& label,
                                                   const juce::String& text, bool secondaryAccent)
{
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 48, 12);
    slider.getProperties().set("secondaryAccent", secondaryAccent);
    slider.setPaintingIsUnclipped(true);
    addAndMakeVisible(slider);

    slider.onValueChange = [this, &slider] {
        if (!slider.isMouseButtonDown() || juce::ModifierKeys::currentModifiers.isShiftDown())
            return;
        if (knobQuantizeParam == nullptr)
            return;
        const int qMode = static_cast<int>(knobQuantizeParam->load(std::memory_order_relaxed) + 0.5f);
        if (qMode <= 0 || slider.getInterval() >= 0.5)
            return;
        static constexpr double kSteps[5] = { 0.0, 4.0, 8.0, 16.0, 32.0 };
        const double steps = kSteps[std::clamp(qMode, 0, 4)];
        if (steps <= 0.0)
            return;
        const double norm = slider.valueToProportionOfLength(slider.getValue());
        const double snappedNorm = std::clamp(std::round(norm * steps) / steps, 0.0, 1.0);
        const double snappedVal = slider.proportionOfLengthToValue(snappedNorm);
        if (std::abs(snappedVal - slider.getValue()) > 1.0e-6)
            slider.setValue(snappedVal, juce::sendNotificationSync);
    };

    label.setText(text, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setFont(juce::FontOptions(11.2f, juce::Font::bold));
    label.setMinimumHorizontalScale(0.75f);
    addAndMakeVisible(label);
}

void HyperION16AudioProcessorEditor::refreshWaveformMenu() {
    const int bankIdx = static_cast<int>(audioProcessor.apvts.getRawParameterValue("osc1Bank")->load());
    const auto bankId = static_cast<Redtails::Synth::SynthBankId>(bankIdx);
    const auto names  = audioProcessor.getWavetableBank().getTableNamesForBank(bankId);

    auto populateWaveBox = [&](juce::ComboBox& box, const char* paramId) {
        const int currentWave = static_cast<int>(audioProcessor.apvts.getRawParameterValue(paramId)->load());
        box.clear(juce::dontSendNotification);
        for (int i = 0; i < names.size(); ++i)
            box.addItem(names[i], i + 1);

        const int safeIdx = std::clamp(currentWave, 0, std::max(0, names.size() - 1));
        box.setSelectedId(safeIdx + 1, juce::dontSendNotification);
    };

    populateWaveBox(waveBox,     "osc1Wave");
    populateWaveBox(osc2WaveBox, "osc2Wave");
    populateWaveBox(osc3WaveBox, "osc3Wave");
}

void HyperION16AudioProcessorEditor::syncThemeToSelectedBank(int bankIdx) {
    if (audioProcessor.apvts.getRawParameterValue("autoTheme")->load() <= 0.5f)
        return;

    int targetTheme = 0;
    switch (bankIdx) {
        case 0: targetTheme = static_cast<int>(Redtails::UI::CyberThemeId::TIPolar);     break; // Virus TI
        case 1: targetTheme = static_cast<int>(Redtails::UI::CyberThemeId::SolarFlare);  break; // Jupiter-8
        case 2: targetTheme = static_cast<int>(Redtails::UI::CyberThemeId::VirusIndigo); break; // Sequential / OB
        case 3: targetTheme = static_cast<int>(Redtails::UI::CyberThemeId::AcidMatrix);  break; // Novation Peak
        case 4: targetTheme = static_cast<int>(Redtails::UI::CyberThemeId::SolarFlare);  break; // Diva Circuit
        case 5: targetTheme = static_cast<int>(Redtails::UI::CyberThemeId::ChromaFlow);  break; // User Custom WAV
        default: break;
    }

    if (auto* themeParam = audioProcessor.apvts.getParameter("uiTheme")) {
        const float norm = themeParam->convertTo0to1(static_cast<float>(targetTheme));
        setParameterWithGesture(themeParam, norm);
    }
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

void HyperION16AudioProcessorEditor::openImportPatchChooser() {
    fileChooser = std::make_unique<juce::FileChooser>(
        "Import HyperION16 / u-he / SysEx / MIDI Patch (.h16, .h2p, .syx, .mid)",
        juce::File{},
        "*.h16;*.h2p;*.syx;*.mid;*.midi;*.xml");

    constexpr int chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;
    fileChooser->launchAsync(chooserFlags, [this](const juce::FileChooser& chooser) {
        const auto file = chooser.getResult();
        if (file.existsAsFile()) {
            const auto report = audioProcessor.importPatchFileToBank(file, {});
            wave3DScope.setStatusBanner(report.message);
            if (report.success) {
                presetBrowser.selectBankByName(report.targetBank);
                presetBrowser.refreshAll();
                refreshPresetMenu();
                refreshWaveformMenu();
                const int bankIdx = static_cast<int>(audioProcessor.apvts.getRawParameterValue("osc1Bank")->load());
                syncThemeToSelectedBank(bankIdx);
            }
        }
    });
}

void HyperION16AudioProcessorEditor::openSavePresetChooser() {
    const juce::String defaultName = audioProcessor.getActivePresetName().isNotEmpty()
        ? audioProcessor.getActivePresetName()
        : "HyperION16_Patch";

    fileChooser = std::make_unique<juce::FileChooser>(
        "Save Native HyperION16 Preset (.h16)",
        audioProcessor.getPresetManager().getPresetsRootDirectory().getChildFile("User").getChildFile(defaultName + ".h16"),
        "*.h16");

    constexpr int chooserFlags = juce::FileBrowserComponent::saveMode
                               | juce::FileBrowserComponent::canSelectFiles
                               | juce::FileBrowserComponent::warnAboutOverwriting;
    fileChooser->launchAsync(chooserFlags, [this](const juce::FileChooser& chooser) {
        const auto file = chooser.getResult();
        if (file != juce::File{}) {
            const juce::String name = file.getFileNameWithoutExtension();
            if (audioProcessor.saveNativePresetFile(file, name)) {
                presetBrowser.refreshAll();
                refreshPresetMenu();
                wave3DScope.setStatusBanner("SAVED PRESET: " + name + ".h16");
            } else {
                wave3DScope.setStatusBanner("ERROR: Failed to save " + file.getFileName());
            }
        }
    });
}

void HyperION16AudioProcessorEditor::openBatchConvertChooser() {
    fileChooser = std::make_unique<juce::FileChooser>(
        "Select Patch Files to Batch Convert to .h16 (.h2p, .syx, .mid, .h16)",
        juce::File{},
        "*.h2p;*.syx;*.mid;*.midi;*.h16");

    constexpr int chooserFlags = juce::FileBrowserComponent::openMode
                               | juce::FileBrowserComponent::canSelectFiles
                               | juce::FileBrowserComponent::canSelectMultipleItems;
    fileChooser->launchAsync(chooserFlags, [this](const juce::FileChooser& chooser) {
        const auto files = chooser.getResults();
        if (!files.isEmpty()) {
            const auto report = audioProcessor.batchImportPatchFilesToBank(files, "Batch Imported");
            wave3DScope.setStatusBanner(report.message);
            if (report.success) {
                presetBrowser.selectBankByName(report.targetBank);
                presetBrowser.refreshAll();
                refreshPresetMenu();
                refreshWaveformMenu();
            }
        }
    });
}

void HyperION16AudioProcessorEditor::openLoadMultiChooser() {
    fileChooser = std::make_unique<juce::FileChooser>(
        "Load HyperION16 Multi Performance (.h16m)",
        audioProcessor.getMultiPerformancesDirectory(),
        "*.h16m");

    constexpr int chooserFlags = juce::FileBrowserComponent::openMode
                               | juce::FileBrowserComponent::canSelectFiles;
    fileChooser->launchAsync(chooserFlags, [this](const juce::FileChooser& chooser) {
        const auto file = chooser.getResult();
        if (file.existsAsFile()) {
            if (audioProcessor.loadMultiPerformanceFile(file)) {
                refreshPresetMenu();
                refreshWaveformMenu();
                presetBrowser.refreshAll();
                multiMixerView.refreshFromEngine();
                arpGridView.refreshFromEngine();
                const int bankIdx = static_cast<int>(audioProcessor.apvts.getRawParameterValue("osc1Bank")->load());
                syncThemeToSelectedBank(bankIdx);
                wave3DScope.setStatusBanner("LOADED MULTI: " + audioProcessor.getActiveMultiName());
            } else {
                wave3DScope.setStatusBanner("ERROR: Failed to load " + file.getFileName());
            }
        }
    });
}

void HyperION16AudioProcessorEditor::openSaveMultiChooser() {
    const juce::String defaultName = audioProcessor.getActiveMultiName().isNotEmpty()
        ? audioProcessor.getActiveMultiName()
        : "HyperION16_Multi";

    fileChooser = std::make_unique<juce::FileChooser>(
        "Save HyperION16 Multi Performance (.h16m)",
        audioProcessor.getMultiPerformancesDirectory().getChildFile(defaultName + ".h16m"),
        "*.h16m");

    constexpr int chooserFlags = juce::FileBrowserComponent::saveMode
                               | juce::FileBrowserComponent::canSelectFiles
                               | juce::FileBrowserComponent::warnAboutOverwriting;
    fileChooser->launchAsync(chooserFlags, [this](const juce::FileChooser& chooser) {
        const auto file = chooser.getResult();
        if (file != juce::File{}) {
            const juce::String name = file.getFileNameWithoutExtension();
            if (audioProcessor.saveMultiPerformanceFile(file, name)) {
                multiMixerView.refreshFromEngine();
                wave3DScope.setStatusBanner("SAVED MULTI: " + name + ".h16m");
            } else {
                wave3DScope.setStatusBanner("ERROR: Failed to save " + file.getFileName());
            }
        }
    });
}

void HyperION16AudioProcessorEditor::paint(juce::Graphics& g) {
    const auto pal = themeEngine.getCurrentPalette();
    const auto bounds = getLocalBounds().toFloat();

    // Brushed anodized aluminum hardware chassis (cached for fast repaints)
    static HardwareChassisCache chassisCache;
    const auto& bgImg = chassisCache.get(getWidth(), getHeight(), pal.chassisTop, pal.chassisBottom);
    if (bgImg.isValid())
        g.drawImageAt(bgImg, 0, 0);
    else
        g.fillAll(pal.chassisTop);

    // Outer anodized chassis bevel + subtle dynamic accent rim
    g.setColour(juce::Colours::black.withAlpha(0.55f));
    g.drawRoundedRectangle(bounds.reduced(1.5f), 8.5f, 1.5f);
    g.setColour(pal.borderGlow);
    g.drawRoundedRectangle(bounds.reduced(3.0f), 8.0f, 1.2f);

    // Top Header Bar Background
    auto headerArea = bounds.reduced(12.0f, 10.0f).removeFromTop(54.0f);
    drawBeveledPanel(g, headerArea, 6.0f, pal.moduleBg, pal.borderSubtle);

    // HYPERION16 Custom PNG Logo & Neon Status Pill (Hyperanalog subtitle removed)
    auto titleBox = headerArea.reduced(10.0f, 3.0f).removeFromLeft(288.0f);
    auto logoArea = titleBox.removeFromTop(33.0f).reduced(0.0f, 1.0f);
    if (logoImage.isValid()) {
        g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
        g.drawImageWithin(logoImage,
                          static_cast<int>(logoArea.getX()),
                          static_cast<int>(logoArea.getY()),
                          static_cast<int>(logoArea.getWidth()),
                          static_cast<int>(logoArea.getHeight()),
                          juce::RectanglePlacement::xLeft | juce::RectanglePlacement::yMid,
                          false);
    }

    // Neon Status Pill
    auto pill = titleBox.withTrimmedTop(2.0f).removeFromLeft(268.0f);
    g.setColour(pal.accentPrimary.withAlpha(0.14f));
    g.fillRoundedRectangle(pill, 3.0f);
    g.setColour(pal.accentPrimary.withAlpha(0.55f));
    g.drawRoundedRectangle(pill, 3.0f, 0.9f);
    g.setColour(pal.accentPrimary);
    g.setFont(juce::FontOptions(8.2f, juce::Font::bold));
    g.drawText("MODE: " + pal.tag + " [16V]", pill, juce::Justification::centred);

    auto body = bounds.reduced(12.0f, 10.0f).withTrimmedTop(62.0f);

    if (activeView == ActiveView::PresetBrowser
        || activeView == ActiveView::MultiMixer
        || activeView == ActiveView::ArpGrid) {
        return;
    }

    if (activeView == ActiveView::ModMatrix) {
        drawBeveledPanel(g, body, 6.0f, pal.moduleBg, pal.borderGlow);

        g.setColour(pal.accentPrimary);
        g.setFont(juce::FontOptions(12.0f, juce::Font::bold));
        g.drawText("[32-SLOT POLYPHONIC & GLOBAL MODULATION MATRIX]", body.reduced(14.0f, 8.0f).removeFromTop(20.0f),
                   juce::Justification::centredLeft);

        g.setColour(pal.borderSubtle);
        g.drawVerticalLine(static_cast<int>(body.getCentreX()), body.getY() + 34.0f, body.getBottom() - 12.0f);
        return;
    }

    // 4 Left-to-Right Signal-Flow Module Columns
    const float gap = 8.0f;
    const float totalW = body.getWidth() - gap * 3.0f;
    const float colWidths[4] = {
        totalW * 0.36f, // [01 // OSCILLATORS & UNISON] (widened for Osc1 Semi/Fine, Sync, Glide, PB)
        totalW * 0.18f, // [02 // DUAL ZDF FILTERS] (narrowed with triangle F2 layout)
        totalW * 0.26f, // [03 // ENVELOPES & LFOS] (narrowed with 4 tighter Envelopes + compact LFO)
        totalW * 0.20f  // [04 // AMP & MASTER FX] (with Distortion/Boost & 3-Band EQ card)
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
        drawBeveledPanel(g, colRect, 6.0f, pal.moduleBg, pal.borderSubtle);

        // Module header strip
        auto modHeader = colRect.removeFromTop(24.0f);
        g.setColour(pal.subCardBg);
        g.fillRoundedRectangle(modHeader.reduced(1.0f, 1.0f), 5.0f);
        g.setColour(pal.accentPrimary);
        g.setFont(juce::FontOptions(10.5f, juce::Font::bold));
        g.drawText(colTitles[c], modHeader.reduced(10.0f, 0.0f), juce::Justification::centredLeft);

        // Signal-flow connector dot between columns
        if (c < 3) {
            const float arrowX = curX + colWidths[c] + gap * 0.5f;
            const float arrowY = body.getY() + 12.0f;
            g.setColour(pal.accentSecondary);
            g.fillEllipse(arrowX - 2.5f, arrowY - 2.5f, 5.0f, 5.0f);
        }

        auto innerCol = colRect.reduced(6.0f, 6.0f);
        if (c == 0) {
            innerCol.removeFromTop(154.0f);
            auto drawRowTag = [&](juce::Rectangle<float> r, const juce::String& tag, juce::Colour col) {
                drawRecessedSubCard(g, r, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
                g.setColour(col);
                g.setFont(juce::FontOptions(8.6f, juce::Font::bold));
                g.drawText(tag, r.reduced(6.0f, 2.0f).removeFromTop(12.0f), juce::Justification::centredLeft);
            };
            const float rH = (innerCol.getHeight() - 16.0f) / 5.0f;
            drawRowTag(innerCol.removeFromTop(rH), "OSC 1", pal.accentPrimary);
            innerCol.removeFromTop(4.0f);
            drawRowTag(innerCol.removeFromTop(rH), "OSC 2 / FM", pal.accentPrimary);
            innerCol.removeFromTop(4.0f);
            drawRowTag(innerCol.removeFromTop(rH), "OSC 3 / TI2", pal.accentPrimary);
            innerCol.removeFromTop(4.0f);

            // Row D: Split SUB OSC, NOISE & HYPERSAW section tags aligned over their columns
            auto rowDRect = innerCol.removeFromTop(rH);
            drawRecessedSubCard(g, rowDRect, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
            auto rDTagStrip = rowDRect.reduced(6.0f, 2.0f).removeFromTop(12.0f);
            const float w9Tag = (rowDRect.getWidth() - 6.0f) / 9.0f;
            g.setFont(juce::FontOptions(8.6f, juce::Font::bold));
            g.setColour(pal.accentPrimary);
            g.drawText("SUB OSC",  rDTagStrip.withWidth(w9Tag * 2.0f), juce::Justification::centredLeft);
            g.drawText("NOISE",    rDTagStrip.withX(rowDRect.getX() + 3.0f + w9Tag * 2.0f).withWidth(w9Tag * 2.0f), juce::Justification::centredLeft);
            g.setColour(pal.accentTertiary);
            g.drawText("HYPERSAW", rDTagStrip.withX(rowDRect.getX() + 3.0f + w9Tag * 4.0f).withWidth(w9Tag * 5.0f), juce::Justification::centredLeft);

            innerCol.removeFromTop(4.0f);
            drawRowTag(innerCol, "POLY-MOD / VOICE", pal.accentSecondary);
        } else if (c == 1) {
            innerCol.removeFromTop(144.0f);
            const float midH = 108.0f;
            const float remH = innerCol.getHeight() - midH - 12.0f;
            const float f1H = remH * 0.53f;

            auto f1Card = innerCol.removeFromTop(f1H);
            drawRecessedSubCard(g, f1Card, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
            g.setColour(pal.accentPrimary);
            g.setFont(juce::FontOptions(9.2f, juce::Font::bold));
            g.drawText("FILTER 1", f1Card.reduced(6.0f, 4.0f).removeFromTop(14.0f), juce::Justification::centredLeft);

            innerCol.removeFromTop(6.0f);
            auto midCard = innerCol.removeFromTop(midH);
            const float halfMidW = (midCard.getWidth() - 5.0f) * 0.5f;
            auto cascCard = midCard.removeFromLeft(halfMidW);
            midCard.removeFromLeft(5.0f);
            auto satCard = midCard;

            drawRecessedSubCard(g, cascCard, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
            drawRecessedSubCard(g, satCard,  4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);

            innerCol.removeFromTop(6.0f);
            drawRecessedSubCard(g, innerCol, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
            g.setColour(pal.accentSecondary);
            g.drawText("FILTER 2", innerCol.reduced(6.0f, 4.0f).removeFromTop(14.0f), juce::Justification::centredLeft);
        } else if (c == 2) {
            innerCol.removeFromTop(96.0f);
            const float eH = 88.0f;
            const char* eTags[4] = { "ENV 1\n(AMP)", "ENV 2\n(FLT)", "ENV 3\n(MOD)", "ENV 4\n(AUX)" };
            for (int e = 0; e < 4; ++e) {
                auto eCard = innerCol.removeFromTop(eH);
                drawRecessedSubCard(g, eCard, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
                const auto envCol = (e == 0) ? pal.accentPrimary
                                             : ((e == 1) ? pal.accentSecondary : pal.accentTertiary);
                g.setColour(envCol);
                g.setFont(juce::FontOptions(8.4f, juce::Font::bold));
                g.drawFittedText(eTags[e], eCard.reduced(3.0f, 3.0f).removeFromLeft(38.0f).toNearestInt(),
                                 juce::Justification::centred, 2);
                innerCol.removeFromTop(4.0f);
            }
            drawRecessedSubCard(g, innerCol, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
        } else if (c == 3) {
            auto meterStrip = innerCol.removeFromRight(32.0f);
            meterStrip.removeFromLeft(2.0f);
            auto grRect = meterStrip.removeFromLeft(6.0f).reduced(0.5f, 1.0f);

            // Slim 6 px Gain Reduction Bar
            g.setColour(pal.scopeBg);
            g.fillRoundedRectangle(grRect, 2.5f);
            const auto grInner = grRect.reduced(1.2f, 3.0f);
            const float rawGrDb = std::max(0.0f, audioProcessor.getGainReductionDb());
            const float grNorm = std::clamp(rawGrDb / 18.0f, 0.0f, 1.0f);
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

            auto leftSub = innerCol;
            constexpr float cardGap = 4.0f;
            const float availH = leftSub.getHeight() - cardGap * 4.0f;
            const float card1H = availH * 0.18f;
            const float card2H = availH * 0.21f;
            const float card3H = availH * 0.24f;
            const float card4H = availH * 0.17f;

            auto c1 = leftSub.removeFromTop(card1H);
            drawRecessedSubCard(g, c1, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
            leftSub.removeFromTop(cardGap);

            auto c2 = leftSub.removeFromTop(card2H);
            drawRecessedSubCard(g, c2, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
            leftSub.removeFromTop(cardGap);

            auto c3 = leftSub.removeFromTop(card3H);
            drawRecessedSubCard(g, c3, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
            leftSub.removeFromTop(cardGap);

            auto c4 = leftSub.removeFromTop(card4H);
            drawRecessedSubCard(g, c4, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
            leftSub.removeFromTop(cardGap);

            drawRecessedSubCard(g, leftSub, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
            g.setColour(pal.accentPrimary);
            g.setFont(juce::FontOptions(8.5f, juce::Font::bold));
            g.drawText("MASTER OUTPUT", leftSub.reduced(5.0f, 2.0f).removeFromTop(12.0f), juce::Justification::centredLeft);
        }

        curX += colWidths[c] + gap;
    }
}

void HyperION16AudioProcessorEditor::resized() {
    auto bounds = getLocalBounds().reduced(12, 10);

    // Top Header Bar
    auto header = bounds.removeFromTop(54).reduced(10, 5);
    header.removeFromLeft(292); // Custom PNG logo & status pill

    // View Switcher Buttons (Synth / Matrix / Presets / Multi 16 / Arp 32)
    auto viewArea = header.removeFromLeft(368).reduced(2, 6);
    const int vBtnW = viewArea.getWidth() / 5;
    synthViewBtn .setBounds(viewArea.removeFromLeft(vBtnW).reduced(1, 0));
    matrixViewBtn.setBounds(viewArea.removeFromLeft(vBtnW).reduced(1, 0));
    presetViewBtn.setBounds(viewArea.removeFromLeft(vBtnW).reduced(1, 0));
    multiViewBtn .setBounds(viewArea.removeFromLeft(vBtnW).reduced(1, 0));
    arpViewBtn   .setBounds(viewArea.reduced(1, 0));

    // Bank-Aware Preset & Patch Translator Browser
    auto presetArea = header.removeFromLeft(316).reduced(4, 1);
    auto presetTop = presetArea.removeFromTop(21);
    prevPresetBtn.setBounds(presetTop.removeFromLeft(22).reduced(1, 0));
    nextPresetBtn.setBounds(presetTop.removeFromRight(22).reduced(1, 0));
    presetBox.setBounds(presetTop.reduced(2, 0));

    presetArea.removeFromTop(2);
    auto presetBot = presetArea.removeFromTop(19);
    const int pBtnW = presetBot.getWidth() / 3;
    importPatchBtn.setBounds(presetBot.removeFromLeft(pBtnW).reduced(2, 0));
    savePresetBtn .setBounds(presetBot.removeFromLeft(pBtnW).reduced(2, 0));
    batchPatchBtn .setBounds(presetBot.reduced(2, 0));

    // 5-Theme Selector + Auto-Sync Toggle
    auto themeArea = header.removeFromLeft(190).reduced(4, 1);
    auto themeTop = themeArea.removeFromTop(16);
    autoThemeToggle.setBounds(themeTop.removeFromRight(48).reduced(1, 0));
    themeLabel.setBounds(themeTop);
    themeArea.removeFromTop(2);
    themeBox.setBounds(themeArea.removeFromTop(22));

    // Dual Animate 1 & 2 Performance Macros on top-right
    auto animArea = header.reduced(4, 2);
    const int halfAnimW = animArea.getWidth() / 2;
    auto a1Box = animArea.removeFromLeft(halfAnimW).reduced(3, 0);
    animate1Label.setBounds(a1Box.removeFromTop(14));
    animate1Slider.setBounds(a1Box);

    auto a2Box = animArea.reduced(3, 0);
    animate2Label.setBounds(a2Box.removeFromTop(14));
    animate2Slider.setBounds(a2Box);

    bounds.removeFromTop(8);

    // Full-body overlay pages
    if (activeView == ActiveView::PresetBrowser) {
        presetBrowser.setBounds(bounds);
        return;
    }
    if (activeView == ActiveView::MultiMixer) {
        multiMixerView.setBounds(bounds);
        return;
    }
    if (activeView == ActiveView::ArpGrid) {
        arpGridView.setBounds(bounds);
        return;
    }

    // If Mod Matrix Overlay is active, lay out the 32 slots across 2 columns (16 per column)
    if (activeView == ActiveView::ModMatrix) {
        auto matrixBody = bounds.reduced(14, 34);
        const int halfW = matrixBody.getWidth() / 2;
        auto leftCol  = matrixBody.removeFromLeft(halfW).reduced(6, 2);
        auto rightCol = matrixBody.reduced(6, 2);

        const int slotH = leftCol.getHeight() / 16;
        for (int s = 0; s < 32; ++s) {
            const auto idx = static_cast<size_t>(s);
            auto& parentCol = (s < 16) ? leftCol : rightCol;
            auto row = parentCol.removeFromTop(slotH).reduced(2, 2);

            modSlotLabels[idx].setBounds(row.removeFromLeft(36));
            modSrcBoxes[idx].setBounds(row.removeFromLeft(145).reduced(2, 1));
            modDstBoxes[idx].setBounds(row.removeFromLeft(155).reduced(2, 1));
            modAmtSliders[idx].setBounds(row.reduced(2, 1));
        }
        return;
    }

    // 4 Left-to-Right Signal-Flow Columns
    constexpr int gap = 8;
    const int totalW = bounds.getWidth() - gap * 3;
    const int wCol1 = static_cast<int>(static_cast<float>(totalW) * 0.36f);
    const int wCol2 = static_cast<int>(static_cast<float>(totalW) * 0.18f);
    const int wCol3 = static_cast<int>(static_cast<float>(totalW) * 0.26f);

    auto col1 = bounds.removeFromLeft(wCol1);
    bounds.removeFromLeft(gap);
    auto col2 = bounds.removeFromLeft(wCol2);
    bounds.removeFromLeft(gap);
    auto col3 = bounds.removeFromLeft(wCol3);
    bounds.removeFromLeft(gap);
    auto col4 = bounds;

    // Tightly packs above-knob label and below-knob numeric readout close to the rotary dial
    auto placeKnob = [](juce::Rectangle<int> cell, juce::Slider& s, juce::Label& l,
                        int labelH = 13, int fixedDialD = -1) {
        const int effLabelH = labelH + 1;
        constexpr int textBoxH = 12;
        const int maxDialW = std::max(24, cell.getWidth() - 4);
        const int maxDialH = std::max(24, cell.getHeight() - effLabelH - textBoxH);
        const int dialD = (fixedDialD > 0)
            ? std::min({ fixedDialD, maxDialW, maxDialH })
            : std::min(maxDialW, maxDialH);

        const int stackH = std::min(cell.getHeight(), effLabelH + dialD + textBoxH);
        auto stack = cell.withSizeKeepingCentre(cell.getWidth(), stackH);

        l.setBounds(stack.removeFromTop(effLabelH));
        s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, std::max(36, stack.getWidth()), textBoxH);
        s.setBounds(stack);
    };

    auto placeComboCentered = [](juce::Rectangle<int> cell, juce::ComboBox& box, juce::Label& lbl) {
        auto stack = cell.reduced(2, 0).withSizeKeepingCentre(cell.getWidth() - 4, std::min(cell.getHeight(), 37));
        lbl.setBounds(stack.removeFromTop(13));
        stack.removeFromTop(2);
        box.setBounds(stack.removeFromTop(22));
    };

    // =====================================================================
    // COLUMN 01 LAYOUT: OSCILLATORS, UNISON & TI2 PARITY (Uniform Knob Size)
    // =====================================================================
    {
        auto inner = col1.withTrimmedTop(24).reduced(6, 6);
        wave3DScope.setBounds(inner.removeFromTop(110));
        inner.removeFromTop(4);

        auto selRow = inner.removeFromTop(36);
        const int btnW = 66;
        const int cbW = (selRow.getWidth() - btnW) / 4;
        auto placeCb = [&](juce::ComboBox& b, juce::Label& l, int w) {
            auto s = selRow.removeFromLeft(w).reduced(2, 0);
            l.setBounds(s.removeFromTop(13));
            b.setBounds(s.removeFromTop(22));
        };
        placeCb(bankBox,     bankLabel,     cbW);
        placeCb(waveBox,     waveLabel,     cbW);
        placeCb(unisonBox,   unisonLabel,   cbW);
        placeCb(monoModeBox, monoModeLabel, cbW);
        auto bSlot = selRow.reduced(2, 0);
        bSlot.removeFromTop(13);
        loadWavButton.setBounds(bSlot.removeFromTop(22));

        inner.removeFromTop(4);
        const int rowH = (inner.getHeight() - 16) / 5;
        constexpr int kOscDialD = 52; // Uniform diameter across all Oscillator & Unison rows

        // Row A: Osc 1 Wave Pos, Semi, Fine, Detune, Unison Spread, Unison Mix, Osc 1/2 Balance, Punch + Sync toggle
        auto rACard = inner.removeFromTop(rowH);
        auto rAHeader = rACard.removeFromTop(14);
        oscSyncToggle.setBounds(rAHeader.removeFromRight(66).reduced(2, 0));
        auto rA = rACard.reduced(3, 1);
        const int w8A = rA.getWidth() / 8;
        placeKnob(rA.removeFromLeft(w8A), wavePosSlider,      wavePosLabel,      13, kOscDialD);
        placeKnob(rA.removeFromLeft(w8A), osc1SemiSlider,     osc1SemiLabel,     13, kOscDialD);
        placeKnob(rA.removeFromLeft(w8A), osc1FineSlider,     osc1FineLabel,     13, kOscDialD);
        placeKnob(rA.removeFromLeft(w8A), unisonDetuneSlider, unisonDetuneLabel, 13, kOscDialD);
        placeKnob(rA.removeFromLeft(w8A), unisonSpreadSlider, unisonSpreadLabel, 13, kOscDialD);
        placeKnob(rA.removeFromLeft(w8A), unisonMixSlider,    unisonMixLabel,    13, kOscDialD);
        placeKnob(rA.removeFromLeft(w8A), oscBalanceSlider,   oscBalanceLabel,   13, kOscDialD);
        placeKnob(rA,                     oscPunchSlider,     oscPunchLabel,     13, kOscDialD);
        inner.removeFromTop(4);

        // Row B: Osc 2 Wave, Mix, Semi, Fine + FM Mode & FM Amt
        auto rB = inner.removeFromTop(rowH).withTrimmedTop(14).reduced(3, 1);
        const int w6B = rB.getWidth() / 6;
        placeComboCentered(rB.removeFromLeft(w6B), osc2WaveBox, osc2WaveLabel);
        placeKnob(rB.removeFromLeft(w6B), osc2MixSlider,  osc2MixLabel,  13, kOscDialD);
        placeKnob(rB.removeFromLeft(w6B), osc2SemiSlider, osc2SemiLabel, 13, kOscDialD);
        placeKnob(rB.removeFromLeft(w6B), osc2FineSlider, osc2FineLabel, 13, kOscDialD);
        placeComboCentered(rB.removeFromLeft(w6B), oscFmModeBox, oscFmModeLabel);
        placeKnob(rB, oscFmAmtSlider, oscFmAmtLabel, 13, kOscDialD);
        inner.removeFromTop(4);

        // Row C: Osc 3 Wave, Mix, Semi, Fine + TI2 Osc 3 Mode & Formant Shift
        auto rC = inner.removeFromTop(rowH).withTrimmedTop(14).reduced(3, 1);
        const int w6C = rC.getWidth() / 6;
        placeComboCentered(rC.removeFromLeft(w6C), osc3WaveBox, osc3WaveLabel);
        placeKnob(rC.removeFromLeft(w6C), osc3MixSlider,  osc3MixLabel,  13, kOscDialD);
        placeKnob(rC.removeFromLeft(w6C), osc3SemiSlider, osc3SemiLabel, 13, kOscDialD);
        placeKnob(rC.removeFromLeft(w6C), osc3FineSlider, osc3FineLabel, 13, kOscDialD);
        placeComboCentered(rC.removeFromLeft(w6C), osc3ModeBox, osc3ModeLabel);
        placeKnob(rC, wtFormantSlider, wtFormantLabel, 13, kOscDialD);
        inner.removeFromTop(4);

        // Row D: HyperSaw Enable Toggle in Header Strip + Sub, Noise, Ring Mod & HyperSaw Knobs (9 slots)
        auto rDCard = inner.removeFromTop(rowH);
        auto rDHeader = rDCard.removeFromTop(15);
        const int w9Hdr = (rDCard.getWidth() - 6) / 9;
        rDHeader.removeFromLeft(3 + w9Hdr * 5);
        hypersawEnableToggle.setBounds(rDHeader.removeFromLeft(w9Hdr * 4).reduced(0, 1));

        auto rD = rDCard.reduced(3, 1);
        const int w9D = rD.getWidth() / 9;
        placeKnob(rD.removeFromLeft(w9D), subMixSlider,          subMixLabel,          13, kOscDialD);
        placeComboCentered(rD.removeFromLeft(w9D), subShapeBox, subShapeLabel);
        placeKnob(rD.removeFromLeft(w9D), noiseLevelSlider,      noiseLevelLabel,      13, kOscDialD);
        placeKnob(rD.removeFromLeft(w9D), noiseColorSlider,      noiseColorLabel,      13, kOscDialD);
        placeKnob(rD.removeFromLeft(w9D), ringModSlider,         ringModLabel,         13, kOscDialD);
        placeKnob(rD.removeFromLeft(w9D), hypersawSyncSlider,    hypersawSyncLabel,    13, kOscDialD);
        placeKnob(rD.removeFromLeft(w9D), hypersawDensitySlider, hypersawDensityLabel, 13, kOscDialD);
        placeKnob(rD.removeFromLeft(w9D), hypersawDetuneSlider,  hypersawDetuneLabel,  13, kOscDialD);
        placeKnob(rD,                     hypersawSubMixSlider,  hypersawSubMixLabel,  13, kOscDialD);
        inner.removeFromTop(4);

        // Row E: Audio-Rate Poly-Mod + Phase Init, WT Interp, Glide & Pitch Bend Up/Down (9 slots)
        auto rE = inner.withTrimmedTop(14).reduced(3, 1);
        const int w9E = rE.getWidth() / 9;
        placeKnob(rE.removeFromLeft(w9E), xmodOsc3PitchSlider, xmodOsc3PitchLabel, 13, kOscDialD);
        placeKnob(rE.removeFromLeft(w9E), xmodOsc3WaveSlider,  xmodOsc3WaveLabel,  13, kOscDialD);
        placeKnob(rE.removeFromLeft(w9E), xmodOsc3FiltSlider,  xmodOsc3FiltLabel,  13, kOscDialD);
        placeKnob(rE.removeFromLeft(w9E), xmodEnv2PitchSlider, xmodEnv2PitchLabel, 13, kOscDialD);
        placeKnob(rE.removeFromLeft(w9E), oscPhaseInitSlider,  oscPhaseInitLabel,  13, kOscDialD);
        placeKnob(rE.removeFromLeft(w9E), wtInterpSlider,      wtInterpLabel,      13, kOscDialD);
        placeKnob(rE.removeFromLeft(w9E), portamentoSlider,    portamentoLabel,    13, kOscDialD);
        placeKnob(rE.removeFromLeft(w9E), pitchBendUpSlider,   pitchBendUpLabel,   13, kOscDialD);
        placeKnob(rE,                     pitchBendDownSlider, pitchBendDownLabel, 13, kOscDialD);
    }

    // =====================================================================
    // COLUMN 02 LAYOUT: DUAL ZDF FILTERS (Narrower Column, Compact F2 Secondary Knobs)
    // =====================================================================
    {
        auto inner = col2.withTrimmedTop(24).reduced(6, 6);
        dualFilterScope.setBounds(inner.removeFromTop(110));
        inner.removeFromTop(4);

        auto routeBar = inner.removeFromTop(24);
        const int rBtnW = routeBar.getWidth() / 3;
        routeSerialBtn  .setBounds(routeBar.removeFromLeft(rBtnW).reduced(2, 0));
        routeParallelBtn.setBounds(routeBar.removeFromLeft(rBtnW).reduced(2, 0));
        routeSplitBtn   .setBounds(routeBar.reduced(2, 0));

        inner.removeFromTop(6);
        const int midH = 108;
        const int remH = inner.getHeight() - midH - 12;
        const int f1H = static_cast<int>(static_cast<float>(remH) * 0.53f);
        auto f1Area = inner.removeFromTop(f1H).reduced(4, 3);

        // Filter 1 Header + Model Selector
        auto f1Top = f1Area.removeFromTop(22);
        f1Top.removeFromLeft(64);
        f1ModelLabel.setBounds(f1Top.removeFromLeft(52));
        f1ModelBox.setBounds(f1Top);
        f1Area.removeFromTop(4);

        const int f1R1H = std::max(f1Area.getHeight() / 2, 112);
        auto f1R1 = f1Area.removeFromTop(f1R1H);
        const int wF1Cutoff = static_cast<int>(static_cast<float>(f1R1.getWidth()) * 0.40f);
        const int wF1Other  = (f1R1.getWidth() - wF1Cutoff) / 2;
        placeKnob(f1R1.removeFromLeft(wF1Cutoff), f1CutoffSlider, f1CutoffLabel, 13, 82);
        placeKnob(f1R1.removeFromLeft(wF1Other),  f1ResSlider,    f1ResLabel,    13, 54);
        placeKnob(f1R1,                           f1EnvAmtSlider, f1EnvAmtLabel, 13, 54);

        auto f1R2 = f1Area;
        const int kW3 = f1R2.getWidth() / 3;
        placeKnob(f1R2.removeFromLeft(kW3), f1DriveSlider,  f1DriveLabel,  13, 54);
        placeKnob(f1R2.removeFromLeft(kW3), semMorphSlider, semMorphLabel, 13, 54);
        placeKnob(f1R2,                     keyTrackSlider, keyTrackLabel, 13, 54);

        inner.removeFromTop(6);

        // Analog Cascade Filter & Lo-Fi Digital Saturation Band
        auto midArea = inner.removeFromTop(midH);
        const int halfMidW = (midArea.getWidth() - 5) / 2;
        auto cascArea = midArea.removeFromLeft(halfMidW).reduced(3, 3);
        midArea.removeFromLeft(5);
        auto satArea = midArea.reduced(3, 3);

        auto cascTop = cascArea.removeFromTop(20);
        fltCascadeModeLabel.setBounds(cascTop.removeFromLeft(48));
        fltCascadeModeBox.setBounds(cascTop);
        cascArea.removeFromTop(2);
        const int cHalfW = cascArea.getWidth() / 2;
        placeKnob(cascArea.removeFromLeft(cHalfW), fltCascadeOverloadSlider, fltCascadeOverloadLabel, 13, 40);
        placeKnob(cascArea,                        fltKeyBaseSlider,         fltKeyBaseLabel,         13, 40);

        auto satTop = satArea.removeFromTop(20);
        satLoFiModeLabel.setBounds(satTop.removeFromLeft(52));
        satLoFiModeBox.setBounds(satTop);
        satArea.removeFromTop(2);
        placeKnob(satArea, satLoFiAmtSlider, satLoFiAmtLabel, 13, 40);

        inner.removeFromTop(6);

        // Filter 2 Area (Full F2 Cutoff + Scaled-Up F2 Res, Env Amt, and Spread Knobs)
        auto f2Area = inner.reduced(4, 3);
        auto f2Top = f2Area.removeFromTop(22);
        f2Top.removeFromLeft(64);
        f2ModeLabel.setBounds(f2Top.removeFromLeft(48));
        f2ModeBox.setBounds(f2Top);
        f2Area.removeFromTop(4);

        const int wCutoff = static_cast<int>(static_cast<float>(f2Area.getWidth()) * 0.44f);
        placeKnob(f2Area.removeFromLeft(wCutoff), f2CutoffSlider, f2CutoffLabel, 13, 82);

        // Triangle formation for F2 Res (top center), F2 Env Amt (bottom-left), F2 Spread (bottom-right)
        auto triTop = f2Area.removeFromTop(f2Area.getHeight() / 2);
        placeKnob(triTop.withSizeKeepingCentre(triTop.getWidth() / 2 + 12, triTop.getHeight()),
                  f2ResSlider, f2ResLabel, 13, 46);
        const int triHalfW = f2Area.getWidth() / 2;
        placeKnob(f2Area.removeFromLeft(triHalfW), f2EnvAmtSlider, f2EnvAmtLabel, 13, 46);
        placeKnob(f2Area,                          f2SpreadSlider, f2SpreadLabel, 13, 46);
    }

    // =====================================================================
    // COLUMN 03 LAYOUT: EXPANDED 5-STAGE ADSTR ENVELOPES & COMPACT TI2 LFOs
    // =====================================================================
    {
        auto inner = col3.withTrimmedTop(24).reduced(6, 6);
        envLfoScope.setBounds(inner.removeFromTop(92));
        inner.removeFromTop(4);

        // 4 Tightly Packed Envelope Rows (Env 1-4)
        const int eH = 88;
        for (int e = 0; e < 4; ++e) {
            auto eRow = inner.removeFromTop(eH).withTrimmedLeft(38).reduced(2, 2);
            const int numKnobs = (e < 2) ? 5 : 4;
            const int kW = eRow.getWidth() / numKnobs;
            for (int c = 0; c < 4; ++c) {
                const auto idx = static_cast<size_t>(e * 4 + c);
                placeKnob(eRow.removeFromLeft(kW), envSliders[idx], envLabels[idx], 13, 50);
            }
            if (e == 0)
                placeKnob(eRow, ampSustainSlopeSlider, ampSustainSlopeLabel, 13, 50);
            else if (e == 1)
                placeKnob(eRow, fltSustainSlopeSlider, fltSustainSlopeLabel, 13, 50);

            inner.removeFromTop(4);
        }

        // Compact LFO Section: Rate + Wave/Div Left, Tight Contour/Keytrk Center, Compact Scope + Controls Right
        auto lfoBox = inner.reduced(4, 3);
        auto tabRow = lfoBox.removeFromTop(20);
        const int tW = tabRow.getWidth() / 3;
        lfoTabBtns[0].setBounds(tabRow.removeFromLeft(tW).reduced(2, 0));
        lfoTabBtns[1].setBounds(tabRow.removeFromLeft(tW).reduced(2, 0));
        lfoTabBtns[2].setBounds(tabRow.reduced(2, 0));
        lfoBox.removeFromTop(4);

        const auto idx = static_cast<size_t>(selectedLfoTab);
        const int totalLfoW = lfoBox.getWidth();
        const int leftColW  = static_cast<int>(static_cast<float>(totalLfoW) * 0.36f);
        const int midColW   = static_cast<int>(static_cast<float>(totalLfoW) * 0.25f);

        auto lfoLeftCol  = lfoBox.removeFromLeft(leftColW);
        lfoBox.removeFromLeft(4);
        auto lfoMidCol   = lfoBox.removeFromLeft(midColW);
        lfoBox.removeFromLeft(4);
        auto lfoRightCol = lfoBox;

        // Left: LFO Rate Knob + Wave & Div Selectors
        const int rateH = std::max(78, lfoLeftCol.getHeight() - 48);
        placeKnob(lfoLeftCol.removeFromTop(rateH), lfoRateSliders[idx], lfoRateLabels[idx], 13, 64);
        lfoLeftCol.removeFromTop(3);
        lfoWaveBoxes[idx].setBounds(lfoLeftCol.removeFromTop(21));
        lfoLeftCol.removeFromTop(3);
        lfoDivBoxes[idx].setBounds(lfoLeftCol.removeFromTop(21));

        // Center: Tightly Stacked Contour & Keytrk Knobs
        if (selectedLfoTab < 2) {
            const auto ti2Idx = static_cast<size_t>(selectedLfoTab);
            const int halfK = (lfoMidCol.getHeight() - 2) / 2;
            placeKnob(lfoMidCol.removeFromTop(halfK), lfoContourSliders[ti2Idx],   lfoContourLabels[ti2Idx],   13, 46);
            lfoMidCol.removeFromTop(2);
            placeKnob(lfoMidCol,                      lfoKeyfollowSliders[ti2Idx], lfoKeyfollowLabels[ti2Idx], 13, 46);
        }

        // Right: Compact Live Active-LFO Scope on Top + Stacked Controls Below
        const int scopeH = std::min(68, static_cast<int>(static_cast<float>(lfoRightCol.getHeight()) * 0.38f));
        singleLfoScope.setBounds(lfoRightCol.removeFromTop(scopeH));
        lfoRightCol.removeFromTop(4);

        const int numBtns = (selectedLfoTab < 2) ? 3 : 2;
        const int btnGap  = 3;
        const int maxBtnH = (lfoRightCol.getHeight() - (numBtns - 1) * btnGap) / numBtns;
        const int btnH    = std::clamp(maxBtnH, 20, 26);
        const int stackH  = numBtns * btnH + (numBtns - 1) * btnGap;
        auto btnArea = lfoRightCol.withSizeKeepingCentre(lfoRightCol.getWidth(),
                                                         std::min(lfoRightCol.getHeight(), stackH));

        lfoSyncToggles[idx].setBounds(btnArea.removeFromTop(btnH));
        btnArea.removeFromTop(btnGap);
        lfoRetrigToggles[idx].setBounds(btnArea.removeFromTop(btnH));

        if (selectedLfoTab < 2) {
            const auto ti2Idx = static_cast<size_t>(selectedLfoTab);
            btnArea.removeFromTop(btnGap);
            lfoTi2ModeBoxes[ti2Idx].setBounds(btnArea.removeFromTop(btnH));
        }
    }

    // =====================================================================
    // COLUMN 04 LAYOUT: TABBED FX, SMALLER DRIFT KNOBS & LARGEST MASTER GAIN
    // =====================================================================
    {
        auto inner = col4.withTrimmedTop(24).reduced(6, 6);

        stereoMeter.setBounds(inner.removeFromRight(22));
        grBarBounds = inner.removeFromRight(10).expanded(2, 2);

        constexpr int cardGap = 4;
        const int availH = inner.getHeight() - cardGap * 4;
        const int card1H = static_cast<int>(static_cast<float>(availH) * 0.18f);
        const int card2H = static_cast<int>(static_cast<float>(availH) * 0.21f);
        const int card3H = static_cast<int>(static_cast<float>(availH) * 0.24f);
        const int card4H = static_cast<int>(static_cast<float>(availH) * 0.17f);

        // Sub-Card 1: CHORUS / PHASER
        auto c1 = inner.removeFromTop(card1H).reduced(4, 3);
        auto c1Tabs = c1.removeFromTop(18);
        chorusTabBtn.setBounds(c1Tabs.removeFromLeft(c1Tabs.getWidth() / 2).reduced(1, 0));
        phaserTabBtn.setBounds(c1Tabs.reduced(1, 0));
        c1.removeFromTop(2);

        if (modFxTab == 0) {
            const int w3 = c1.getWidth() / 3;
            placeKnob(c1.removeFromLeft(w3), chorusMixSlider,   chorusMixLabel,   13, 46);
            placeKnob(c1.removeFromLeft(w3), chorusRateSlider,  chorusRateLabel,  13, 46);
            placeKnob(c1,                    chorusDepthSlider, chorusDepthLabel, 13, 46);
        } else {
            const int w4 = c1.getWidth() / 4;
            placeKnob(c1.removeFromLeft(w4), phaserMixSlider,      phaserMixLabel,      13, 38);
            placeKnob(c1.removeFromLeft(w4), phaserRateSlider,     phaserRateLabel,     13, 38);
            placeKnob(c1.removeFromLeft(w4), phaserDepthSlider,    phaserDepthLabel,    13, 38);
            placeKnob(c1,                    phaserFeedbackSlider, phaserFeedbackLabel, 13, 38);
        }
        inner.removeFromTop(cardGap);

        // Sub-Card 2: TAPE DELAY (with Clock Div & 200% Self-Oscillation) / REVERB
        auto c2 = inner.removeFromTop(card2H).reduced(4, 3);
        auto c2Tabs = c2.removeFromTop(18);
        delayTabBtn .setBounds(c2Tabs.removeFromLeft(c2Tabs.getWidth() / 2).reduced(1, 0));
        reverbTabBtn.setBounds(c2Tabs.reduced(1, 0));
        c2.removeFromTop(2);

        if (timeFxTab == 0) {
            auto dTop = c2.removeFromTop(19);
            delayTapeModeBox.setBounds(dTop.removeFromLeft(static_cast<int>(dTop.getWidth() * 0.58f)).reduced(1, 0));
            delayClockDivBox.setBounds(dTop.reduced(1, 0));
            c2.removeFromTop(2);
            const int w4 = c2.getWidth() / 4;
            placeKnob(c2.removeFromLeft(w4), delayMixSlider,         delayMixLabel,         13, 38);
            placeKnob(c2.removeFromLeft(w4), delayTimeSlider,        delayTimeLabel,        13, 38);
            placeKnob(c2.removeFromLeft(w4), delayFeedbackSlider,    delayFeedbackLabel,    13, 38);
            placeKnob(c2,                    delayTapeFdbk200Slider, delayTapeFdbk200Label, 13, 38);
        } else {
            const int w4 = c2.getWidth() / 4;
            placeKnob(c2.removeFromLeft(w4), reverbMixSlider,   reverbMixLabel,   13, 42);
            placeKnob(c2.removeFromLeft(w4), reverbDecaySlider, reverbDecayLabel, 13, 42);
            placeKnob(c2.removeFromLeft(w4), reverbSizeSlider,  reverbSizeLabel,  13, 42);
            placeKnob(c2,                    reverbDampSlider,  reverbDampLabel,  13, 42);
        }
        inner.removeFromTop(cardGap);

        // Sub-Card 3: VIRUS DISTORTION / ANALOG BOOST & 3-BAND PARAMETRIC EQ
        auto c3 = inner.removeFromTop(card3H).reduced(4, 3);
        auto c3Tabs = c3.removeFromTop(18);
        distTabBtn.setBounds(c3Tabs.removeFromLeft(c3Tabs.getWidth() / 2).reduced(1, 0));
        eqTabBtn  .setBounds(c3Tabs.reduced(1, 0));
        c3.removeFromTop(2);

        if (toneFxTab == 0) {
            distTypeBox.setBounds(c3.removeFromTop(19).reduced(1, 0));
            c3.removeFromTop(3);
            const int w3 = c3.getWidth() / 3;
            placeKnob(c3.removeFromLeft(w3), distIntensitySlider,   distIntensityLabel,   13, 46);
            placeKnob(c3.removeFromLeft(w3), analogBoostSlider,     analogBoostLabel,     13, 46);
            placeKnob(c3,                    analogBoostTuneSlider, analogBoostTuneLabel, 13, 46);
        } else {
            const int halfH = c3.getHeight() / 2;
            auto eqTop = c3.removeFromTop(halfH);
            const int w3 = eqTop.getWidth() / 3;
            placeKnob(eqTop.removeFromLeft(w3), eqLowGainSlider,  eqLowGainLabel,  12, 34);
            placeKnob(eqTop.removeFromLeft(w3), eqMidGainSlider,  eqMidGainLabel,  12, 34);
            placeKnob(eqTop,                    eqHighGainSlider, eqHighGainLabel, 12, 34);

            auto eqBot = c3;
            const int w4 = eqBot.getWidth() / 4;
            placeKnob(eqBot.removeFromLeft(w4), eqLowFreqSlider,  eqLowFreqLabel,  12, 32);
            placeKnob(eqBot.removeFromLeft(w4), eqMidFreqSlider,  eqMidFreqLabel,  12, 32);
            placeKnob(eqBot.removeFromLeft(w4), eqMidQSlider,     eqMidQLabel,     12, 32);
            placeKnob(eqBot,                    eqHighFreqSlider, eqHighFreqLabel, 12, 32);
        }
        inner.removeFromTop(cardGap);

        // Sub-Card 4: DRIFT / GLUE & LIMITER
        auto c4 = inner.removeFromTop(card4H).reduced(4, 3);
        auto c4Tabs = c4.removeFromTop(18);
        driftTabBtn.setBounds(c4Tabs.removeFromLeft(c4Tabs.getWidth() / 2).reduced(1, 0));
        glueTabBtn .setBounds(c4Tabs.reduced(1, 0));
        c4.removeFromTop(2);

        if (dynFxTab == 0) {
            const int w2 = c4.getWidth() / 2;
            placeKnob(c4.removeFromLeft(w2), vintageSlider, vintageLabel, 13, 48);
            placeKnob(c4,                    spreadSlider,  spreadLabel,  13, 48);
        } else {
            const int w4 = c4.getWidth() / 4;
            placeKnob(c4.removeFromLeft(w4), glueThreshSlider,     glueThreshLabel,     12, 36);
            placeKnob(c4.removeFromLeft(w4), glueRatioSlider,      glueRatioLabel,      12, 36);
            placeKnob(c4.removeFromLeft(w4), glueMakeupSlider,     glueMakeupLabel,     12, 36);
            placeKnob(c4,                    limiterCeilingSlider, limiterCeilingLabel, 12, 36);
        }
        inner.removeFromTop(cardGap);

        // Sub-Card 5: Compact Master Output (Quantize, Master Gain & Gain Reduction Readout)
        auto c5 = inner.withTrimmedTop(13).reduced(6, 2);
        auto qRow = c5.removeFromTop(19);
        knobQuantizeLabel.setBounds(qRow.removeFromLeft(58));
        knobQuantizeBox.setBounds(qRow);
        c5.removeFromTop(2);
        grReadoutLabel.setBounds(c5.removeFromBottom(13));
        placeKnob(c5, masterGainSlider, masterGainLabel, 12, 68);
    }
}