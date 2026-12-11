#include "PluginEditor.h"

namespace {
SingleSuite::PluginTheme makeSynthTheme() {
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
        const float ampScale = (bounds.getHeight() - 34.0f) * 0.46f;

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

        // Top badge showing active table name + frame count
        g.setColour(juce::Colour(0xffa8b0bf));
        g.setFont(juce::FontOptions(11.5f, juce::Font::bold));
        const juce::String info = activeTable->name.toUpperCase()
                                + "  [" + juce::String(activeTable->getNumFrames())
                                + (activeTable->getNumFrames() == 1 ? " CYCLE // 10 MIP BANDS]" : " FRAMES // 10 MIP BANDS]");
        g.drawText(info, bounds.reduced(12.0f, 6.0f).removeFromTop(16.0f), juce::Justification::centredLeft);
    }

    g.setColour(juce::Colour(0xff6c7486));
    g.setFont(juce::FontOptions(11.0f));
    g.drawText(statusBanner, bounds.reduced(12.0f, 5.0f).removeFromBottom(15.0f), juce::Justification::centredRight);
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
      lookAndFeel(makeSynthTheme()),
      waveScope(p)
{
    setLookAndFeel(&lookAndFeel);

    addAndMakeVisible(waveScope);
    waveScope.onCustomWavLoaded = [this] { refreshWaveformMenu(); };

    auto setupCombo = [this](juce::ComboBox& box, juce::Label& lbl, const juce::String& text) {
        addAndMakeVisible(box);
        lbl.setText(text, juce::dontSendNotification);
        lbl.setFont(juce::FontOptions(11.0f, juce::Font::bold));
        lbl.setColour(juce::Label::textColourId, juce::Colour(0xff9aa3b2));
        addAndMakeVisible(lbl);
    };

    setupCombo(bankBox, bankLabel, "SYNTH BANK");
    bankBox.addItemList({ "Virus TI", "Jupiter-8", "Sequential / OB", "Novation Peak", "Diva Circuit", "User Custom WAV" }, 1);
    bankBox.onChange = [this] { refreshWaveformMenu(); };

    setupCombo(waveBox, waveLabel, "RAW WAVEFORM");
    waveBox.addItemList({ "Wave 1", "Wave 2", "Wave 3", "Wave 4" }, 1);

    setupCombo(unisonBox, unisonLabel, "UNISON / HYPERSAW");
    unisonBox.addItemList({ "1 Voice", "3 Voices", "5 Voices", "7 HyperSaw" }, 1);

    addAndMakeVisible(loadWavButton);
    loadWavButton.onClick = [this] { openWavFileChooser(); };

    bankAtt   = std::make_unique<ComboAtt>(audioProcessor.apvts, "osc1Bank", bankBox);
    waveAtt   = std::make_unique<ComboAtt>(audioProcessor.apvts, "osc1Wave", waveBox);
    unisonAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, "unisonVoices", unisonBox);

    configureKnob(wavePosSlider,      wavePosLabel,      "WAVE POS");
    configureKnob(unisonDetuneSlider, unisonDetuneLabel, "DETUNE");
    configureKnob(osc2MixSlider,      osc2MixLabel,      "OSC 2 MIX");
    configureKnob(osc2SemiSlider,     osc2SemiLabel,     "OSC 2 SEMI");

    configureKnob(chorusMixSlider,    chorusMixLabel,    "CHORUS MIX");
    configureKnob(chorusRateSlider,   chorusRateLabel,   "CHORUS RATE");
    configureKnob(delayMixSlider,     delayMixLabel,     "DELAY MIX");
    configureKnob(masterGainSlider,   masterGainLabel,   "MASTER");

    wavePosAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "wavePos",      wavePosSlider);
    unisonDetuneAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "unisonDetune", unisonDetuneSlider);
    osc2MixAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc2Mix",      osc2MixSlider);
    osc2SemiAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "osc2Semi",     osc2SemiSlider);

    chorusMixAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "chorusMix",    chorusMixSlider);
    chorusRateAtt   = std::make_unique<SliderAtt>(audioProcessor.apvts, "chorusRate",   chorusRateSlider);
    delayMixAtt     = std::make_unique<SliderAtt>(audioProcessor.apvts, "delayMix",     delayMixSlider);
    masterGainAtt   = std::make_unique<SliderAtt>(audioProcessor.apvts, "masterGain",   masterGainSlider);

    refreshWaveformMenu();
    setSize(940, 560);
}

HyperION16AudioProcessorEditor::~HyperION16AudioProcessorEditor() {
    setLookAndFeel(nullptr);
}

void HyperION16AudioProcessorEditor::configureKnob(juce::Slider& slider, juce::Label& label, const juce::String& text) {
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 66, 17);
    addAndMakeVisible(slider);

    label.setText(text, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setFont(juce::FontOptions(11.5f, juce::Font::bold));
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
    lastBankIdx = bankIdx;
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

    auto header = bounds.reduced(22.0f, 14.0f).removeFromTop(48.0f);
    g.setColour(juce::Colours::white);
    g.setFont(juce::FontOptions(21.0f, juce::Font::bold));
    g.drawText(theme.pluginTitle, header.removeFromTop(26.0f), juce::Justification::centredLeft);

    g.setColour(theme.accentColor);
    g.setFont(juce::FontOptions(11.5f, juce::Font::bold));
    g.drawText(theme.pluginSubtitle, header, juce::Justification::centredLeft);

    // Subtle divider between Oscillator section (top knob row) and Master FX section (bottom knob row)
    g.setColour(juce::Colour(0xff2b303c));
    g.drawHorizontalLine(414, 52.0f, static_cast<float>(getWidth()) - 52.0f);
}

void HyperION16AudioProcessorEditor::resized() {
    auto inner = getLocalBounds().reduced(48, 16);
    inner.removeFromTop(54); // Header space

    // Top row: Bank / Waveform / Unison selectors + Load WAV button
    auto selectorRow = inner.removeFromTop(48);
    const int selW = (selectorRow.getWidth() - 160) / 3;

    auto placeCombo = [&](juce::ComboBox& box, juce::Label& lbl, int width) {
        auto slot = selectorRow.removeFromLeft(width).reduced(4, 0);
        lbl.setBounds(slot.removeFromTop(16));
        box.setBounds(slot.removeFromTop(28));
    };

    placeCombo(bankBox,   bankLabel,   selW);
    placeCombo(waveBox,   waveLabel,   selW);
    placeCombo(unisonBox, unisonLabel, selW);

    auto btnSlot = selectorRow.reduced(4, 0);
    btnSlot.removeFromTop(16);
    loadWavButton.setBounds(btnSlot.removeFromTop(28));

    inner.removeFromTop(8);

    // Live Wavetable Scope
    waveScope.setBounds(inner.removeFromTop(128).reduced(4, 0));
    inner.removeFromTop(12);

    // Two rows of 4 rotary knobs
    const int rowH = inner.getHeight() / 2;
    auto topKnobRow = inner.removeFromTop(rowH);
    auto botKnobRow = inner;

    auto placeKnob = [](juce::Rectangle<int> row, juce::Slider& s, juce::Label& l, int idx) {
        const int colW = row.getWidth() / 4;
        auto col = row.withX(row.getX() + idx * colW).withWidth(colW).reduced(10, 4);
        l.setBounds(col.removeFromTop(18));
        s.setBounds(col.reduced(12, 2));
    };

    placeKnob(topKnobRow, wavePosSlider,      wavePosLabel,      0);
    placeKnob(topKnobRow, unisonDetuneSlider, unisonDetuneLabel, 1);
    placeKnob(topKnobRow, osc2MixSlider,      osc2MixLabel,      2);
    placeKnob(topKnobRow, osc2SemiSlider,     osc2SemiLabel,     3);

    placeKnob(botKnobRow, chorusMixSlider,    chorusMixLabel,    0);
    placeKnob(botKnobRow, chorusRateSlider,   chorusRateLabel,   1);
    placeKnob(botKnobRow, delayMixSlider,     delayMixLabel,     2);
    placeKnob(botKnobRow, masterGainSlider,   masterGainLabel,   3);
}
