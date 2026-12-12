#pragma once
#include <JuceHeader.h>
#include <functional>
#include <vector>
#include "UI/CyberThemeEngine.h"
#include "../PluginProcessor.h"

namespace Redtails::UI {

class PresetBrowserView : public juce::Component {
public:
    PresetBrowserView(HyperION16AudioProcessor& processor, CyberThemeEngine& theme)
        : audioProcessor(processor), themeEngine(theme)
    {
        // ---- Column 1: Banks ----
        bankListModel.owner = this;
        bankList.setModel(&bankListModel);
        bankList.setRowHeight(24);
        bankList.setColour(juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
        bankList.setColour(juce::ListBox::outlineColourId, juce::Colours::transparentBlack);
        addAndMakeVisible(bankList);

        newBankEditor.setTextToShowWhenEmpty("New bank name...", juce::Colours::grey);
        newBankEditor.onReturnKey = [this] { createNewBankFromEditor(); };
        addAndMakeVisible(newBankEditor);

        addBankBtn.onClick = [this] { createNewBankFromEditor(); };
        delBankBtn.onClick = [this] { deleteSelectedBank(); };
        addAndMakeVisible(addBankBtn);
        addAndMakeVisible(delBankBtn);

        // ---- Column 2: Search, Category & Tags ----
        searchEditor.setTextToShowWhenEmpty("Search presets, tags, author...", juce::Colours::grey);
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
        categoryList.setRowHeight(22);
        categoryList.setColour(juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
        categoryList.setColour(juce::ListBox::outlineColourId, juce::Colours::transparentBlack);
        addAndMakeVisible(categoryList);

        tagListModel.owner = this;
        tagList.setModel(&tagListModel);
        tagList.setRowHeight(21);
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
        statusLabel.setFont(juce::FontOptions(10.0f, juce::Font::bold));
        addAndMakeVisible(statusLabel);

        presetListModel.owner = this;
        presetList.setModel(&presetListModel);
        presetList.setRowHeight(25);
        presetList.setColour(juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
        presetList.setColour(juce::ListBox::outlineColourId, juce::Colours::transparentBlack);
        addAndMakeVisible(presetList);

        // Inspector / User Preset Creator
        auto setupFieldLabel = [this](juce::Label& lbl, const juce::String& txt) {
            lbl.setText(txt, juce::dontSendNotification);
            lbl.setFont(juce::FontOptions(9.5f, juce::Font::bold));
            lbl.setJustificationType(juce::Justification::centredRight);
            addAndMakeVisible(lbl);
        };

        setupFieldLabel(nameLbl, "NAME");
        setupFieldLabel(bankLbl, "BANK");
        setupFieldLabel(catLbl, "CATEGORY");
        setupFieldLabel(authorLbl, "AUTHOR");
        setupFieldLabel(tagsLbl, "TAGS");
        setupFieldLabel(notesLbl, "NOTES");

        nameEditor.setTextToShowWhenEmpty("My Custom Patch", juce::Colours::grey);
        authorEditor.setTextToShowWhenEmpty("User", juce::Colours::grey);
        tagsEditor.setTextToShowWhenEmpty("Analog, Warm, Lead", juce::Colours::grey);
        notesEditor.setTextToShowWhenEmpty("Optional patch notes...", juce::Colours::grey);

        addAndMakeVisible(nameEditor);
        addAndMakeVisible(saveBankBox);
        addAndMakeVisible(saveCatBox);
        addAndMakeVisible(authorEditor);
        addAndMakeVisible(tagsEditor);
        addAndMakeVisible(notesEditor);

        saveUserBtn.getProperties().set("secondaryAccent", true);
        saveUserBtn.onClick     = [this] { saveCurrentAsUserPreset(); };
        updateMetaBtn.onClick   = [this] { updateSelectedPresetMetadata(); };
        favToggleBtn.onClick    = [this] { toggleFavoriteSelected(); };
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
        auto styleEditor = [&](juce::TextEditor& ed) {
            ed.setColour(juce::TextEditor::backgroundColourId, pal.moduleBg.darker(0.35f));
            ed.setColour(juce::TextEditor::outlineColourId, pal.borderSubtle);
            ed.setColour(juce::TextEditor::focusedOutlineColourId, pal.accentPrimary);
            ed.setColour(juce::TextEditor::textColourId, pal.textPrimary);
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
        const auto bounds = getLocalBounds().toFloat();

        g.setColour(pal.moduleBg);
        g.fillRoundedRectangle(bounds, 6.0f);
        g.setColour(pal.borderGlow);
        g.drawRoundedRectangle(bounds, 6.0f, 1.2f);

        auto drawPanel = [&](juce::Rectangle<int> r, const juce::String& title) {
            auto rf = r.toFloat();
            g.setColour(pal.chassisBottom.withAlpha(0.65f));
            g.fillRoundedRectangle(rf, 5.0f);
            g.setColour(pal.borderSubtle);
            g.drawRoundedRectangle(rf, 5.0f, 1.0f);

            g.setColour(pal.accentPrimary);
            g.setFont(juce::FontOptions(10.0f, juce::Font::bold));
            g.drawText(title, r.reduced(8, 4).removeFromTop(16), juce::Justification::centredLeft);
        };

        drawPanel(bankPanelBounds, "01 // BANKS");
        drawPanel(filterPanelBounds, "02 // SEARCH, CATEGORY & TAGS");
        drawPanel(presetPanelBounds, "03 // PRESET LIBRARY (" + juce::String(static_cast<int>(filteredPresets.size())) + ")");
        drawPanel(inspectorPanelBounds, "USER PRESET CREATOR & METADATA INSPECTOR");
    }

    void resized() override {
        auto area = getLocalBounds().reduced(10, 8);
        const int gap = 8;

        const int leftW = static_cast<int>(area.getWidth() * 0.18f);
        const int midW  = static_cast<int>(area.getWidth() * 0.24f);

        bankPanelBounds   = area.removeFromLeft(leftW);
        area.removeFromLeft(gap);
        filterPanelBounds = area.removeFromLeft(midW);
        area.removeFromLeft(gap);

        auto rightArea = area;
        inspectorPanelBounds = rightArea.removeFromBottom(148);
        rightArea.removeFromBottom(gap);
        presetPanelBounds = rightArea;

        // ---- Column 1: Banks ----
        auto bInner = bankPanelBounds.reduced(8, 6);
        bInner.removeFromTop(18);
        auto bankFooter = bInner.removeFromBottom(50);
        newBankEditor.setBounds(bankFooter.removeFromTop(22));
        bankFooter.removeFromTop(4);
        addBankBtn.setBounds(bankFooter.removeFromLeft(bankFooter.getWidth() / 2).withTrimmedRight(2));
        delBankBtn.setBounds(bankFooter.withTrimmedLeft(2));
        bInner.removeFromBottom(4);
        bankList.setBounds(bInner);

        // ---- Column 2: Search, Category & Tags ----
        auto fInner = filterPanelBounds.reduced(8, 6);
        fInner.removeFromTop(18);
        auto searchRow = fInner.removeFromTop(24);
        clearFilterBtn.setBounds(searchRow.removeFromRight(54).withTrimmedLeft(4));
        searchEditor.setBounds(searchRow);
        fInner.removeFromTop(6);

        const int catH = static_cast<int>(fInner.getHeight() * 0.45f);
        categoryList.setBounds(fInner.removeFromTop(catH));
        fInner.removeFromTop(6);
        tagList.setBounds(fInner);

        // ---- Column 3: Preset List ----
        auto pInner = presetPanelBounds.reduced(8, 6);
        pInner.removeFromTop(18);
        auto toolRow = pInner.removeFromTop(24);
        importBtn.setBounds(toolRow.removeFromLeft(96).reduced(1, 0));
        batchBtn .setBounds(toolRow.removeFromLeft(112).reduced(2, 0));
        rescanBtn.setBounds(toolRow.removeFromLeft(74).reduced(2, 0));
        statusLabel.setBounds(toolRow.reduced(4, 0));
        pInner.removeFromTop(4);
        presetList.setBounds(pInner);

        // ---- Inspector / User Preset Creator ----
        auto iInner = inspectorPanelBounds.reduced(8, 6);
        iInner.removeFromTop(18);

        auto row1 = iInner.removeFromTop(24);
        const int halfW = row1.getWidth() / 2;
        auto r1L = row1.removeFromLeft(halfW).withTrimmedRight(6);
        auto r1R = row1.withTrimmedLeft(6);
        nameLbl.setBounds(r1L.removeFromLeft(56));
        nameEditor.setBounds(r1L.withTrimmedLeft(4));
        bankLbl.setBounds(r1R.removeFromLeft(64));
        saveBankBox.setBounds(r1R.withTrimmedLeft(4));

        iInner.removeFromTop(4);
        auto row2 = iInner.removeFromTop(24);
        auto r2L = row2.removeFromLeft(halfW).withTrimmedRight(6);
        auto r2R = row2.withTrimmedLeft(6);
        catLbl.setBounds(r2L.removeFromLeft(56));
        saveCatBox.setBounds(r2L.withTrimmedLeft(4));
        authorLbl.setBounds(r2R.removeFromLeft(64));
        authorEditor.setBounds(r2R.withTrimmedLeft(4));

        iInner.removeFromTop(4);
        auto row3 = iInner.removeFromTop(24);
        auto r3L = row3.removeFromLeft(halfW).withTrimmedRight(6);
        auto r3R = row3.withTrimmedLeft(6);
        tagsLbl.setBounds(r3L.removeFromLeft(56));
        tagsEditor.setBounds(r3L.withTrimmedLeft(4));
        notesLbl.setBounds(r3R.removeFromLeft(64));
        notesEditor.setBounds(r3R.withTrimmedLeft(4));

        iInner.removeFromTop(6);
        auto btnRow = iInner.removeFromTop(24);
        const int bW = btnRow.getWidth() / 4;
        saveUserBtn    .setBounds(btnRow.removeFromLeft(bW).reduced(2, 0));
        updateMetaBtn  .setBounds(btnRow.removeFromLeft(bW).reduced(2, 0));
        favToggleBtn   .setBounds(btnRow.removeFromLeft(bW).reduced(2, 0));
        deletePresetBtn.setBounds(btnRow.reduced(2, 0));
    }

private:
    struct BankListModel : public juce::ListBoxModel {
        PresetBrowserView* owner = nullptr;
        int getNumRows() override { return owner->bankItems.size(); }
        void paintListBoxItem(int row, juce::Graphics& g, int w, int h, bool selected) override {
            if (row < 0 || row >= owner->bankItems.size()) return;
            const auto pal = owner->themeEngine.getCurrentPalette();
            if (selected) {
                g.setColour(pal.accentPrimary.withAlpha(0.22f));
                g.fillRoundedRectangle(2.0f, 1.0f, static_cast<float>(w - 4), static_cast<float>(h - 2), 3.0f);
            }
            g.setColour(selected ? pal.accentPrimary : pal.textPrimary);
            g.setFont(juce::FontOptions(11.0f, selected ? juce::Font::bold : juce::Font::plain));
            juce::String label = owner->bankItems[row];
            if (label == "Favorites") label = "* Favorites";
            g.drawText(label, 8, 0, w - 12, h, juce::Justification::centredLeft, true);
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
                g.setColour(pal.accentSecondary.withAlpha(0.24f));
                g.fillRoundedRectangle(2.0f, 1.0f, static_cast<float>(w - 4), static_cast<float>(h - 2), 3.0f);
            }
            g.setColour(selected ? pal.accentSecondary : pal.textPrimary);
            g.setFont(juce::FontOptions(10.5f, selected ? juce::Font::bold : juce::Font::plain));
            g.drawText(owner->categoryItems[row], 8, 0, w - 12, h, juce::Justification::centredLeft, true);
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
                g.setColour(pal.accentPrimary.withAlpha(0.24f));
                g.fillRoundedRectangle(2.0f, 1.0f, static_cast<float>(w - 4), static_cast<float>(h - 2), 3.0f);
            }
            g.setColour(active ? pal.accentPrimary : pal.textMuted);
            g.setFont(juce::FontOptions(10.0f, active ? juce::Font::bold : juce::Font::plain));
            g.drawText((active ? "[x] " : "[ ] ") + tag, 8, 0, w - 12, h, juce::Justification::centredLeft, true);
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

            if (selected || isCurrent) {
                g.setColour((isCurrent ? pal.accentPrimary : pal.accentSecondary).withAlpha(0.22f));
                g.fillRoundedRectangle(2.0f, 1.0f, static_cast<float>(w - 4), static_cast<float>(h - 2), 3.0f);
            }

            g.setColour(entry.isFavorite ? pal.accentSecondary : pal.textMuted.withAlpha(0.45f));
            g.setFont(juce::FontOptions(12.0f, juce::Font::bold));
            g.drawText(entry.isFavorite ? "*" : "-", 4, 0, 20, h, juce::Justification::centred);

            const int nameW = static_cast<int>(w * 0.48f);
            const int bankW = static_cast<int>(w * 0.24f);
            g.setColour(isCurrent ? pal.accentPrimary : pal.textPrimary);
            g.setFont(juce::FontOptions(11.0f, isCurrent ? juce::Font::bold : juce::Font::plain));
            g.drawText(entry.name, 26, 0, nameW - 28, h, juce::Justification::centredLeft, true);

            g.setColour(pal.textMuted);
            g.setFont(juce::FontOptions(10.0f));
            g.drawText(entry.bank, nameW, 0, bankW - 4, h, juce::Justification::centredLeft, true);
            g.drawText(entry.category, nameW + bankW, 0, w - (nameW + bankW) - 6, h, juce::Justification::centredRight, true);
        }
        void listBoxItemClicked(int row, const juce::MouseEvent& e) override {
            if (row < 0 || row >= static_cast<int>(owner->filteredPresets.size())) return;
            const auto entry = owner->filteredPresets[static_cast<size_t>(row)];

            if (e.x < 24) {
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
            audioProcessor.loadPresetById(audioProcessor.getPresetManager().getCurrentPresetId());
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
        fileChooser->launchAsync(flags, [this](const juce::FileChooser& chooser) {
            const auto file = chooser.getResult();
            if (!file.existsAsFile()) return;

            const auto report = audioProcessor.importPatchFileToBank(file, {});
            setStatus(report.message);
            if (report.success) {
                activeFilter.bankFilter = report.targetBank;
                activeFilter.favoritesOnly = false;
                refreshAll();
                if (onPresetChanged)
                    onPresetChanged(report.message);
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
        fileChooser->launchAsync(flags, [this](const juce::FileChooser& chooser) {
            const auto files = chooser.getResults();
            if (files.isEmpty()) return;

            juce::String targetBank = saveBankBox.getText().trim();
            if (targetBank.isEmpty() || targetBank.equalsIgnoreCase("Factory"))
                targetBank = "Imported";

            const auto report = audioProcessor.batchImportPatchFilesToBank(files, targetBank);
            setStatus(report.message);
            if (report.success) {
                activeFilter.bankFilter = report.targetBank;
                activeFilter.favoritesOnly = false;
                refreshAll();
                if (onPresetChanged)
                    onPresetChanged(report.message);
            }
        });
    }

    void setStatus(const juce::String& msg) {
        statusLabel.setText(msg, juce::dontSendNotification);
    }

    HyperION16AudioProcessor& audioProcessor;
    CyberThemeEngine& themeEngine;

    Redtails::Synth::PresetManager::FilterQuery activeFilter;
    juce::StringArray bankItems;
    juce::StringArray categoryItems;
    juce::StringArray tagItems;
    std::vector<Redtails::Synth::PresetManager::PresetEntry> filteredPresets;

    juce::Rectangle<int> bankPanelBounds, filterPanelBounds, presetPanelBounds, inspectorPanelBounds;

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
