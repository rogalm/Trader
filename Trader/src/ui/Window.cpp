#include "trader/ui/Window.h"
#include "trader/core/Log.h"
#include "trader/storage/IStorageBackend.h"

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <cstdio>
#include <stdexcept>

namespace trader::ui {

Window::Window(int width, int height, const char* title,
               trader::storage::IStorageBackend& backend)
    : m_backend(backend), m_tradingDiary(std::make_unique<TradingDiary>(backend)),
      m_optionsWindow(std::make_unique<OptionsWindow>(m_appSettings))
{
    if (!glfwInit()) {
        throw std::runtime_error("Failed to initialize GLFW");
    }
    TRADER_LOG_DEBUG("GLFW initialized");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    m_window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (m_window == nullptr) {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window");
    }

    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1);
    TRADER_LOG_DEBUG("OpenGL context created ({}x{})", width, height);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(m_window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}

Window::~Window()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(m_window);
    glfwTerminate();
}

void Window::run()
{
    while (!glfwWindowShouldClose(m_window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        buildUi();

        ImGui::Render();

        int display_w = 0;
        int display_h = 0;
        glfwGetFramebufferSize(m_window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(m_appSettings.backgroundColor[0], m_appSettings.backgroundColor[1],
                     m_appSettings.backgroundColor[2], m_appSettings.backgroundColor[3]);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(m_window);
    }
}


void Window::buildUi()
{
    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
    ImGui::SetNextWindowSize(io.DisplaySize);

    const ImGuiWindowFlags appWindowFlags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoResize   |
        ImGuiWindowFlags_NoMove     |
        ImGuiWindowFlags_NoBringToFrontOnFocus |
        ImGuiWindowFlags_NoNavFocus |
        ImGuiWindowFlags_MenuBar;

    if (ImGui::Begin("Trader Workspace", nullptr, appWindowFlags)) {
        buildMenuBar();
        buildToolbar();
        ImGui::Separator();
        buildMainLayout();
    }
    ImGui::End();

    // Render the options window if it's open
    m_optionsWindow->buildWindow();
}

void Window::buildMenuBar()
{
    if (!ImGui::BeginMenuBar()) return;

    if (ImGui::BeginMenu("File")) {
        ImGui::MenuItem("New Entry", nullptr, false, false);
        ImGui::MenuItem("Open...",   nullptr, false, false);
        ImGui::Separator();
        if (ImGui::MenuItem("Exit")) {
            glfwSetWindowShouldClose(m_window, GLFW_TRUE);
        }
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("View")) {
        ImGui::MenuItem("Background", nullptr, false, false);
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Edit")) {
        if (ImGui::MenuItem("Options")) {
            m_optionsWindow->open();
        }
        ImGui::EndMenu();
    }

    ImGui::EndMenuBar();
}

void Window::buildToolbar()
{
    if (ImGui::BeginChild("Toolbar", ImVec2(0.0f, 40.0f), false,
                          ImGuiWindowFlags_NoScrollbar))
    {
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.0f, 8.0f));
        ImGui::SetNextItemWidth(220.0f);
        ImGui::ColorEdit4("Background", m_appSettings.backgroundColor.data(), ImGuiColorEditFlags_NoInputs);
        ImGui::PopStyleVar();
    }
    ImGui::EndChild();
}

void Window::buildMainLayout()
{
    if (ImGui::BeginTable("MainSplit", 2,
                          ImGuiTableFlags_Resizable | ImGuiTableFlags_BordersInnerV))
    {
        ImGui::TableSetupColumn("Left",  ImGuiTableColumnFlags_WidthFixed,   260.0f);
        ImGui::TableSetupColumn("Right", ImGuiTableColumnFlags_WidthStretch);

        ImGui::TableNextColumn();
        buildLeftPanel();

        ImGui::TableNextColumn();
        buildRightPanel();

        ImGui::EndTable();
    }
}

void Window::buildLeftPanel()
{
    ImGui::BeginChild("LeftPanel", ImVec2(0.0f, 0.0f), true);

    ImGui::TextUnformatted("Navigation");
    ImGui::Separator();
    ImGui::BulletText("Dashboard");
    ImGui::BulletText("Transactions");
    ImGui::BulletText("Reports");
    ImGui::BulletText("Settings");

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::TextUnformatted("Summary");

    const auto& transactions = m_tradingDiary->getTransactions();
    const auto total = static_cast<int>(transactions.size());
    ImGui::Text("Total: %d", total);

    int buyCount  = 0;
    int sellCount = 0;
    for (const auto& tx : transactions) {
        if (tx.transactionType == "BUY") ++buyCount;
        else                             ++sellCount;
    }
    ImGui::Text("BUY:  %d", buyCount);
    ImGui::Text("SELL: %d", sellCount);

    ImGui::EndChild();
}

void Window::buildRightPanel()
{
    m_tradingDiary->buildPanel();
}

} // namespace trader::ui

