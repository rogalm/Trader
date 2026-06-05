#pragma once

#include "trader/ui/AppSettings.h"

namespace trader::ui {

/**
 * Options window with tree-view navigation and settings panels.
 * Displays various application settings organized by category.
 */
class OptionsWindow {
public:
    OptionsWindow(AppSettings& appSettings);
    ~OptionsWindow();

    OptionsWindow(const OptionsWindow&)            = delete;
    OptionsWindow& operator=(const OptionsWindow&) = delete;
    OptionsWindow(OptionsWindow&&)                 = delete;
    OptionsWindow& operator=(OptionsWindow&&)      = delete;

    /**
     * Builds the options window UI. Should be called from the main render loop.
     * Returns true if the window is open, false if closed.
     */
    bool buildWindow();

    /**
     * Opens the options window.
     */
    void open() { m_isOpen = true; }

    /**
     * Closes the options window.
     */
    void close() { m_isOpen = false; }

    /**
     * Checks if the options window is open.
     */
    bool isOpen() const { return m_isOpen; }

private:
    void buildTreeView();
    void buildSettingsPanel();

    // Settings Panels
    void buildViewOptionsPanel();

    AppSettings& m_appSettings;
    bool         m_isOpen{false};
    int          m_selectedCategory{0};  // 0 = View Options (first category)
};

} // namespace trader::ui

