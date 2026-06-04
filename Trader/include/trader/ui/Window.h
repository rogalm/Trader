#pragma once

#include <array>

// Forward-declare GLFWwindow to avoid pulling in GLFW headers in consumers.
struct GLFWwindow;

namespace trader::ui {

/**
 * Wraps GLFW window creation, OpenGL context setup, and the ImGui render loop.
 *
 * Usage:
 *   trader::ui::Window window(1280, 720, "Trader");
 *   window.run();
 */
class Window {
public:
    Window(int width, int height, const char* title);
    ~Window();

    // Non-copyable, non-movable (owns raw GLFW/OpenGL resources).
    Window(const Window&)            = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&)                 = delete;
    Window& operator=(Window&&)      = delete;

    /** Enters the render loop and blocks until the window is closed. */
    void run();

private:
    /** Called once per frame to build the ImGui UI. */
    void buildUi();
    void buildMenuBar();
    void buildToolbar();
    void buildMainLayout();
    void buildLeftPanel();
    void buildRightPanel();

    GLFWwindow* m_window{nullptr};
    float       m_clearColor[4]{0.1f, 0.1f, 0.12f, 1.0f};

    std::array<char, 16> m_dateInput{"2026-06-04"};
    std::array<char, 64> m_nameInput{""};
    float                m_amountInput{0.0f};
    bool                 m_showChart{false};
};

} // namespace trader::ui

