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

    // Row 1: Oscillators & Sub
    configureKnob(wavePosSlider,      wavePosLabel,      "WAVE POS");
    configureKnob(unisonDetuneSlider, unisonDetuneLabel, "DETUNE");
    configureKnob(osc2MixSlider,      osc2MixLabel,      "OSC 2 MIX");
    configureKnob(osc2SemiSlider,     osc2SemiLabel,     "OSC 2 SEMI");
    configureKnob(osc3MixSlider,      osc3MixLabel,      "OSC 3 MIX");
    configureKnob(subMixSlider,       subMixLabel,       "SUB LEVEL");

    // Row 2: Dual ZDF Filters
    configureKnob(f1CutoffSlider,     f1CutoffLabel,     "F1 CUTOFF");
    configureKnob(f1ResSlider,        f1ResLabel,        "F1 RES");
    configureKnob(f1EnvAmtSlider,     f1EnvAmtLabel,     "F1 ENV AMT");
    configureKnob(f1DriveSlider,      f1DriveLabel,      "F1 DRIVE");
    configureKnob(semMorphSlider,     semMorphLabel,     "SEM MORPH");
    configureKnob(f2CutoffSlider,     f2CutoffLabel,     "F2 CUTOFF");

    // Row 3: Analog Vintage Drift & Master FX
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

    refreshWaveformMenu();
    setSize(1060, 640);
}

HyperION16AudioProcessorEditor::~HyperION16AudioProcessorEditor() {
    setLookAndFeel(nullptr);
}

void HyperION16AudioProcessorEditor::configureKnob(juce::Slider& slider, juce::Label& label, const juce::String& text) {
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 16);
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

    // Subtle horizontal dividers between Oscillator, Filter, and Drift/FX rows
    g.setColour(juce::Colour(0xff2b303c));
    g.drawHorizontalLine(368, 48.0f, static_cast<float>(getWidth()) - 48.0f);
    g.drawHorizontalLine(496, 48.0f, static_cast<float>(getWidth()) - 48.0f);
}

void HyperION16AudioProcessorEditor::resized() {
    auto inner = getLocalBounds().reduced(44, 14);
    inner.removeFromTop(48); // Header space

    // Selector Bar: 6 ComboBoxes + Load WAV button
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

    // Live Wavetable Scope
    waveScope.setBounds(inner.removeFromTop(104).reduced(3, 0));
    inner.removeFromTop(10);

    // 3 rows x 6 rotary knobs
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
}
