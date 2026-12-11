#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "UI/SingleSuiteLookAndFeel.h"

class WavetableScopeComponent : public juce::Component,
                                public juce::FileDragAndDropTarget,
                                private juce::Timer {
public:
    explicit WavetableScopeComponent(HyperION16AudioProcessor& processor);
    ~WavetableScopeComponent() override { stopTimer(); }

    void paint(juce::Graphics& g) override;

    bool isInterestedInFileDrag(const juce::StringArray& files) override;
    void fileDragEnter(const juce::StringArray&, int, int) override { isDragHover = true; repaint(); }
    void fileDragExit(const juce::StringArray&) override { isDragHover = false; repaint(); }
    void filesDropped(const juce::StringArray& files, int, int) override;

    void setStatusBanner(const juce::String& text) { statusBanner = text; repaint(); }
    std::function<void()> onCustomWavLoaded;

private:
    void timerCallback() override { repaint(); }

    HyperION16AudioProcessor& audioProcessor;
    std::array<float, 256> previewSamples{};
    bool isDragHover = false;
    juce::String statusBanner = "Drag & drop any single-cycle or multi-frame .WAV onto scope";
};

class HyperION16AudioProcessorEditor : public juce::AudioProcessorEditor {
public:
    explicit HyperION16AudioProcessorEditor(HyperION16AudioProcessor&);
    ~HyperION16AudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void configureKnob(juce::Slider& slider, juce::Label& label, const juce::String& text);
    void refreshWaveformMenu();
    void openWavFileChooser();

    HyperION16AudioProcessor& audioProcessor;
    SingleSuite::SingleSuiteLookAndFeel lookAndFeel;
    WavetableScopeComponent waveScope;

    juce::ComboBox bankBox, waveBox, unisonBox;
    juce::Label    bankLabel, waveLabel, unisonLabel;
    juce::TextButton loadWavButton { "LOAD RAW .WAV" };

    juce::Slider wavePosSlider, unisonDetuneSlider, osc2MixSlider, osc2SemiSlider;
    juce::Slider chorusMixSlider, chorusRateSlider, delayMixSlider, masterGainSlider;

    juce::Label wavePosLabel, unisonDetuneLabel, osc2MixLabel, osc2SemiLabel;
    juce::Label chorusMixLabel, chorusRateLabel, delayMixLabel, masterGainLabel;

    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    std::unique_ptr<ComboAtt>  bankAtt, waveAtt, unisonAtt;
    std::unique_ptr<SliderAtt> wavePosAtt, unisonDetuneAtt, osc2MixAtt, osc2SemiAtt;
    std::unique_ptr<SliderAtt> chorusMixAtt, chorusRateAtt, delayMixAtt, masterGainAtt;

    std::unique_ptr<juce::FileChooser> fileChooser;
    int lastBankIdx = -1;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HyperION16AudioProcessorEditor)
};
