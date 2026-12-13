#pragma once
#include <JuceHeader.h>
#include <array>
#include <memory>
#include "PluginProcessor.h"
#include "UI/CyberThemeEngine.h"
#include "UI/CyberLookAndFeel.h"
#include "UI/CyberVisualizers.h"
#include "UI/PresetBrowserView.h"
#include "UI/MultiMixerView.h"
#include "UI/ArpeggiatorGridView.h"
#include "UI/TopHeaderBar.h"
#include "UI/SoftKnobBar.h"
#include "UI/SynthMainView.h"
#include "UI/FxCharacterView.h"
#include "UI/ModMatrixView.h"
#include "UI/VirusParityView.h"
#include "UI/MidiLearnOverlay.h"

class HyperION16AudioProcessorEditor : public juce::AudioProcessorEditor,
                                       private juce::Timer
{
public:
    explicit HyperION16AudioProcessorEditor(HyperION16AudioProcessor& p);
    ~HyperION16AudioProcessorEditor() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    enum class TabId : int
    {
        Synth = 0,
        TI2Parity = 1,
        FxChar = 2,
        ModMatrix = 3,
        ArpSeq = 4,
        MultiZones = 5,
        Browser = 6,
        Count = 7
    };

    void selectTab(TabId tab);
    void timerCallback() override;

    HyperION16AudioProcessor& audioProcessor;
    Redtails::UI::CyberThemeEngine themeEngine;
    Redtails::UI::CyberLookAndFeel cyberLnf { themeEngine };

    std::unique_ptr<Redtails::UI::TopHeaderBar> topHeader;
    std::unique_ptr<Redtails::UI::SoftKnobBar> softKnobBar;
    std::unique_ptr<Redtails::UI::GlobalMidiLearnManager> midiLearnManager;
    juce::TextButton midiCcDrawerBtn;

    std::array<juce::TextButton, (int)TabId::Count> tabButtons;
    TabId activeTab = TabId::Synth;

    // Tab Content Views
    std::unique_ptr<Redtails::UI::SynthMainView> synthMainView;
    std::unique_ptr<Redtails::UI::VirusParityView> virusParityView;
    std::unique_ptr<Redtails::UI::FxCharacterView> fxCharacterView;
    std::unique_ptr<Redtails::UI::ModMatrixView> modMatrixView;
    std::unique_ptr<Redtails::UI::ArpeggiatorGridView> arpGridView;
    std::unique_ptr<Redtails::UI::MultiMixerView> multiMixerView;
    std::unique_ptr<Redtails::UI::PresetBrowserView> presetBrowserView;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HyperION16AudioProcessorEditor)
};
