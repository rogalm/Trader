#pragma once

#include "trader/ui/AppSettings.h"
#include "trader/ui/I18n.h"
#include "trader/ui/OptionsWindow.h"
#include "trader/ui/TradingDiary.h"

#include <memory>

// Forward-declare GLFWwindow to avoid pulling in GLFW headers in consumers.
struct GLFWwindow;

namespace trader::storage { class IStorageBackend; }

namespace trader::ui {

/**
 * Main application window.
 * Receives an IStorageBackend& at construction – does not care whether
 * the backend is local SQLite or a remote REST/gRPC service.
 */
class Window {
public:
    Window(int width, int height, const char* title,
           trader::storage::IStorageBackend& backend);
    ~Window();

    Window(const Window&)            = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&)                 = delete;
    Window& operator=(Window&&)      = delete;

    void run();

private:
    enum class ActivePanel {
        TradingDiary,
        RiskManager,
    };

    void buildUi();
    void buildMenuBar();
    void buildToolbar();
    void buildMainLayout();
    void buildLeftPanel();
    void buildRightPanel();
    void buildRiskManagerPanel();

    std::unique_ptr<I18n>                     m_i18n;
    std::unique_ptr<TradingDiary>             m_tradingDiary;
    AppSettings                               m_appSettings;
    std::unique_ptr<OptionsWindow>            m_optionsWindow;
    ActivePanel                               m_activePanel{ActivePanel::TradingDiary};

    GLFWwindow* m_window{nullptr};
};

} // namespace trader::ui

