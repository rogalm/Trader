#pragma once

#include "trader/storage/Transaction.h"

#include <array>
#include <vector>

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
    void buildUi();
    void buildMenuBar();
    void buildToolbar();
    void buildMainLayout();
    void buildLeftPanel();
    void buildRightPanel();
    void buildInputForm();
    void buildTransactionTable();
    void refreshTransactions();

    trader::storage::IStorageBackend&         m_backend;
    std::vector<trader::storage::Transaction> m_transactions;

    GLFWwindow* m_window{nullptr};
    float       m_clearColor[4]{0.1f, 0.1f, 0.12f, 1.0f};

    std::array<char, 16> m_dateInput{"2026-06-04"};
    std::array<char, 16> m_symbolInput{""};
    float                m_amountInput{0.0f};
    int                  m_typeIndex{0};          // 0 = BUY, 1 = SELL
    std::array<char, 8>  m_currencyInput{"USD"};
};

} // namespace trader::ui

