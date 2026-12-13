#include "PluginEditor.h"

HyperION16AudioProcessorEditor::HyperION16AudioProcessorEditor(HyperION16AudioProcessor& p)
    : AudioProcessorEditor(&p),
      audioProcessor(p)
{
    setLookAndFeel(&cyberLnf);

    // 0. Global Right-Click MIDI Learn Manager
    Redtails::UI::GlobalMidiLearnManager::Callbacks midiCb;
    midiCb.onArmMidiLearn = [](const juce::String& paramId) { juce::ignoreUnused(paramId); };
    midiCb.onClearMidiCC  = [](const juce::String& paramId) { juce::ignoreUnused(paramId); };
    midiCb.onClearAllMidiCC = []() {};
    midiLearnManager = std::make_unique<Redtails::UI::GlobalMidiLearnManager>(std::move(midiCb));
    addMouseListener(midiLearnManager.get(), true);

    // 1. Persistent Top Header + MasterBusStrip
    Redtails::UI::TopHeaderBar::Callbacks headerCb;
    headerCb.onPartSelected = [this](int partIdx) {
        juce::ignoreUnused(partIdx);
        if (softKnobBar) softKnobBar->refreshLabelsFromBank();
    };
    headerCb.onThemeChanged = [this](int themeIdx) {
        themeEngine.setTheme(static_cast<Redtails::UI::CyberThemeId>(themeIdx));
        cyberLnf.syncColours();
        repaint();
    };

    topHeader = std::make_unique<Redtails::UI::TopHeaderBar>(
        audioProcessor.getAPVTS(),
        themeEngine,
        [this]() -> float { return 0.0f; },
        std::move(headerCb));
    addAndMakeVisible(*topHeader);

    // 2. 7-Tab Navigation Strip + MIDI CC Drawer Button
    static constexpr const char* kTabNames[] = {
        "SYNTH", "TI2 PARITY", "FX & CHAR", "MOD MATRIX", "ARP / SEQ", "MULTI / ZONES", "BROWSER"
    };
    for (int i = 0; i < (int)TabId::Count; ++i)
    {
        auto& btn = tabButtons[i];
        btn.setButtonText(kTabNames[i]);
        btn.setRadioGroupId(1001);
        btn.setClickingTogglesState(true);
        btn.onClick = [this, i] { selectTab(static_cast<TabId>(i)); };
        addAndMakeVisible(btn);
    }

    midiCcDrawerBtn.setButtonText("MIDI CC MAP");
    midiCcDrawerBtn.onClick = [this] {
        if (midiLearnManager)
            midiLearnManager->openDrawer(midiCcDrawerBtn.getScreenBounds());
    };
    addAndMakeVisible(midiCcDrawerBtn);

    // 3. Instantiate Tab Views
    synthMainView = std::make_unique<Redtails::UI::SynthMainView>(
        audioProcessor.getAPVTS(),
        themeEngine,
        [this](const juce::File& wavFile, int frameStrideOverride, bool normalize) {
            juce::ignoreUnused(wavFile, frameStrideOverride, normalize);
        });
    addChildComponent(*synthMainView);

    virusParityView = std::make_unique<Redtails::UI::VirusParityView>(
        audioProcessor.getAPVTS(),
        themeEngine);
    addChildComponent(*virusParityView);

    fxCharacterView = std::make_unique<Redtails::UI::FxCharacterView>(
        audioProcessor.getAPVTS(),
        themeEngine);
    addChildComponent(*fxCharacterView);

    modMatrixView = std::make_unique<Redtails::UI::ModMatrixView>(
        audioProcessor.getAPVTS(),
        themeEngine);
    addChildComponent(*modMatrixView);

    // Match your existing view constructor signatures if they differ:
    // arpGridView       = std::make_unique<Redtails::UI::ArpeggiatorGridView>(audioProcessor.getMultiEngine(), themeEngine);
    // multiMixerView    = std::make_unique<Redtails::UI::MultiMixerView>(audioProcessor.getMultiEngine(), audioProcessor.getPresetManager(), themeEngine);
    // presetBrowserView = std::make_unique<Redtails::UI::PresetBrowserView>(audioProcessor, themeEngine);
    if (arpGridView)       addChildComponent(*arpGridView);
    if (multiMixerView)    addChildComponent(*multiMixerView);
    if (presetBrowserView) addChildComponent(*presetBrowserView);

    // 4. Persistent Bottom SoftKnobBar
    softKnobBar = std::make_unique<Redtails::UI::SoftKnobBar>(
        audioProcessor.getAPVTS(),
        themeEngine,
        [this](int idx) { juce::ignoreUnused(idx); return Redtails::Synth::SoftKnobAssignment{}; },
        [this](int idx, const Redtails::Synth::SoftKnobAssignment& a) { juce::ignoreUnused(idx, a); },
        [this](int idx, float normVal) { juce::ignoreUnused(idx, normVal); });
    addAndMakeVisible(*softKnobBar);

    tabButtons[0].setToggleState(true, juce::dontSendNotification);
    selectTab(TabId::Synth);

    setResizable(true, true);
    setResizeLimits(1100, 680, 2560, 1440);
    setSize(1280, 780);
    startTimerHz(15);
}

HyperION16AudioProcessorEditor::~HyperION16AudioProcessorEditor()
{
    if (midiLearnManager)
        removeMouseListener(midiLearnManager.get());
    setLookAndFeel(nullptr);
}

void HyperION16AudioProcessorEditor::selectTab(TabId tab)
{
    activeTab = tab;
    if (synthMainView)     synthMainView->setVisible(tab == TabId::Synth);
    if (virusParityView)   virusParityView->setVisible(tab == TabId::TI2Parity);
    if (fxCharacterView)   fxCharacterView->setVisible(tab == TabId::FxChar);
    if (modMatrixView)     modMatrixView->setVisible(tab == TabId::ModMatrix);
    if (arpGridView)       arpGridView->setVisible(tab == TabId::ArpSeq);
    if (multiMixerView)    multiMixerView->setVisible(tab == TabId::MultiZones);
    if (presetBrowserView) presetBrowserView->setVisible(tab == TabId::Browser);
    resized();
}

void HyperION16AudioProcessorEditor::timerCallback()
{
    // Poll active voice count from VoicePoolManager when exposed
}

void HyperION16AudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff0b0d12));
}

void HyperION16AudioProcessorEditor::resized()
{
    auto r = getLocalBounds();

    if (topHeader)
        topHeader->setBounds(r.removeFromTop(48));

    if (softKnobBar)
        softKnobBar->setBounds(r.removeFromBottom(62));

    auto tabRow = r.removeFromTop(32).reduced(10, 2);
    midiCcDrawerBtn.setBounds(tabRow.removeFromRight(106).reduced(2, 0));
    tabRow.removeFromRight(6);

    const int tabW = tabRow.getWidth() / (int)TabId::Count;
    for (int i = 0; i < (int)TabId::Count; ++i)
        tabButtons[i].setBounds(tabRow.removeFromLeft(tabW).reduced(2, 0));

    auto contentBounds = r.reduced(8);
    if (synthMainView)     synthMainView->setBounds(contentBounds);
    if (virusParityView)   virusParityView->setBounds(contentBounds);
    if (fxCharacterView)   fxCharacterView->setBounds(contentBounds);
    if (modMatrixView)     modMatrixView->setBounds(contentBounds);
    if (arpGridView)       arpGridView->setBounds(contentBounds);
    if (multiMixerView)    multiMixerView->setBounds(contentBounds);
    if (presetBrowserView) presetBrowserView->setBounds(contentBounds);
}
