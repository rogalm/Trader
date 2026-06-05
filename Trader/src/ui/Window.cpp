#include "trader/ui/Window.h"
#include "trader/core/Log.h"
#include "trader/storage/IStorageBackend.h"
#include "trader/ui/Localization.h"

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <cstdio>
#include <stdexcept>

namespace trader::ui {

Window::Window(int width, int height, const char* title,
               trader::storage::IStorageBackend& backend)
    : m_i18n(std::make_unique<I18n>(backend)),
      m_tradingDiary(std::make_unique<TradingDiary>(backend, m_appSettings)),
      m_optionsWindow(std::make_unique<OptionsWindow>(m_appSettings, *m_i18n))
{
    // Synchronize app settings with loaded language
    m_appSettings.language = m_i18n->getLanguage();
    TRADER_LOG_DEBUG("I18n initialized with language from database");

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

    if (ImGui::Begin(tr(m_appSettings.language, TextId::WorkspaceTitle), nullptr, appWindowFlags)) {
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

    if (ImGui::BeginMenu(tr(m_appSettings.language, TextId::MenuFile))) {
        ImGui::MenuItem(tr(m_appSettings.language, TextId::MenuNewEntry), nullptr, false, false);
        ImGui::MenuItem(tr(m_appSettings.language, TextId::MenuOpen),   nullptr, false, false);
        ImGui::Separator();
        if (ImGui::MenuItem(tr(m_appSettings.language, TextId::MenuExit))) {
            glfwSetWindowShouldClose(m_window, GLFW_TRUE);
        }
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu(tr(m_appSettings.language, TextId::MenuView))) {
        ImGui::MenuItem(tr(m_appSettings.language, TextId::MenuBackground), nullptr, false, false);
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu(tr(m_appSettings.language, TextId::MenuEdit))) {
        if (ImGui::MenuItem(tr(m_appSettings.language, TextId::MenuOptions))) {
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
        ImGui::ColorEdit4(tr(m_appSettings.language, TextId::ToolbarBackground), m_appSettings.backgroundColor.data(), ImGuiColorEditFlags_NoInputs);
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

    ImGui::TextUnformatted(tr(m_appSettings.language, TextId::Navigation));
    ImGui::Separator();
    const bool tradingDiarySelected = m_activePanel == ActivePanel::TradingDiary;
    if (ImGui::Selectable(tr(m_appSettings.language, TextId::TradingDiary), tradingDiarySelected)) {
        m_activePanel = ActivePanel::TradingDiary;
    }

    const bool riskManagerSelected = m_activePanel == ActivePanel::RiskManager;
    if (ImGui::Selectable(tr(m_appSettings.language, TextId::RiskManager), riskManagerSelected)) {
        m_activePanel = ActivePanel::RiskManager;
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::TextUnformatted(tr(m_appSettings.language, TextId::Summary));

    const auto& transactions = m_tradingDiary->getTransactions();
    const auto total = static_cast<int>(transactions.size());
    ImGui::Text("%s %d", tr(m_appSettings.language, TextId::Total), total);

    int buyCount  = 0;
    int sellCount = 0;
    for (const auto& tx : transactions) {
        if (tx.transactionType == "BUY") ++buyCount;
        else                             ++sellCount;
    }
    ImGui::Text("%s %d", tr(m_appSettings.language, TextId::BuyCount), buyCount);
    ImGui::Text("%s %d", tr(m_appSettings.language, TextId::SellCount), sellCount);

    ImGui::EndChild();
}

void Window::buildRightPanel()
{
    ImGui::BeginChild("ContentPanel", ImVec2(0.0f, 0.0f), false);

    switch (m_activePanel) {
    case ActivePanel::TradingDiary:
        ImGui::TextUnformatted(tr(m_appSettings.language, TextId::TradingDiary));
        ImGui::Separator();
        m_tradingDiary->buildPanel();
        break;
    case ActivePanel::RiskManager:
        buildRiskManagerPanel();
        break;
    }

    ImGui::EndChild();
}

void Window::buildRiskManagerPanel()
{
    ImGui::TextUnformatted(tr(m_appSettings.language, TextId::RiskManager));
    ImGui::Separator();
    ImGui::BeginChild("RiskManagerPanel", ImVec2(0.0f, 0.0f), false);
    ImGui::EndChild();
}

} // namespace trader::ui

