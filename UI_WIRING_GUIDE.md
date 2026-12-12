# HyperION16 — MultiMixerView & ArpeggiatorGridView Wiring Guide

## Included Files
Extract `Source/` into the root of your `HyperION16` repository:
- `Source/UI/MultiMixerView.h` — Updated 16-Part Multi-Timbral Mixer with `MIXER` / `KEY / VEL ZONES` toggle, per-part Low/High Key Split, Low/High Velocity Range, Transpose (`-24..+24 st`), and 128-note keyboard split overview bar.
- `Source/UI/ArpeggiatorGridView.h` — 32-Step Programmable Arpeggiator UI with click-and-drag Velocity, Gate Length, and Mod Matrix lanes, Active/Tie toggles, live 30 Hz playhead highlight, and pattern generators (`ALL ON`, `CLEAR`, `RAMP`, `RANDOM`).

---

## 1. `Source/PluginProcessor.h`
Add the MultiTimbralEngine getter and part-switching helper:
```cpp
Redtails::Synth::MultiTimbralEngine& getMultiEngine() noexcept { return multiEngine; }

void selectActiveEditPart(int newPartIndex) {
    const int clamped = std::clamp(newPartIndex, 0, Redtails::Synth::MultiTimbralEngine::kNumParts - 1);
    const int oldPart = multiEngine.getActiveEditPart();
    if (clamped == oldPart)
        return;

    // 1. Snapshot current APVTS state into outgoing part
    multiEngine.getPart(oldPart).patchState = apvts.copyState();

    // 2. Load incoming part's state into APVTS
    multiEngine.setActiveEditPart(clamped);
    auto& incoming = multiEngine.getPart(clamped);
    if (incoming.patchState.isValid() && incoming.patchState.getNumChildren() > 0)
        apvts.replaceState(incoming.patchState.createCopy());
}
```

---

## 2. `Source/PluginEditor.h`
```cpp
// 1. Includes:
#include "UI/MultiMixerView.h"
#include "UI/ArpeggiatorGridView.h"

// 2. Extend ActiveView enum:
enum class ActiveView {
    SignalFlow = 0,
    ModMatrix = 1,
    PresetBrowser = 2,
    MultiMixer = 3,
    ArpGrid = 4
};

// 3. Add private members:
juce::TextButton multiViewBtn { "MULTI 16" };
juce::TextButton arpViewBtn   { "ARP 32" };
Redtails::UI::MultiMixerView multiMixerView;
Redtails::UI::ArpeggiatorGridView arpGridView;
```

---

## 3. `Source/PluginEditor.cpp`
```cpp
// 1. Constructor initializer list:
HyperION16AudioProcessorEditor::HyperION16AudioProcessorEditor(HyperION16AudioProcessor& p)
    : AudioProcessorEditor(&p),
      audioProcessor(p),
      lookAndFeel(themeEngine),
      wave3DScope(themeEngine, p.getWavetableBank(), p.apvts),
      dualFilterScope(themeEngine, p.apvts),
      presetBrowser(p, themeEngine),
      multiMixerView(p.getMultiEngine(), themeEngine,
                     [this](int newPartIdx) {
                         audioProcessor.selectActiveEditPart(newPartIdx);
                         arpGridView.refreshFromEngine();
                         refreshPresetMenu();
                         repaint();
                     }),
      arpGridView(p.getMultiEngine(), themeEngine),
      envLfoScope(themeEngine, p.apvts),
      stereoMeter(themeEngine)
{
    // ... existing header bar setup ...

    multiViewBtn.onClick = [this] {
        setActiveView(activeView == ActiveView::MultiMixer
                          ? ActiveView::SignalFlow
                          : ActiveView::MultiMixer);
    };
    addAndMakeVisible(multiViewBtn);

    arpViewBtn.onClick = [this] {
        setActiveView(activeView == ActiveView::ArpGrid
                          ? ActiveView::SignalFlow
                          : ActiveView::ArpGrid);
    };
    addAndMakeVisible(arpViewBtn);

    addChildComponent(multiMixerView);
    addChildComponent(arpGridView);
}

// 2. Inside setActiveView(ActiveView newView):
void HyperION16AudioProcessorEditor::setActiveView(ActiveView newView)
{
    activeView = newView;

    const bool showMulti = (activeView == ActiveView::MultiMixer);
    const bool showArp   = (activeView == ActiveView::ArpGrid);

    // ... existing visibility toggles for SignalFlow, ModMatrix, presetBrowser ...

    multiMixerView.setVisible(showMulti);
    arpGridView.setVisible(showArp);

    if (showMulti) multiMixerView.refreshFromEngine();
    if (showArp)   arpGridView.refreshFromEngine();

    const auto pal = themeEngine.getCurrentPalette();
    multiViewBtn.setColour(juce::TextButton::buttonColourId,
                           showMulti ? pal.accentPrimary : juce::Colour(0xff1a2230));
    arpViewBtn.setColour(juce::TextButton::buttonColourId,
                         showArp ? pal.accentPrimary : juce::Colour(0xff1a2230));

    resized();
    repaint();
}

// 3. Inside resized():
void HyperION16AudioProcessorEditor::resized()
{
    // Place multiViewBtn and arpViewBtn in your top header bar next to presetViewBtn:
    // multiViewBtn.setBounds(headerArea.removeFromLeft(84).reduced(2));
    // arpViewBtn.setBounds(headerArea.removeFromLeft(76).reduced(2));

    auto contentBounds = getLocalBounds().withTrimmedTop(headerHeight); // match your existing header height
    presetBrowser.setBounds(contentBounds);
    multiMixerView.setBounds(contentBounds);
    arpGridView.setBounds(contentBounds);
}
```
