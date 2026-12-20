#pragma once
#include <JuceHeader.h>
#include <algorithm>
#include <functional>
#include <vector>
#include "CyberThemeEngine.h"
#include "../PluginProcessor.h"

namespace Redtails::UI {

// Virus TI2-Inspired 3-Column Hardware Rack Preset Browser & Metadata Inspector
class PresetBrowserView : public juce::Component {
public:
    PresetBrowserView(HyperION16AudioProcessor& processor, CyberThemeEngine& theme)
        : audioProcessor(processor), themeEngine(theme)
    {
        setOpaque(false);

        // ---- Column 1: Banks ----
        bankListModel.owner = this;
        bankList.setModel(&bankListModel);
        bankList.setRowHeight(26);
        bankList.setColour(juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
        bankList.setColour(juce::ListBox::outlineColourId, juce::Colours::transparentBlack);
        addAndMakeVisible(bankList);

        newBankEditor.setTextToShowWhenEmpty("New bank name...", juce::Colours::grey);
        newBankEditor.setFont(juce::FontOptions(11.5f));
        newBankEditor.setJustification(juce::Justification::centredLeft);
        newBankEditor.onReturnKey = [this] { createNewBankFromEditor(); };
        addAndMakeVisible(newBankEditor);

        addBankBtn.onClick = [this] { createNewBankFromEditor(); };
        delBankBtn.getProperties().set("secondaryAccent", true);
        delBankBtn.onClick = [this] { deleteSelectedBank(); };
        addAndMakeVisible(addBankBtn);
        addAndMakeVisible(delBankBtn);

        // ---- Column 2: Search, Category & Tags ----
        searchEditor.setTextToShowWhenEmpty("Search presets, tags, author...", juce::Colours::grey);
        searchEditor.setFont(juce::FontOptions(11.5f));
        searchEditor.setJustification(juce::Justification::centredLeft);
        searchEditor.onTextChange = [this] {
            activeFilter.searchText = searchEditor.getText();
            refreshPresetList();
        };
        addAndMakeVisible(searchEditor);

        clearFilterBtn.onClick = [this] {
            searchEditor.clear();
            activeFilter.searchText.clear();
            activeFilter.categoryFilter = "All";
            activeFilter.requiredTags.clear();
            categoryList.selectRow(0, true, true);
            tagList.repaint();
            refreshPresetList();
        };
        addAndMakeVisible(clearFilterBtn);

        categoryListModel.owner = this;
        categoryList.setModel(&categoryListModel);
        categoryList.setRowHeight(24);
        categoryList.setColour(juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
        categoryList.setColour(juce::ListBox::outlineColourId, juce::Colours::transparentBlack);
        addAndMakeVisible(categoryList);

        tagListModel.owner = this;
        tagList.setModel(&tagListModel);
        tagList.setRowHeight(23);
        tagList.setColour(juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
        tagList.setColour(juce::ListBox::outlineColourId, juce::Colours::transparentBlack);
        addAndMakeVisible(tagList);

        // ---- Column 3: Preset List + Toolbar + Inspector ----
        importBtn.onClick = [this] { launchImportChooser(); };
        batchBtn.onClick  = [this] { launchBatchImportChooser(); };
        rescanBtn.onClick = [this] {
            audioProcessor.getPresetManager().rescanAllBanks();
            refreshAll();
            setStatus("Rescanned preset library.");
        };
        addAndMakeVisible(importBtn);
        addAndMakeVisible(batchBtn);
        addAndMakeVisible(rescanBtn);

        statusLabel.setJustificationType(juce::Justification::centredRight);
        statusLabel.setFont(juce::FontOptions(10.5f, juce::Font::bold));
        statusLabel.setMinimumHorizontalScale(0.75f);
        addAndMakeVisible(statusLabel);

        presetListModel.owner = this;
        presetList.setModel(&presetListModel);
        presetList.setRowHeight(28);
        presetList.setColour(juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
        presetList.setColour(juce::ListBox::outlineColourId, juce::Colours::transparentBlack);
        addAndMakeVisible(presetList);

        // ---- Inspector / User Preset Creator ----
        auto setupFieldLabel = [this](juce::Label& lbl, const juce::String& txt) {
            lbl.setText(txt, juce::dontSendNotification);
            lbl.setFont(juce::FontOptions(9.8f, juce::Font::bold));
            lbl.setJustificationType(juce::Justification::centredRight);
            lbl.setMinimumHorizontalScale(0.75f);
            addAndMakeVisible(lbl);
        };

        setupFieldLabel(nameLbl, "NAME");
        setupFieldLabel(bankLbl, "BANK");
        setupFieldLabel(catLbl, "CATEGORY");
        setupFieldLabel(authorLbl, "AUTHOR");
        setupFieldLabel(tagsLbl, "TAGS");
        setupFieldLabel(notesLbl, "NOTES");

        auto setupInspectorEditor = [this](juce::TextEditor& ed, const juce::String& placeholder) {
            ed.setTextToShowWhenEmpty(placeholder, juce::Colours::grey);
            ed.setFont(juce::FontOptions(11.5f));
            ed.setJustification(juce::Justification::centredLeft);
            addAndMakeVisible(ed);
        };

        setupInspectorEditor(nameEditor,   "My Custom Patch");
        setupInspectorEditor(authorEditor, "User");
        setupInspectorEditor(tagsEditor,   "Analog, Warm, Lead");
        setupInspectorEditor(notesEditor,  "Optional patch notes...");

        addAndMakeVisible(saveBankBox);
        addAndMakeVisible(saveCatBox);

        saveUserBtn.getProperties().set("secondaryAccent", true);
        saveUserBtn.onClick     = [this] { saveCurrentAsUserPreset(); };
        updateMetaBtn.onClick   = [this] { updateSelectedPresetMetadata(); };
        favToggleBtn.onClick    = [this] { toggleFavoriteSelected(); };
        deletePresetBtn.getProperties().set("secondaryAccent", true);
        deletePresetBtn.onClick = [this] { deleteSelectedPreset(); };

        addAndMakeVisible(saveUserBtn);
        addAndMakeVisible(updateMetaBtn);
        addAndMakeVisible(favToggleBtn);
        addAndMakeVisible(deletePresetBtn);

        refreshAll();
    }

    std::function<void(const juce::String&)> onPresetChanged;

    const Redtails::Synth::PresetManager::FilterQuery& getActiveFilter() const noexcept {
        return activeFilter;
    }

    void selectBankByName(const juce::String& bankName) {
        activeFilter.bankFilter = bankName;
        activeFilter.favoritesOnly = bankName.equalsIgnoreCase("Favorites");
        for (int i = 0; i < bankItems.size(); ++i) {
            if (bankItems[i].equalsIgnoreCase(bankName)) {
                bankList.selectRow(i, true, true);
                break;
            }
        }
        refreshPresetList();
    }

    void refreshAll() {
        auto& pm = audioProcessor.getPresetManager();

        bankItems.clear();
        bankItems.add("All Banks");
        bankItems.add("Favorites");
        bankItems.addArray(pm.getBankNames());

        categoryItems.clear();
        categoryItems.add("All");
        categoryItems.addArray(pm.getAllCategories());

        tagItems = pm.getAllTags();

        const juce::String prevSaveBank = saveBankBox.getText();
        saveBankBox.clear(juce::dontSendNotification);
        int id = 1;
        for (const auto& b : pm.getBankNames()) {
            if (!b.equalsIgnoreCase("Factory"))
                saveBankBox.addItem(b, id++);
        }
        if (prevSaveBank.isNotEmpty() && !prevSaveBank.equalsIgnoreCase("Factory"))
            saveBankBox.setText(prevSaveBank, juce::dontSendNotification);
        else if (saveBankBox.getNumItems() > 0)
            saveBankBox.setSelectedId(1, juce::dontSendNotification);

        const juce::String prevSaveCat = saveCatBox.getText();
        saveCatBox.clear(juce::dontSendNotification);
        int cId = 1;
        for (const auto& c : pm.getAllCategories())
            saveCatBox.addItem(c, cId++);
        if (prevSaveCat.isNotEmpty())
            saveCatBox.setText(prevSaveCat, juce::dontSendNotification);
        else if (saveCatBox.getNumItems() > 0)
            saveCatBox.setSelectedId(1, juce::dontSendNotification);

        bankList.updateContent();
        categoryList.updateContent();
        tagList.updateContent();

        int bankRow = 0;
        if (activeFilter.bankFilter.isNotEmpty()) {
            const int found = bankItems.indexOf(activeFilter.bankFilter);
            if (found >= 0) bankRow = found;
        }
        bankList.selectRow(bankRow, true, true);

        int catRow = 0;
        if (activeFilter.categoryFilter.isNotEmpty()) {
            const int found = categoryItems.indexOf(activeFilter.categoryFilter);
            if (found >= 0) catRow = found;
        }
        categoryList.selectRow(catRow, true, true);

        refreshPresetList();
        syncInspectorToCurrentPreset();
        applyThemeColours();
        repaint();
    }

    void applyThemeColours() {
        const auto pal = themeEngine.getCurrentPalette();
        const auto accentArgb = pal.accentPrimary.getARGB();
        const auto bgArgb     = pal.scopeBg.getARGB();
        if (accentArgb == lastAppliedAccentArgb && bgArgb == lastAppliedBgArgb)
            return;
        lastAppliedAccentArgb = accentArgb;
        lastAppliedBgArgb     = bgArgb;
        auto styleEditor = [&](juce::TextEditor& ed) {
            ed.setColour(juce::TextEditor::backgroundColourId, pal.scopeBg);
            ed.setColour(juce::TextEditor::outlineColourId, pal.borderSubtle);
            ed.setColour(juce::TextEditor::focusedOutlineColourId, pal.accentPrimary);
            ed.setColour(juce::TextEditor::textColourId, pal.textPrimary);
            ed.setColour(juce::TextEditor::highlightColourId, pal.accentPrimary.withAlpha(0.28f));
            ed.setColour(juce::CaretComponent::caretColourId, pal.accentPrimary);
        };
        styleEditor(newBankEditor);
        styleEditor(searchEditor);
        styleEditor(nameEditor);
        styleEditor(authorEditor);
        styleEditor(tagsEditor);
        styleEditor(notesEditor);

        for (auto* lbl : { &nameLbl, &bankLbl, &catLbl, &authorLbl, &tagsLbl, &notesLbl })
            lbl->setColour(juce::Label::textColourId, pal.textMuted);
        statusLabel.setColour(juce::Label::textColourId, pal.accentPrimary);
    }

    void paint(juce::Graphics& g) override {
        const auto pal = themeEngine.getCurrentPalette();

        // Keep editor/label colours synced dynamically (e.g. during Chroma Flow)
        applyThemeColours();

        auto drawRackPanel = [&](juce::Rectangle<int> r, const juce::String& title, const juce::String& rightSubtitle) {
            if (r.isEmpty()) return;
            const auto rf = r.toFloat();
            drawBeveledPanel(g, rf, 6.0f, pal.moduleBg, pal.borderSubtle);

            auto headerStrip = rf.withHeight(static_cast<float>(kPanelHeaderHeight));
            g.setColour(pal.subCardBg);
            g.fillRoundedRectangle(headerStrip.reduced(1.0f, 1.0f), 5.0f);

            g.setColour(pal.accentPrimary);
            g.setFont(juce::FontOptions(10.0f, juce::Font::bold));
            g.drawText(title, headerStrip.reduced(10.0f, 0.0f), juce::Justification::centredLeft);

            if (rightSubtitle.isNotEmpty()) {
                g.setColour(pal.textMuted);
                g.setFont(juce::FontOptions(9.0f, juce::Font::bold));
                g.drawText(rightSubtitle, headerStrip.reduced(10.0f, 0.0f), juce::Justification::centredRight);
            }
        };

        auto drawListWell = [&](juce::Rectangle<int> r, const juce::String& subHeader = {}) {
            if (r.isEmpty()) return;
            const auto rf = r.toFloat();
            drawRecessedSubCard(g, rf, 4.5f, pal.scopeBg, pal.borderSubtle, 1.0f);

            if (subHeader.isNotEmpty()) {
                auto topBar = rf.withHeight(18.0f);
                g.setColour(pal.subCardBg.withAlpha(0.85f));
                g.fillRoundedRectangle(topBar.reduced(1.0f, 1.0f), 3.5f);
                g.setColour(pal.textMuted);
                g.setFont(juce::FontOptions(9.0f, juce::Font::bold));
                g.drawText(subHeader, topBar.reduced(8.0f, 0.0f), juce::Justification::centredLeft);
            }
        };

        // 1. Main Rack Panels
        drawRackPanel(bankPanelBounds,   "[01 // BANKS]", juce::String(std::max(0, bankItems.size() - 2)) + " BANKS");
        drawRackPanel(filterPanelBounds, "[02 // FILTER]",
                      activeFilter.requiredTags.isEmpty()
                          ? "CATEGORY & TAGS"
                          : juce::String(activeFilter.requiredTags.size()) + " TAG(S) ACTIVE");
        drawRackPanel(presetPanelBounds, "[03 // PRESET LIBRARY]",
                      juce::String(static_cast<int>(filteredPresets.size())) + " PATCHES");
        drawRackPanel(inspectorPanelBounds, "[USER PRESET CREATOR & METADATA INSPECTOR]",
                      updateMetaBtn.isEnabled() ? "USER PATCH (EDITABLE)" : "FACTORY PATCH (SAVE AS USER)");

        // 2. Recessed List Wells
        drawListWell(bankListWellBounds);
        drawListWell(categoryListWellBounds, "CATEGORIES");
        drawListWell(tagListWellBounds,      "TAGS (CLICK TO TOGGLE)");
        drawListWell(presetListWellBounds);

        // 3. Preset Library Column Header Bar
        if (!presetHeaderBounds.isEmpty()) {
            const auto hf = presetHeaderBounds.toFloat();
            g.setColour(pal.subCardBg.withAlpha(0.92f));
            g.fillRoundedRectangle(hf.reduced(1.0f, 1.0f), 3.5f);
            g.setColour(pal.borderSubtle.withAlpha(0.55f));
            g.drawHorizontalLine(presetHeaderBounds.getBottom() - 1, hf.getX() + 2.0f, hf.getRight() - 2.0f);

            const int w = presetHeaderBounds.getWidth();
            const int x = presetHeaderBounds.getX();
            const int y = presetHeaderBounds.getY();
            const int h = presetHeaderBounds.getHeight();
            const int nameW = static_cast<int>(static_cast<float>(w) * 0.48f);
            const int bankW = static_cast<int>(static_cast<float>(w) * 0.24f);

            g.setColour(pal.textMuted);
            g.setFont(juce::FontOptions(9.0f, juce::Font::bold));
            g.drawText("FAV",      x + 4,               y, 22,                      h, juce::Justification::centred);
            g.drawText("PATCH NAME", x + 28,            y, nameW - 30,              h, juce::Justification::centredLeft);
            g.drawText("BANK",     x + nameW,           y, bankW - 6,               h, juce::Justification::centredLeft);
            g.drawText("CATEGORY", x + nameW + bankW,   y, w - (nameW + bankW) - 8, h, juce::Justification::centredRight);
        }

        // 4. Recessed Inspector Fields Sub-Card
        if (!inspectorFieldsBounds.isEmpty()) {
            drawRecessedSubCard(g, inspectorFieldsBounds.toFloat(), 4.5f, pal.subCardBg, pal.borderSubtle.withAlpha(0.75f), 0.9f);
        }
    }

    void resized() override {
        auto area = getLocalBounds();
        const int gap = kColumnGap;

        const int leftW = std::max(185, static_cast<int>(static_cast<float>(area.getWidth()) * 0.18f));
        const int midW  = std::max(240, static_cast<int>(static_cast<float>(area.getWidth()) * 0.24f));

        bankPanelBounds   = area.removeFromLeft(leftW);
        area.removeFromLeft(gap);
        filterPanelBounds = area.removeFromLeft(midW);
        area.removeFromLeft(gap);

        auto rightArea = area;
        inspectorPanelBounds = rightArea.removeFromBottom(162);
        rightArea.removeFromBottom(gap);
        presetPanelBounds = rightArea;

        // ---- Column 1: Banks ----
        auto bInner = bankPanelBounds.withTrimmedTop(kPanelHeaderHeight).reduced(8, 7);
        auto bankFooter = bInner.removeFromBottom(54);
        newBankEditor.setBounds(bankFooter.removeFromTop(24));
        bankFooter.removeFromTop(6);
        addBankBtn.setBounds(bankFooter.removeFromLeft(bankFooter.getWidth() / 2).withTrimmedRight(3));
        delBankBtn.setBounds(bankFooter.withTrimmedLeft(3));
        bInner.removeFromBottom(6);

        bankListWellBounds = bInner;
        bankList.setBounds(bankListWellBounds.reduced(3, 3));

        // ---- Column 2: Search, Category & Tags ----
        auto fInner = filterPanelBounds.withTrimmedTop(kPanelHeaderHeight).reduced(8, 7);
        auto searchRow = fInner.removeFromTop(26);
        clearFilterBtn.setBounds(searchRow.removeFromRight(58).withTrimmedLeft(5));
        searchEditor.setBounds(searchRow);
        fInner.removeFromTop(7);

        const int catH = static_cast<int>(static_cast<float>(fInner.getHeight()) * 0.47f);
        categoryListWellBounds = fInner.removeFromTop(catH);
        categoryList.setBounds(categoryListWellBounds.withTrimmedTop(19).reduced(3, 3));

        fInner.removeFromTop(7);
        tagListWellBounds = fInner;
        tagList.setBounds(tagListWellBounds.withTrimmedTop(19).reduced(3, 3));

        // ---- Column 3: Preset Library ----
        auto pInner = presetPanelBounds.withTrimmedTop(kPanelHeaderHeight).reduced(8, 7);
        auto toolRow = pInner.removeFromTop(26);
        importBtn.setBounds(toolRow.removeFromLeft(98).reduced(1, 0));
        toolRow.removeFromLeft(4);
        batchBtn .setBounds(toolRow.removeFromLeft(118).reduced(1, 0));
        toolRow.removeFromLeft(4);
        rescanBtn.setBounds(toolRow.removeFromLeft(78).reduced(1, 0));
        toolRow.removeFromLeft(6);
        statusLabel.setBounds(toolRow);

        pInner.removeFromTop(7);
        presetListWellBounds = pInner;
        auto wellInner = presetListWellBounds.reduced(2, 2);
        presetHeaderBounds = wellInner.removeFromTop(20);
        presetList.setBounds(wellInner.reduced(1, 2));

        // ---- Inspector / User Preset Creator ----
        auto iInner = inspectorPanelBounds.withTrimmedTop(kPanelHeaderHeight).reduced(8, 7);
        auto btnRow = iInner.removeFromBottom(26);
        iInner.removeFromBottom(6);
        inspectorFieldsBounds = iInner;

        auto fArea = inspectorFieldsBounds.reduced(8, 6);
        const int rowH = std::max(22, (fArea.getHeight() - 10) / 3);
        const int halfW = (fArea.getWidth() - 14) / 2;

        auto layoutFieldRow = [&](juce::Rectangle<int> row,
                                  juce::Label& l1, juce::Component& c1,
                                  juce::Label& l2, juce::Component& c2)
        {
            auto left  = row.removeFromLeft(halfW);
            auto right = row.withTrimmedLeft(14);
            l1.setBounds(left.removeFromLeft(62));
            c1.setBounds(left.withTrimmedLeft(6));
            l2.setBounds(right.removeFromLeft(66));
            c2.setBounds(right.withTrimmedLeft(6));
        };

        layoutFieldRow(fArea.removeFromTop(rowH), nameLbl, nameEditor, bankLbl, saveBankBox);
        fArea.removeFromTop(5);
        layoutFieldRow(fArea.removeFromTop(rowH), catLbl, saveCatBox, authorLbl, authorEditor);
        fArea.removeFromTop(5);
        layoutFieldRow(fArea, tagsLbl, tagsEditor, notesLbl, notesEditor);

        const int bW = (btnRow.getWidth() - 18) / 4;
        saveUserBtn    .setBounds(btnRow.removeFromLeft(bW));
        btnRow.removeFromLeft(6);
        updateMetaBtn  .setBounds(btnRow.removeFromLeft(bW));
        btnRow.removeFromLeft(6);
        favToggleBtn   .setBounds(btnRow.removeFromLeft(bW));
        btnRow.removeFromLeft(6);
        deletePresetBtn.setBounds(btnRow);
    }

private:
    static void drawBeveledPanel(juce::Graphics& g, juce::Rectangle<float> r, float corner,
                                 juce::Colour fillCol, juce::Colour borderCol)
    {
        g.setColour(juce::Colours::black.withAlpha(0.32f));
        g.fillRoundedRectangle(r.translated(0.0f, 1.5f), corner);

        juce::ColourGradient grad(fillCol.brighter(0.06f), r.getX(), r.getY(),
                                  fillCol.darker(0.10f), r.getX(), r.getBottom(), false);
        g.setGradientFill(grad);
        g.fillRoundedRectangle(r, corner);

        g.setColour(juce::Colours::white.withAlpha(0.055f));
        g.drawRoundedRectangle(r.reduced(0.8f), std::max(1.0f, corner - 0.8f), 0.8f);

        g.setColour(borderCol);
        g.drawRoundedRectangle(r, corner, 1.0f);
    }

    static void drawRecessedSubCard(juce::Graphics& g, juce::Rectangle<float> r, float corner,
                                    juce::Colour fillCol, juce::Colour borderCol, float borderThick)
    {
        juce::ColourGradient grad(fillCol.darker(0.08f), r.getX(), r.getY(),
                                  fillCol.brighter(0.04f), r.getX(), r.getBottom(), false);
        g.setGradientFill(grad);
        g.fillRoundedRectangle(r, corner);

        g.setColour(juce::Colours::black.withAlpha(0.45f));
        g.drawRoundedRectangle(r, corner, 1.0f);

        g.setColour(borderCol);
        g.drawRoundedRectangle(r.reduced(0.5f), std::max(1.0f, corner - 0.5f), borderThick);
    }

    struct BankListModel : public juce::ListBoxModel {
        PresetBrowserView* owner = nullptr;
        int getNumRows() override { return owner->bankItems.size(); }
        void paintListBoxItem(int row, juce::Graphics& g, int w, int h, bool selected) override {
            if (row < 0 || row >= owner->bankItems.size()) return;
            const auto pal = owner->themeEngine.getCurrentPalette();
            if (selected) {
                g.setColour(pal.accentPrimary.withAlpha(0.18f));
                g.fillRoundedRectangle(2.0f, 1.0f, static_cast<float>(w - 4), static_cast<float>(h - 2), 3.5f);
                g.setColour(pal.accentPrimary);
                g.fillRoundedRectangle(3.0f, 4.0f, 3.0f, static_cast<float>(h - 8), 1.5f);
            }
            g.setColour(selected ? juce::Colours::white : pal.textPrimary);
            g.setFont(juce::FontOptions(11.5f, selected ? juce::Font::bold : juce::Font::plain));
            juce::String label = owner->bankItems[row];
            if (label == "Favorites") label = "* Favorites";
            g.drawText(label, 11, 0, w - 15, h, juce::Justification::centredLeft, true);
        }
        void selectedRowsChanged(int lastRowSelected) override {
            if (lastRowSelected < 0 || lastRowSelected >= owner->bankItems.size()) return;
            const auto chosen = owner->bankItems[lastRowSelected];
            owner->activeFilter.bankFilter = chosen;
            owner->activeFilter.favoritesOnly = chosen.equalsIgnoreCase("Favorites");
            owner->refreshPresetList();
        }
    };

    struct CategoryListModel : public juce::ListBoxModel {
        PresetBrowserView* owner = nullptr;
        int getNumRows() override { return owner->categoryItems.size(); }
        void paintListBoxItem(int row, juce::Graphics& g, int w, int h, bool selected) override {
            if (row < 0 || row >= owner->categoryItems.size()) return;
            const auto pal = owner->themeEngine.getCurrentPalette();
            if (selected) {
                g.setColour(pal.accentSecondary.withAlpha(0.20f));
                g.fillRoundedRectangle(2.0f, 1.0f, static_cast<float>(w - 4), static_cast<float>(h - 2), 3.5f);
                g.setColour(pal.accentSecondary);
                g.fillRoundedRectangle(3.0f, 4.0f, 3.0f, static_cast<float>(h - 8), 1.5f);
            }
            g.setColour(selected ? juce::Colours::white : pal.textPrimary);
            g.setFont(juce::FontOptions(11.0f, selected ? juce::Font::bold : juce::Font::plain));
            g.drawText(owner->categoryItems[row], 11, 0, w - 15, h, juce::Justification::centredLeft, true);
        }
        void selectedRowsChanged(int lastRowSelected) override {
            if (lastRowSelected < 0 || lastRowSelected >= owner->categoryItems.size()) return;
            owner->activeFilter.categoryFilter = owner->categoryItems[lastRowSelected];
            owner->refreshPresetList();
        }
    };

    struct TagListModel : public juce::ListBoxModel {
        PresetBrowserView* owner = nullptr;
        int getNumRows() override { return owner->tagItems.size(); }
        void paintListBoxItem(int row, juce::Graphics& g, int w, int h, bool) override {
            if (row < 0 || row >= owner->tagItems.size()) return;
            const auto pal = owner->themeEngine.getCurrentPalette();
            const auto& tag = owner->tagItems[row];
            const bool active = owner->activeFilter.requiredTags.contains(tag, true);
            if (active) {
                g.setColour(pal.accentTertiary.withAlpha(0.18f));
                g.fillRoundedRectangle(2.0f, 1.0f, static_cast<float>(w - 4), static_cast<float>(h - 2), 3.5f);
                g.setColour(pal.accentTertiary);
                g.fillRoundedRectangle(3.0f, 4.0f, 3.0f, static_cast<float>(h - 8), 1.5f);
            }
            g.setColour(active ? juce::Colours::white : pal.textMuted);
            g.setFont(juce::FontOptions(10.5f, active ? juce::Font::bold : juce::Font::plain));
            g.drawText((active ? "[x] " : "[ ] ") + tag, 11, 0, w - 15, h, juce::Justification::centredLeft, true);
        }
        void listBoxItemClicked(int row, const juce::MouseEvent&) override {
            if (row < 0 || row >= owner->tagItems.size()) return;
            const auto& tag = owner->tagItems[row];
            const int existing = owner->activeFilter.requiredTags.indexOf(tag, true);
            if (existing >= 0)
                owner->activeFilter.requiredTags.remove(existing);
            else
                owner->activeFilter.requiredTags.add(tag);
            owner->tagList.repaint();
            owner->refreshPresetList();
        }
    };

    struct PresetListModel : public juce::ListBoxModel {
        PresetBrowserView* owner = nullptr;
        int getNumRows() override { return static_cast<int>(owner->filteredPresets.size()); }
        void paintListBoxItem(int row, juce::Graphics& g, int w, int h, bool selected) override {
            if (row < 0 || row >= static_cast<int>(owner->filteredPresets.size())) return;
            const auto& entry = owner->filteredPresets[static_cast<size_t>(row)];
            const auto pal = owner->themeEngine.getCurrentPalette();
            const bool isCurrent = (entry.id == owner->audioProcessor.getActivePresetId());

            if (isCurrent) {
                g.setColour(pal.accentPrimary.withAlpha(0.20f));
                g.fillRoundedRectangle(2.0f, 1.0f, static_cast<float>(w - 4), static_cast<float>(h - 2), 3.5f);
                g.setColour(pal.accentPrimary);
                g.fillRoundedRectangle(3.0f, 4.0f, 3.0f, static_cast<float>(h - 8), 1.5f);
            } else if (selected) {
                g.setColour(pal.accentSecondary.withAlpha(0.16f));
                g.fillRoundedRectangle(2.0f, 1.0f, static_cast<float>(w - 4), static_cast<float>(h - 2), 3.5f);
            } else if (row % 2 == 1) {
                g.setColour(juce::Colours::white.withAlpha(0.025f));
                g.fillRect(2, 0, w - 4, h);
            }

            // Favorite star toggle column
            g.setColour(entry.isFavorite ? pal.accentSecondary : pal.textMuted.withAlpha(0.40f));
            g.setFont(juce::FontOptions(13.0f, juce::Font::bold));
            g.drawText(entry.isFavorite ? "*" : "-", 6, 0, 20, h, juce::Justification::centred);

            const int nameW = static_cast<int>(static_cast<float>(w) * 0.48f);
            const int bankW = static_cast<int>(static_cast<float>(w) * 0.24f);
            g.setColour(isCurrent ? juce::Colours::white : pal.textPrimary);
            g.setFont(juce::FontOptions(11.5f, isCurrent ? juce::Font::bold : juce::Font::plain));
            g.drawText(entry.name, 28, 0, nameW - 30, h, juce::Justification::centredLeft, true);

            g.setColour(isCurrent ? pal.accentPrimary : pal.textMuted);
            g.setFont(juce::FontOptions(10.5f, isCurrent ? juce::Font::bold : juce::Font::plain));
            g.drawText(entry.bank, nameW, 0, bankW - 6, h, juce::Justification::centredLeft, true);
            g.drawText(entry.category, nameW + bankW, 0, w - (nameW + bankW) - 8, h, juce::Justification::centredRight, true);
        }
        void listBoxItemClicked(int row, const juce::MouseEvent& e) override {
            if (row < 0 || row >= static_cast<int>(owner->filteredPresets.size())) return;
            const auto entry = owner->filteredPresets[static_cast<size_t>(row)];

            if (e.x < 26) {
                owner->audioProcessor.getPresetManager().toggleFavorite(entry.id);
                owner->refreshPresetList();
                return;
            }

            if (owner->audioProcessor.loadPresetById(entry.id)) {
                owner->syncInspectorToEntry(entry);
                owner->presetList.repaint();
                owner->setStatus("Loaded: " + entry.name + " [" + entry.bank + "]");
                if (owner->onPresetChanged)
                    owner->onPresetChanged("PRESET: " + entry.name + " [" + entry.bank + "]");
            }
        }
    };

    void refreshPresetList() {
        filteredPresets = audioProcessor.getPresetManager().getFilteredPresets(activeFilter);
        presetList.updateContent();

        const auto curId = audioProcessor.getActivePresetId();
        int matchRow = -1;
        for (size_t i = 0; i < filteredPresets.size(); ++i) {
            if (filteredPresets[i].id == curId) {
                matchRow = static_cast<int>(i);
                break;
            }
        }
        if (matchRow >= 0)
            presetList.selectRow(matchRow, true, true);
        else
            presetList.deselectAllRows();

        presetList.repaint();
        repaint();
    }

    void syncInspectorToCurrentPreset() {
        Redtails::Synth::PresetManager::PresetEntry entry;
        if (audioProcessor.getPresetManager().getCurrentPresetEntry(entry))
            syncInspectorToEntry(entry);
    }

    void syncInspectorToEntry(const Redtails::Synth::PresetManager::PresetEntry& entry) {
        nameEditor.setText(entry.name, juce::dontSendNotification);
        authorEditor.setText(entry.author, juce::dontSendNotification);
        tagsEditor.setText(entry.tags.joinIntoString(", "), juce::dontSendNotification);
        notesEditor.setText(entry.notes, juce::dontSendNotification);

        if (!entry.isFactory && entry.bank.isNotEmpty())
            saveBankBox.setText(entry.bank, juce::dontSendNotification);
        else
            saveBankBox.setText("User", juce::dontSendNotification);

        if (entry.category.isNotEmpty())
            saveCatBox.setText(entry.category, juce::dontSendNotification);

        updateMetaBtn.setEnabled(!entry.isFactory);
        deletePresetBtn.setEnabled(!entry.isFactory);
        repaint();
    }

    void createNewBankFromEditor() {
        const auto name = newBankEditor.getText().trim();
        if (name.isEmpty()) {
            setStatus("Enter a bank name first.");
            return;
        }
        if (audioProcessor.getPresetManager().createBank(name)) {
            newBankEditor.clear();
            activeFilter.bankFilter = name;
            activeFilter.favoritesOnly = false;
            refreshAll();
            setStatus("Created bank '" + name + "'");
        } else {
            setStatus("Could not create bank '" + name + "'");
        }
    }

    void deleteSelectedBank() {
        const auto bank = activeFilter.bankFilter;
        if (bank.isEmpty() || bank.equalsIgnoreCase("All Banks")
            || bank.equalsIgnoreCase("Favorites")
            || bank.equalsIgnoreCase("Factory")
            || bank.equalsIgnoreCase("User"))
        {
            setStatus("Select a custom/imported bank to delete.");
            return;
        }
        if (audioProcessor.getPresetManager().deleteBank(bank)) {
            activeFilter.bankFilter = "All Banks";
            refreshAll();
            setStatus("Deleted bank '" + bank + "'");
            if (onPresetChanged)
                onPresetChanged("DELETED BANK: " + bank);
        }
    }

    void saveCurrentAsUserPreset() {
        Redtails::Synth::PresetManager::PresetEntry meta;
        meta.name     = nameEditor.getText().trim();
        meta.bank     = saveBankBox.getText().trim();
        meta.category = saveCatBox.getText().trim();
        meta.author   = authorEditor.getText().trim();
        meta.notes    = notesEditor.getText().trim();

        juce::StringArray tokens;
        tokens.addTokens(tagsEditor.getText(), ",", "\"");
        for (const auto& t : tokens) {
            if (t.trim().isNotEmpty())
                meta.tags.addIfNotAlreadyThere(t.trim());
        }

        if (audioProcessor.getPresetManager().saveUserPreset(meta, audioProcessor.apvts, true)) {
            activeFilter.bankFilter = audioProcessor.getPresetManager().getCurrentBankName();
            activeFilter.favoritesOnly = false;
            refreshAll();
            setStatus("Saved '" + meta.name + "' to " + activeFilter.bankFilter);
            if (onPresetChanged)
                onPresetChanged("SAVED: " + meta.name + " [" + activeFilter.bankFilter + "]");
        } else {
            setStatus("Failed to save user preset.");
        }
    }

    void updateSelectedPresetMetadata() {
        const auto curId = audioProcessor.getActivePresetId();
        juce::StringArray tags;
        juce::StringArray tokens;
        tokens.addTokens(tagsEditor.getText(), ",", "\"");
        for (const auto& t : tokens) {
            if (t.trim().isNotEmpty())
                tags.addIfNotAlreadyThere(t.trim());
        }

        if (audioProcessor.getPresetManager().updatePresetMetadata(
                curId,
                saveCatBox.getText().trim(),
                tags,
                authorEditor.getText().trim(),
                notesEditor.getText().trim()))
        {
            refreshAll();
            setStatus("Updated metadata.");
        } else {
            setStatus("Factory presets are read-only; use SAVE USER PRESET instead.");
        }
    }

    void toggleFavoriteSelected() {
        const auto curId = audioProcessor.getActivePresetId();
        if (audioProcessor.getPresetManager().toggleFavorite(curId)) {
            refreshPresetList();
            setStatus("Toggled favorite.");
        }
    }

    void deleteSelectedPreset() {
        const auto curId = audioProcessor.getActivePresetId();
        if (audioProcessor.getPresetManager().deletePreset(curId)) {
            audioProcessor.loadPresetById(audioProcessor.getPresetManager().getCurrentPresetId());
            refreshAll();
            setStatus("Deleted preset.");
            if (onPresetChanged)
                onPresetChanged("PRESET DELETED");
        } else {
            setStatus("Factory presets cannot be deleted.");
        }
    }

    void launchImportChooser() {
        fileChooser = std::make_unique<juce::FileChooser>(
            "Import Patch / Bank (.h16, .h2p, .syx, .mid)",
            juce::File{},
            "*.h16;*.h2p;*.syx;*.mid;*.midi;*.xml");

        constexpr int flags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;
        juce::Component::SafePointer<PresetBrowserView> safeThis(this);
        fileChooser->launchAsync(flags, [safeThis](const juce::FileChooser& chooser) {
            if (safeThis == nullptr)
                return;
            const auto file = chooser.getResult();
            if (!file.existsAsFile()) return;

            const auto report = safeThis->audioProcessor.importPatchFileToBank(file, {});
            safeThis->setStatus(report.message);
            if (report.success) {
                safeThis->activeFilter.bankFilter = report.targetBank;
                safeThis->activeFilter.favoritesOnly = false;
                safeThis->refreshAll();
                if (safeThis->onPresetChanged)
                    safeThis->onPresetChanged(report.message);
            }
        });
    }

    void launchBatchImportChooser() {
        fileChooser = std::make_unique<juce::FileChooser>(
            "Batch Import Patches into Bank (.h2p, .syx, .mid, .h16)",
            juce::File{},
            "*.h2p;*.syx;*.mid;*.midi;*.h16");

        constexpr int flags = juce::FileBrowserComponent::openMode
                            | juce::FileBrowserComponent::canSelectFiles
                            | juce::FileBrowserComponent::canSelectMultipleItems;
        juce::Component::SafePointer<PresetBrowserView> safeThis(this);
        fileChooser->launchAsync(flags, [safeThis](const juce::FileChooser& chooser) {
            if (safeThis == nullptr)
                return;
            const auto files = chooser.getResults();
            if (files.isEmpty()) return;

            juce::String targetBank = safeThis->saveBankBox.getText().trim();
            if (targetBank.isEmpty() || targetBank.equalsIgnoreCase("Factory"))
                targetBank = "Imported";

            const auto report = safeThis->audioProcessor.batchImportPatchFilesToBank(files, targetBank);
            safeThis->setStatus(report.message);
            if (report.success) {
                safeThis->activeFilter.bankFilter = report.targetBank;
                safeThis->activeFilter.favoritesOnly = false;
                safeThis->refreshAll();
                if (safeThis->onPresetChanged)
                    safeThis->onPresetChanged(report.message);
            }
        });
    }

    void setStatus(const juce::String& msg) {
        statusLabel.setText(msg, juce::dontSendNotification);
    }

    static constexpr int kPanelHeaderHeight = 24;
    static constexpr int kColumnGap         = 10;

    HyperION16AudioProcessor& audioProcessor;
    CyberThemeEngine& themeEngine;
    juce::uint32 lastAppliedAccentArgb = 0;
    juce::uint32 lastAppliedBgArgb     = 0;

    Redtails::Synth::PresetManager::FilterQuery activeFilter;
    juce::StringArray bankItems;
    juce::StringArray categoryItems;
    juce::StringArray tagItems;
    std::vector<Redtails::Synth::PresetManager::PresetEntry> filteredPresets;

    juce::Rectangle<int> bankPanelBounds, filterPanelBounds, presetPanelBounds, inspectorPanelBounds;
    juce::Rectangle<int> bankListWellBounds, categoryListWellBounds, tagListWellBounds;
    juce::Rectangle<int> presetListWellBounds, presetHeaderBounds, inspectorFieldsBounds;

    BankListModel     bankListModel;
    CategoryListModel categoryListModel;
    TagListModel      tagListModel;
    PresetListModel   presetListModel;

    juce::ListBox bankList, categoryList, tagList, presetList;

    juce::TextEditor newBankEditor, searchEditor;
    juce::TextButton addBankBtn { "+ BANK" }, delBankBtn { "DEL BANK" };
    juce::TextButton clearFilterBtn { "CLEAR" };

    juce::TextButton importBtn { "IMPORT..." }, batchBtn { "BATCH IMPORT..." }, rescanBtn { "RESCAN" };
    juce::Label      statusLabel;

    juce::Label      nameLbl, bankLbl, catLbl, authorLbl, tagsLbl, notesLbl;
    juce::TextEditor nameEditor, authorEditor, tagsEditor, notesEditor;
    juce::ComboBox   saveBankBox, saveCatBox;
    juce::TextButton saveUserBtn     { "SAVE USER PRESET" };
    juce::TextButton updateMetaBtn   { "UPDATE METADATA" };
    juce::TextButton favToggleBtn    { "TOGGLE FAV *" };
    juce::TextButton deletePresetBtn { "DELETE PRESET" };

    std::unique_ptr<juce::FileChooser> fileChooser;
};

} // namespace Redtails::UI
