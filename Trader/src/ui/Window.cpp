#include "trader/ui/Window.h"
#include "trader/core/Log.h"

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <cstdio>
#include <cmath>
#include <stdexcept>

namespace trader::ui {

Window::Window(int width, int height, const char* title)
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
    glfwSwapInterval(1); // Enable vsync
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
        glClearColor(m_clearColor[0], m_clearColor[1], m_clearColor[2], m_clearColor[3]);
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
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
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
}

void Window::buildMenuBar()
{
    if (!ImGui::BeginMenuBar()) {
        return;
    }

    if (ImGui::BeginMenu("File")) {
        ImGui::MenuItem("New Entry", nullptr, false, false);
        ImGui::MenuItem("Open...", nullptr, false, false);
        ImGui::Separator();
        if (ImGui::MenuItem("Exit")) {
            glfwSetWindowShouldClose(m_window, GLFW_TRUE);
        }
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("View")) {
        ImGui::MenuItem("Show Chart", nullptr, &m_showChart);
        ImGui::EndMenu();
    }

    ImGui::EndMenuBar();
}

void Window::buildToolbar()
{
    const float toolbarHeight = 40.0f;
    if (ImGui::BeginChild("Toolbar", ImVec2(0.0f, toolbarHeight), false, ImGuiWindowFlags_NoScrollbar)) {
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.0f, 8.0f));
        ImGui::Button("New");
        ImGui::SameLine();
        ImGui::Button("Save");
        ImGui::SameLine();
        ImGui::Checkbox("Show Chart", &m_showChart);
        ImGui::SameLine();
        ImGui::SetNextItemWidth(220.0f);
        ImGui::ColorEdit3("Background", m_clearColor, ImGuiColorEditFlags_NoInputs);
        ImGui::PopStyleVar();
    }
    ImGui::EndChild();
}

void Window::buildMainLayout()
{
    if (ImGui::BeginTable("MainSplit", 2, ImGuiTableFlags_Resizable | ImGuiTableFlags_BordersInnerV)) {
        ImGui::TableSetupColumn("Left", ImGuiTableColumnFlags_WidthFixed, 300.0f);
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
    ImGui::TextUnformatted("Quick Info");
    ImGui::Text("Date: %s", m_dateInput.data());
    ImGui::Text("Name: %s", m_nameInput.data());
    ImGui::Text("Amount: %.2f", m_amountInput);
    ImGui::EndChild();
}

void Window::buildRightPanel()
{
    ImGui::BeginChild("RightPanel", ImVec2(0.0f, 0.0f), false);

    ImGui::TextUnformatted("Capture Data");
    ImGui::Separator();

    ImGui::SetNextItemWidth(220.0f);
    ImGui::InputText("Date", m_dateInput.data(), m_dateInput.size());

    ImGui::SetNextItemWidth(320.0f);
    ImGui::InputText("Name", m_nameInput.data(), m_nameInput.size());

    ImGui::SetNextItemWidth(180.0f);
    ImGui::InputFloat("Amount", &m_amountInput, 1.0f, 10.0f, "%.2f");

    if (ImGui::Button("Clear")) {
        m_dateInput = {'\0'};
        m_nameInput = {'\0'};
        m_amountInput = 0.0f;
    }

    if (m_showChart) {
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::TextUnformatted("Amount Preview");

        float chartValues[64]{};
        for (int i = 0; i < 64; ++i) {
            chartValues[i] = m_amountInput + 0.25f * std::sin(static_cast<float>(i) * 0.3f);
        }
        ImGui::PlotLines("##amountTrend", chartValues, 64, 0, nullptr, m_amountInput - 2.0f, m_amountInput + 2.0f, ImVec2(-1.0f, 140.0f));
    }

    ImGui::EndChild();
}

} // namespace trader::ui

