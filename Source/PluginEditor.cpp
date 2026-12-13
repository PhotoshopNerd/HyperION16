#include "PluginEditor.h"

namespace {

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
    setLookAndFeel(&lookAndFeel);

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

    auto populateFilterMenusForBank = [this](int bankIdx) {
        const auto prevF1ParamIdx = static_cast<int>(audioProcessor.apvts.getRawParameterValue("filter1Model")->load());
        const auto prevF2ParamIdx = static_cast<int>(audioProcessor.apvts.getRawParameterValue("filter2Mode")->load());

        // Detach ComboBoxParameterAttachments while rebuilding items so ComboBox item IDs
        // map cleanly back to canonical APVTS indices.
        f1ModelAtt.reset();
        f2ModeAtt.reset();

        f1ModelBox.clear(juce::dontSendNotification);
        const auto f1Choices = Redtails::Synth::getFilter1ChoicesPrioritizedForBank(bankIdx);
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
                    param->setValueNotifyingHost(param->convertTo0to1(static_cast<float>(targetIdx)));
                }
            }
        };

        f2ModeBox.clear(juce::dontSendNotification);
        const auto f2Choices = Redtails::Synth::getFilter2ChoicesPrioritizedForBank(bankIdx);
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
                    param->setValueNotifyingHost(param->convertTo0to1(static_cast<float>(targetIdx)));
                }
            }
        };
    };

    setupCombo(f1ModelBox, f1ModelLabel, "F1 MODEL");
    setupCombo(f2ModeBox, f2ModeLabel, "F2 MODE");

    const int initBankIdx = static_cast<int>(audioProcessor.apvts.getRawParameterValue("osc1Bank")->load());
    populateFilterMenusForBank(initBankIdx);

    const auto prevBankOnChange = bankBox.onChange;
    bankBox.onChange = [this, populateFilterMenusForBank, prevBankOnChange] {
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
        const bool isTertiary  = (i >= 8);
        configureKnob(envSliders[idx], envLabels[idx], kEnvShortNames[i % 4], isSecondary);
        if (isTertiary)
            envSliders[idx].getProperties().set("tertiaryAccent", true);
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
    // COLUMN 04: TABBED FX RACK, ANALOG DRIFT, MASTER DYNAMICS & METERS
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

    // Card 2: Delay & Reverb
    configureKnob(delayMixSlider,      delayMixLabel,      "MIX",      false);
    configureKnob(delayTimeSlider,     delayTimeLabel,     "TIME",     false);
    configureKnob(delayFeedbackSlider, delayFeedbackLabel, "FEEDBACK", false);

    configureKnob(reverbMixSlider,   reverbMixLabel,   "MIX",     true);
    configureKnob(reverbDecaySlider, reverbDecayLabel, "DECAY",   true);
    configureKnob(reverbSizeSlider,  reverbSizeLabel,  "SIZE",    true);
    configureKnob(reverbDampSlider,  reverbDampLabel,  "DAMPING", true);

    // Card 3: Analog Drift & Mastering Glue / Limiter
    configureKnob(vintageSlider, vintageLabel, "VINTAGE DRIFT", false);
    configureKnob(spreadSlider,  spreadLabel,  "VOICE SPREAD",  false);

    configureKnob(glueThreshSlider,     glueThreshLabel,     "GLUE THR", true);
    configureKnob(glueRatioSlider,      glueRatioLabel,      "RATIO",    true);
    configureKnob(glueMakeupSlider,     glueMakeupLabel,     "MAKEUP",   true);
    configureKnob(limiterCeilingSlider, limiterCeilingLabel, "CEILING",  true);

    // Card 4: Master Gain & Gain Reduction Readout
    configureKnob(masterGainSlider, masterGainLabel, "MASTER GAIN", false);

    grReadoutLabel.setText("GR: 0.0 dB", juce::dontSendNotification);
    grReadoutLabel.setFont(juce::FontOptions(9.5f, juce::Font::bold));
    grReadoutLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(grReadoutLabel);

    chorusMixAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "chorusMix",      chorusMixSlider);
    chorusRateAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "chorusRate",     chorusRateSlider);
    chorusDepthAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "chorusDepth",    chorusDepthSlider);

    phaserMixAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "phaserMix",      phaserMixSlider);
    phaserRateAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "phaserRate",     phaserRateSlider);
    phaserDepthAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "phaserDepth",    phaserDepthSlider);
    phaserFeedbackAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "phaserFeedback", phaserFeedbackSlider);

    delayMixAtt       = std::make_unique<SliderAtt>(audioProcessor.apvts, "delayMix",       delayMixSlider);
    delayTimeAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "delayTime",      delayTimeSlider);
    delayFeedbackAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, "delayFeedback",  delayFeedbackSlider);

    reverbMixAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "reverbMix",      reverbMixSlider);
    reverbDecayAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "reverbDecay",    reverbDecaySlider);
    reverbSizeAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "reverbSize",     reverbSizeSlider);
    reverbDampAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "reverbDamp",     reverbDampSlider);

    vintageAtt        = std::make_unique<SliderAtt>(audioProcessor.apvts, "vintageDrift",   vintageSlider);
    spreadAtt         = std::make_unique<SliderAtt>(audioProcessor.apvts, "voiceSpread",    spreadSlider);

    glueThreshAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "glueThresh",     glueThreshSlider);
    glueRatioAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "glueRatio",      glueRatioSlider);
    glueMakeupAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "glueMakeup",     glueMakeupSlider);
    limiterCeilingAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "limiterCeiling", limiterCeilingSlider);

    masterGainAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "masterGain",     masterGainSlider);

    addAndMakeVisible(stereoMeter);

    // =====================================================================
    // MODULATION MATRIX OVERLAY (16 SLOTS — 23 DESTINATIONS)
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
        "LFO 1 Rate", "LFO 2 Rate", "Chorus Mix", "Delay Mix",
        "Phaser Mix", "Reverb Mix", "Master Gain"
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
    syncHeaderLabelColours();

    refreshWaveformMenu();
    setSelectedLfoTab(0);
    setModFxTab(0);
    setTimeFxTab(0);
    setDynFxTab(0);
    setActiveView(ActiveView::SignalFlow);

    // Extended height (+60 px) to give larger knob labels and 3D drop shadows comfortable breathing room
    setSize(1340, 810);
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

void HyperION16AudioProcessorEditor::timerCallback() {
    // Advance Chroma Flow slow hue cycle if active (requires full chassis repaint)
    const bool isChromaFlow = (themeEngine.getThemeId() == Redtails::UI::CyberThemeId::ChromaFlow);
    if (isChromaFlow) {
        themeEngine.advance(1.0 / 30.0);
        lookAndFeel.syncColours();
        syncHeaderLabelColours();
    }

    // Sync active preset display if changed by host automation / state restore
    const auto activeName = audioProcessor.getActivePresetName();
    if (activeName.isNotEmpty() && presetBox.getText() != activeName) {
        refreshPresetMenu();
    }

    // Update dual filter routing button highlights only when changed
    const int routing = static_cast<int>(audioProcessor.apvts.getRawParameterValue("filterRouting")->load());
    if (routing != lastFilterRouting) {
        lastFilterRouting = routing;
        routeSerialBtn.setToggleState(routing == 0, juce::dontSendNotification);
        routeParallelBtn.setToggleState(routing == 1, juce::dontSendNotification);
        routeSplitBtn.setToggleState(routing == 2, juce::dontSendNotification);
    }

    // Update stereo peak meter (only repaint meter strip while signal or decay tail is active)
    const float peakL = audioProcessor.getOutputPeakLeft();
    const float peakR = audioProcessor.getOutputPeakRight();
    stereoMeter.setLevels(peakL, peakR);
    if (peakL > 1.0e-4f || peakR > 1.0e-4f)
        meterDecayTicks = 45;

    // Update master gain reduction readout & 6 px GR bar only when value changes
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

    // Dirty-check each scope's parameters and repaint only the scope that changed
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
    static constexpr const char* kEnvLfoKeys[15] = {
        "env1A", "env1D", "env1S", "env1R",
        "env2A", "env2D", "env2S", "env2R",
        "env3A", "env3D", "env3S", "env3R",
        "lfo1Wave", "lfo2Wave", "lfo3Wave"
    };
    for (int i = 0; i < 15; ++i)
        envLfoHash += audioProcessor.apvts.getRawParameterValue(kEnvLfoKeys[i])->load() * static_cast<float>(i + 3);
    if (std::abs(envLfoHash - lastEnvLfoHash) > 1.0e-4f) {
        lastEnvLfoHash = envLfoHash;
        envLfoScope.repaint();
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

    // Column 04 (Tabbed Sub-Cards & Master Output)
    chorusTabBtn.setVisible(showMain);
    phaserTabBtn.setVisible(showMain);
    delayTabBtn.setVisible(showMain);
    reverbTabBtn.setVisible(showMain);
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
    delayMixSlider.setVisible(showDelay);        delayMixLabel.setVisible(showDelay);
    delayTimeSlider.setVisible(showDelay);       delayTimeLabel.setVisible(showDelay);
    delayFeedbackSlider.setVisible(showDelay);   delayFeedbackLabel.setVisible(showDelay);
    reverbMixSlider.setVisible(showReverb);      reverbMixLabel.setVisible(showReverb);
    reverbDecaySlider.setVisible(showReverb);    reverbDecayLabel.setVisible(showReverb);
    reverbSizeSlider.setVisible(showReverb);     reverbSizeLabel.setVisible(showReverb);
    reverbDampSlider.setVisible(showReverb);     reverbDampLabel.setVisible(showReverb);

    const bool showDrift = showMain && (dynFxTab == 0);
    const bool showGlue  = showMain && (dynFxTab == 1);
    vintageSlider.setVisible(showDrift);         vintageLabel.setVisible(showDrift);
    spreadSlider.setVisible(showDrift);          spreadLabel.setVisible(showDrift);
    glueThreshSlider.setVisible(showGlue);       glueThreshLabel.setVisible(showGlue);
    glueRatioSlider.setVisible(showGlue);        glueRatioLabel.setVisible(showGlue);
    glueMakeupSlider.setVisible(showGlue);       glueMakeupLabel.setVisible(showGlue);
    limiterCeilingSlider.setVisible(showGlue);   limiterCeilingLabel.setVisible(showGlue);

    masterGainSlider.setVisible(showMain);
    masterGainLabel.setVisible(showMain);
    grReadoutLabel.setVisible(showMain);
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

    delayMixSlider.setVisible(showDelay);        delayMixLabel.setVisible(showDelay);
    delayTimeSlider.setVisible(showDelay);       delayTimeLabel.setVisible(showDelay);
    delayFeedbackSlider.setVisible(showDelay);   delayFeedbackLabel.setVisible(showDelay);

    reverbMixSlider.setVisible(showReverb);      reverbMixLabel.setVisible(showReverb);
    reverbDecaySlider.setVisible(showReverb);    reverbDecayLabel.setVisible(showReverb);
    reverbSizeSlider.setVisible(showReverb);     reverbSizeLabel.setVisible(showReverb);
    reverbDampSlider.setVisible(showReverb);     reverbDampLabel.setVisible(showReverb);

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

    label.setText(text, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setFont(juce::FontOptions(10.2f, juce::Font::bold));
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
        themeParam->setValueNotifyingHost(norm);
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

    // HYPERION16 Glowing Title & Status Pill
    auto titleBox = headerArea.reduced(10.0f, 4.0f).removeFromLeft(288.0f);
    g.setColour(pal.accentPrimary.withAlpha(0.28f));
    g.setFont(juce::FontOptions(21.0f, juce::Font::bold));
    g.drawText("HYPERION16", titleBox.withTrimmedTop(0.0f).removeFromTop(22.0f).translated(1.0f, 1.0f), juce::Justification::centredLeft);

    g.setColour(pal.accentPrimary);
    g.drawText("HYPERION16", titleBox.removeFromTop(22.0f), juce::Justification::centredLeft);

    g.setColour(pal.textMuted);
    g.setFont(juce::FontOptions(8.5f, juce::Font::bold));
    g.drawText("HYPERANALOG SYNTHESIZER // v0.6.0", titleBox.removeFromTop(11.0f), juce::Justification::centredLeft);

    // Neon Status Pill
    auto pill = titleBox.withTrimmedTop(1.0f).removeFromLeft(268.0f);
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
            innerCol.removeFromTop(168.0f);
            auto drawRowTag = [&](juce::Rectangle<float> r, const juce::String& tag, juce::Colour col) {
                drawRecessedSubCard(g, r, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
                g.setColour(col);
                g.setFont(juce::FontOptions(8.8f, juce::Font::bold));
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
            innerCol.removeFromTop(160.0f);
            const float f1H = innerCol.getHeight() * 0.56f;
            auto f1Card = innerCol.removeFromTop(f1H);
            drawRecessedSubCard(g, f1Card, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
            g.setColour(pal.accentPrimary);
            g.setFont(juce::FontOptions(9.2f, juce::Font::bold));
            g.drawText("FILTER 1", f1Card.reduced(6.0f, 4.0f).removeFromTop(14.0f), juce::Justification::centredLeft);

            innerCol.removeFromTop(6.0f);
            drawRecessedSubCard(g, innerCol, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
            g.setColour(pal.accentSecondary);
            g.drawText("FILTER 2", innerCol.reduced(6.0f, 4.0f).removeFromTop(14.0f), juce::Justification::centredLeft);
        } else if (c == 2) {
            innerCol.removeFromTop(128.0f);
            const float eH = 98.0f;
            const char* eTags[3] = { "ENV 1\n(AMP)", "ENV 2\n(FLT)", "ENV 3\n(MOD)" };
            for (int e = 0; e < 3; ++e) {
                auto eCard = innerCol.removeFromTop(eH);
                drawRecessedSubCard(g, eCard, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
                const auto envCol = (e == 0) ? pal.accentPrimary
                                             : ((e == 1) ? pal.accentSecondary : pal.accentTertiary);
                g.setColour(envCol);
                g.setFont(juce::FontOptions(8.8f, juce::Font::bold));
                g.drawFittedText(eTags[e], eCard.reduced(4.0f, 4.0f).removeFromLeft(42.0f).toNearestInt(),
                                 juce::Justification::centred, 2);
                innerCol.removeFromTop(4.0f);
            }
            drawRecessedSubCard(g, innerCol, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
        } else if (c == 3) {
            // 4 tabbed sub-cards next to slim 6 px GR bar + 22 px stereo level meter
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
            constexpr float cardGap = 5.0f;
            const float availH = leftSub.getHeight() - cardGap * 3.0f;
            const float card1H = availH * 0.24f;
            const float card2H = availH * 0.24f;
            const float card3H = availH * 0.29f;

            auto c1 = leftSub.removeFromTop(card1H);
            drawRecessedSubCard(g, c1, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
            leftSub.removeFromTop(cardGap);

            auto c2 = leftSub.removeFromTop(card2H);
            drawRecessedSubCard(g, c2, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
            leftSub.removeFromTop(cardGap);

            auto c3 = leftSub.removeFromTop(card3H);
            drawRecessedSubCard(g, c3, 4.0f, pal.subCardBg.withAlpha(0.88f), pal.borderSubtle);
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
    header.removeFromLeft(292); // Title & status pill

    // View Switcher Buttons (Synth / Matrix / Presets / Multi 16 / Arp 32)
    auto viewArea = header.removeFromLeft(340).reduced(2, 6);
    const int vBtnW = viewArea.getWidth() / 5;
    synthViewBtn .setBounds(viewArea.removeFromLeft(vBtnW).reduced(1, 0));
    matrixViewBtn.setBounds(viewArea.removeFromLeft(vBtnW).reduced(1, 0));
    presetViewBtn.setBounds(viewArea.removeFromLeft(vBtnW).reduced(1, 0));
    multiViewBtn .setBounds(viewArea.removeFromLeft(vBtnW).reduced(1, 0));
    arpViewBtn   .setBounds(viewArea.reduced(1, 0));

    // Bank-Aware Preset & Patch Translator Browser
    auto presetArea = header.removeFromLeft(264).reduced(4, 1);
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
    auto themeArea = header.removeFromLeft(166).reduced(4, 1);
    auto themeTop = themeArea.removeFromTop(16);
    autoThemeToggle.setBounds(themeTop.removeFromRight(46).reduced(1, 0));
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

    // If Mod Matrix Overlay is active, lay out the 16 slots across 2 columns
    if (activeView == ActiveView::ModMatrix) {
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
    const int wCol1 = static_cast<int>(static_cast<float>(totalW) * 0.30f);
    const int wCol2 = static_cast<int>(static_cast<float>(totalW) * 0.25f);
    const int wCol3 = static_cast<int>(static_cast<float>(totalW) * 0.27f);

    auto col1 = bounds.removeFromLeft(wCol1);
    bounds.removeFromLeft(gap);
    auto col2 = bounds.removeFromLeft(wCol2);
    bounds.removeFromLeft(gap);
    auto col3 = bounds.removeFromLeft(wCol3);
    bounds.removeFromLeft(gap);
    auto col4 = bounds;

    auto placeKnob = [](juce::Rectangle<int> cell, juce::Slider& s, juce::Label& l, int labelH = 15) {
        l.setBounds(cell.removeFromTop(labelH));
        s.setBounds(cell.reduced(2, 1));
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
            l.setBounds(s.removeFromTop(13));
            b.setBounds(s.removeFromTop(22));
        };
        placeCb(bankBox,   bankLabel,   cbW);
        placeCb(waveBox,   waveLabel,   cbW);
        placeCb(unisonBox, unisonLabel, cbW);
        auto bSlot = selRow.reduced(2, 0);
        bSlot.removeFromTop(13);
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

        // Row B: Osc 2 Wave, Mix, Semi, Fine
        auto rB = inner.removeFromTop(rowH).withTrimmedLeft(54).reduced(2, 2);
        const int w4 = rB.getWidth() / 4;
        {
            auto o2WaveSlot = rB.removeFromLeft(w4).reduced(2, 6);
            osc2WaveLabel.setBounds(o2WaveSlot.removeFromTop(13));
            osc2WaveBox.setBounds(o2WaveSlot.removeFromTop(22));
        }
        placeKnob(rB.removeFromLeft(w4), osc2MixSlider,  osc2MixLabel);
        placeKnob(rB.removeFromLeft(w4), osc2SemiSlider, osc2SemiLabel);
        placeKnob(rB,                    osc2FineSlider, osc2FineLabel);
        inner.removeFromTop(4);

        // Row C: Osc 3 Wave, Mix, Semi, Fine
        auto rC = inner.removeFromTop(rowH).withTrimmedLeft(54).reduced(2, 2);
        {
            auto o3WaveSlot = rC.removeFromLeft(w4).reduced(2, 6);
            osc3WaveLabel.setBounds(o3WaveSlot.removeFromTop(13));
            osc3WaveBox.setBounds(o3WaveSlot.removeFromTop(22));
        }
        placeKnob(rC.removeFromLeft(w4), osc3MixSlider,  osc3MixLabel);
        placeKnob(rC.removeFromLeft(w4), osc3SemiSlider, osc3SemiLabel);
        placeKnob(rC,                    osc3FineSlider, osc3FineLabel);
        inner.removeFromTop(4);

        // Row D: Sub Level, Sub Shape, Noise Level, Noise Color
        auto rD = inner.removeFromTop(rowH).withTrimmedLeft(54).reduced(2, 2);
        placeKnob(rD.removeFromLeft(w4), subMixSlider, subMixLabel);
        auto subShSlot = rD.removeFromLeft(w4).reduced(2, 6);
        subShapeLabel.setBounds(subShSlot.removeFromTop(13));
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
        const int f1H = static_cast<int>(static_cast<float>(inner.getHeight()) * 0.56f);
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

        const int eH = 98;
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
        auto rateSlot = lfoBox.removeFromLeft(84);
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
    // COLUMN 04 LAYOUT: TABBED FX SUB-CARDS, MASTER GAIN, GR & STEREO METERS
    // =====================================================================
    {
        auto inner = col4.withTrimmedTop(24).reduced(6, 6);

        // Right strip: 22 px stereoMeter + 10 px reserved for 6 px GR bar & gap
        stereoMeter.setBounds(inner.removeFromRight(22));
        grBarBounds = inner.removeFromRight(10).expanded(2, 2);

        constexpr int cardGap = 5;
        const int availH = inner.getHeight() - cardGap * 3;
        const int card1H = static_cast<int>(static_cast<float>(availH) * 0.24f);
        const int card2H = static_cast<int>(static_cast<float>(availH) * 0.24f);
        const int card3H = static_cast<int>(static_cast<float>(availH) * 0.29f);

        // Sub-Card 1: CHORUS / PHASER
        auto c1 = inner.removeFromTop(card1H).reduced(4, 4);
        auto c1Tabs = c1.removeFromTop(20);
        chorusTabBtn.setBounds(c1Tabs.removeFromLeft(c1Tabs.getWidth() / 2).reduced(1, 0));
        phaserTabBtn.setBounds(c1Tabs.reduced(1, 0));
        c1.removeFromTop(3);

        if (modFxTab == 0) {
            const int w3 = c1.getWidth() / 3;
            placeKnob(c1.removeFromLeft(w3), chorusMixSlider,   chorusMixLabel,   14);
            placeKnob(c1.removeFromLeft(w3), chorusRateSlider,  chorusRateLabel,  14);
            placeKnob(c1,                    chorusDepthSlider, chorusDepthLabel, 14);
        } else {
            const int w4 = c1.getWidth() / 4;
            placeKnob(c1.removeFromLeft(w4), phaserMixSlider,      phaserMixLabel,      14);
            placeKnob(c1.removeFromLeft(w4), phaserRateSlider,     phaserRateLabel,     14);
            placeKnob(c1.removeFromLeft(w4), phaserDepthSlider,    phaserDepthLabel,    14);
            placeKnob(c1,                    phaserFeedbackSlider, phaserFeedbackLabel, 14);
        }
        inner.removeFromTop(cardGap);

        // Sub-Card 2: DELAY / REVERB
        auto c2 = inner.removeFromTop(card2H).reduced(4, 4);
        auto c2Tabs = c2.removeFromTop(20);
        delayTabBtn .setBounds(c2Tabs.removeFromLeft(c2Tabs.getWidth() / 2).reduced(1, 0));
        reverbTabBtn.setBounds(c2Tabs.reduced(1, 0));
        c2.removeFromTop(3);

        if (timeFxTab == 0) {
            const int w3 = c2.getWidth() / 3;
            placeKnob(c2.removeFromLeft(w3), delayMixSlider,      delayMixLabel,      14);
            placeKnob(c2.removeFromLeft(w3), delayTimeSlider,     delayTimeLabel,     14);
            placeKnob(c2,                    delayFeedbackSlider, delayFeedbackLabel, 14);
        } else {
            const int w4 = c2.getWidth() / 4;
            placeKnob(c2.removeFromLeft(w4), reverbMixSlider,   reverbMixLabel,   14);
            placeKnob(c2.removeFromLeft(w4), reverbDecaySlider, reverbDecayLabel, 14);
            placeKnob(c2.removeFromLeft(w4), reverbSizeSlider,  reverbSizeLabel,  14);
            placeKnob(c2,                    reverbDampSlider,  reverbDampLabel,  14);
        }
        inner.removeFromTop(cardGap);

        // Sub-Card 3: DRIFT / GLUE & LIMITER
        auto c3 = inner.removeFromTop(card3H).reduced(4, 4);
        auto c3Tabs = c3.removeFromTop(20);
        driftTabBtn.setBounds(c3Tabs.removeFromLeft(c3Tabs.getWidth() / 2).reduced(1, 0));
        glueTabBtn .setBounds(c3Tabs.reduced(1, 0));
        c3.removeFromTop(3);

        if (dynFxTab == 0) {
            const int w2 = c3.getWidth() / 2;
            placeKnob(c3.removeFromLeft(w2), vintageSlider, vintageLabel, 15);
            placeKnob(c3,                    spreadSlider,  spreadLabel,  15);
        } else {
            const int halfH = c3.getHeight() / 2;
            auto topRow = c3.removeFromTop(halfH);
            const int w2 = topRow.getWidth() / 2;
            placeKnob(topRow.removeFromLeft(w2), glueThreshSlider, glueThreshLabel, 13);
            placeKnob(topRow,                    glueRatioSlider,  glueRatioLabel,  13);

            auto botRow = c3;
            placeKnob(botRow.removeFromLeft(w2), glueMakeupSlider,     glueMakeupLabel,     13);
            placeKnob(botRow,                    limiterCeilingSlider, limiterCeilingLabel, 13);
        }
        inner.removeFromTop(cardGap);

        // Sub-Card 4: Master Output Gain & Gain Reduction Readout
        auto c4 = inner.withTrimmedTop(14).reduced(6, 3);
        grReadoutLabel.setBounds(c4.removeFromBottom(14));
        placeKnob(c4, masterGainSlider, masterGainLabel, 15);
    }
}
