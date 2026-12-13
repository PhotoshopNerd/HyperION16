#pragma once
#include <JuceHeader.h>
#include <functional>
#include <map>
#include <vector>

namespace Redtails::UI {

struct MidiCCBinding
{
    int ccNumber = -1;
    juce::String paramId;
    float minNormalized = 0.0f;
    float maxNormalized = 1.0f;
};

/**
 * Slide-out / CallOutBox MIDI CC Map Drawer listing all active CC bindings
 * with one-click removal.
 */
class MidiCCMapDrawer : public juce::Component
{
public:
    MidiCCMapDrawer(std::vector<MidiCCBinding> bindings,
                    std::function<void(const juce::String& paramId)> onRemoveBindingFn,
                    std::function<void()> onClearAllFn)
        : items(std::move(bindings)),
          onRemoveBinding(std::move(onRemoveBindingFn)),
          onClearAll(std::move(onClearAllFn))
    {
        titleLabel.setText("MIDI CC ASSIGNMENTS", juce::dontSendNotification);
        titleLabel.setFont(juce::Font(13.0f, juce::Font::bold));
        addAndMakeVisible(titleLabel);

        clearAllBtn.setButtonText("CLEAR ALL");
        clearAllBtn.onClick = [this] {
            if (onClearAll) onClearAll();
            items.clear();
            rebuildRows();
        };
        addAndMakeVisible(clearAllBtn);

        rebuildRows();
        setSize(320, 260);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xff141822));
        if (items.empty())
        {
            g.setColour(juce::Colours::white.withAlpha(0.55f));
            g.setFont(12.0f);
            g.drawText("Right-click any knob to MIDI Learn.",
                       getLocalBounds().reduced(12), juce::Justification::centred, true);
        }
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced(10);
        auto hdr = r.removeFromTop(26);
        clearAllBtn.setBounds(hdr.removeFromRight(82));
        titleLabel.setBounds(hdr);
        r.removeFromTop(6);

        for (auto& row : rowWidgets)
        {
            auto line = r.removeFromTop(26);
            row.removeBtn->setBounds(line.removeFromRight(28).reduced(2));
            row.label->setBounds(line);
            r.removeFromTop(4);
        }
    }

private:
    struct RowWidget
    {
        std::unique_ptr<juce::Label> label;
        std::unique_ptr<juce::TextButton> removeBtn;
    };

    void rebuildRows()
    {
        rowWidgets.clear();
        for (const auto& b : items)
        {
            RowWidget rw;
            rw.label = std::make_unique<juce::Label>();
            const juce::String ccStr = b.ccNumber >= 0 ? ("CC " + juce::String(b.ccNumber)) : "WAIT...";
            rw.label->setText(ccStr + "  ->  " + b.paramId, juce::dontSendNotification);
            rw.label->setFont(11.5f);
            addAndMakeVisible(*rw.label);

            rw.removeBtn = std::make_unique<juce::TextButton>("X");
            const auto pid = b.paramId;
            rw.removeBtn->onClick = [this, pid] {
                if (onRemoveBinding) onRemoveBinding(pid);
                items.erase(std::remove_if(items.begin(), items.end(),
                    [&pid](const MidiCCBinding& x) { return x.paramId == pid; }), items.end());
                rebuildRows();
            };
            addAndMakeVisible(*rw.removeBtn);
            rowWidgets.push_back(std::move(rw));
        }
        resized();
        repaint();
    }

    std::vector<MidiCCBinding> items;
    std::function<void(const juce::String&)> onRemoveBinding;
    std::function<void()> onClearAll;

    juce::Label titleLabel;
    juce::TextButton clearAllBtn;
    std::vector<RowWidget> rowWidgets;
};

/**
 * Global Right-Click MIDI Learn Manager.
 * Attach via rootEditor.addMouseListener(&midiLearnManager, true) to intercept
 * right-clicks on any juce::Slider or juce::Button across all tabs.
 */
class GlobalMidiLearnManager : public juce::MouseListener
{
public:
    struct Callbacks
    {
        std::function<void(const juce::String& paramId)> onArmMidiLearn;
        std::function<void(const juce::String& paramId)> onClearMidiCC;
        std::function<void()> onClearAllMidiCC;
    };

    explicit GlobalMidiLearnManager(Callbacks cb = {})
        : callbacks(std::move(cb))
    {
    }

    void mouseDown(const juce::MouseEvent& e) override
    {
        if (!e.mods.isPopupMenu())
            return;

        auto* comp = e.originalComponent;
        if (dynamic_cast<juce::Slider*>(comp) == nullptr &&
            dynamic_cast<juce::Button*>(comp) == nullptr)
            return;

        juce::String paramId = comp->getComponentID();
        if (paramId.isEmpty())
        {
            if (auto* tooltipClient = dynamic_cast<juce::TooltipClient*>(comp))
                paramId = tooltipClient->getTooltip();
            if (paramId.isEmpty())
                paramId = comp->getName();
        }
        if (paramId.isEmpty())
            return;

        juce::PopupMenu menu;
        menu.addSectionHeader("MIDI Learn: " + paramId);
        menu.addItem(1, "MIDI Learn (Move Hardware CC)");
        menu.addItem(2, "Clear CC Assignment", bindings.count(paramId) > 0);
        menu.addSeparator();
        menu.addItem(3, "Open MIDI CC Map Drawer...");

        menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(comp),
            [this, paramId, comp](int result) {
                if (result == 1)
                {
                    armedParamId = paramId;
                    bindings[paramId] = { -1, paramId, 0.0f, 1.0f };
                    if (callbacks.onArmMidiLearn) callbacks.onArmMidiLearn(paramId);
                }
                else if (result == 2)
                {
                    bindings.erase(paramId);
                    if (callbacks.onClearMidiCC) callbacks.onClearMidiCC(paramId);
                }
                else if (result == 3 && comp != nullptr)
                {
                    openDrawer(comp->getScreenBounds());
                }
            });
    }

    void recordLearnedCC(const juce::String& paramId, int ccNumber)
    {
        bindings[paramId] = { ccNumber, paramId, 0.0f, 1.0f };
        if (armedParamId == paramId)
            armedParamId.clear();
    }

    void openDrawer(juce::Rectangle<int> anchorScreenBounds)
    {
        std::vector<MidiCCBinding> list;
        list.reserve(bindings.size());
        for (const auto& kv : bindings)
            list.push_back(kv.second);

        auto drawer = std::make_unique<MidiCCMapDrawer>(
            std::move(list),
            [this](const juce::String& pid) {
                bindings.erase(pid);
                if (callbacks.onClearMidiCC) callbacks.onClearMidiCC(pid);
            },
            [this]() {
                bindings.clear();
                if (callbacks.onClearAllMidiCC) callbacks.onClearAllMidiCC();
            });

        juce::CallOutBox::launchAsynchronously(std::move(drawer), anchorScreenBounds, nullptr);
    }

private:
    Callbacks callbacks;
    juce::String armedParamId;
    std::map<juce::String, MidiCCBinding> bindings;
};

} // namespace Redtails::UI
