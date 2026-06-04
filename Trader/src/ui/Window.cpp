#include "trader/ui/Window.h"
#include "trader/core/Log.h"
#include "trader/storage/IStorageBackend.h"
#include "trader/storage/ITransactionRepository.h"
#include "trader/storage/Transaction.h"

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <cstdio>
#include <stdexcept>

namespace trader::ui {

Window::Window(int width, int height, const char* title,
               trader::storage::IStorageBackend& backend)
    : m_backend(backend)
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

    refreshTransactions();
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

void Window::refreshTransactions()
{
    m_transactions = m_backend.transactions().findAll();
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

    ImGui::EndMenuBar();
}

void Window::buildToolbar()
{
    if (ImGui::BeginChild("Toolbar", ImVec2(0.0f, 40.0f), false,
                          ImGuiWindowFlags_NoScrollbar))
    {
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.0f, 8.0f));
        ImGui::SetNextItemWidth(220.0f);
        ImGui::ColorEdit3("Background", m_clearColor, ImGuiColorEditFlags_NoInputs);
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

    const auto total = static_cast<int>(m_transactions.size());
    ImGui::Text("Total: %d", total);

    int buyCount  = 0;
    int sellCount = 0;
    for (const auto& tx : m_transactions) {
        if (tx.transactionType == "BUY") ++buyCount;
        else                             ++sellCount;
    }
    ImGui::Text("BUY:  %d", buyCount);
    ImGui::Text("SELL: %d", sellCount);

    ImGui::EndChild();
}

void Window::buildRightPanel()
{
    ImGui::BeginChild("RightPanel", ImVec2(0.0f, 0.0f), false);
    buildInputForm();
    ImGui::Spacing();
    ImGui::Separator();
    buildTransactionTable();
    ImGui::EndChild();
}

void Window::buildInputForm()
{
    ImGui::TextUnformatted("New Transaction");
    ImGui::Separator();

    ImGui::SetNextItemWidth(160.0f);
    ImGui::InputText("Date##tx",   m_dateInput.data(),   m_dateInput.size());
    ImGui::SameLine();
    ImGui::SetNextItemWidth(110.0f);
    ImGui::InputText("Symbol##tx", m_symbolInput.data(), m_symbolInput.size());

    ImGui::SetNextItemWidth(160.0f);
    ImGui::InputFloat("Amount##tx", &m_amountInput, 1.0f, 10.0f, "%.2f");
    ImGui::SameLine();
    const char* types[] = {"BUY", "SELL"};
    ImGui::SetNextItemWidth(90.0f);
    ImGui::Combo("Type##tx", &m_typeIndex, types, IM_ARRAYSIZE(types));
    ImGui::SameLine();
    ImGui::SetNextItemWidth(70.0f);
    ImGui::InputText("CCY##tx", m_currencyInput.data(), m_currencyInput.size());

    if (ImGui::Button("Add Transaction")) {
        trader::storage::Transaction t;
        t.tradeDate       = m_dateInput.data();
        t.symbol          = m_symbolInput.data();
        t.amount          = static_cast<double>(m_amountInput);
        t.transactionType = (m_typeIndex == 0) ? "BUY" : "SELL";
        t.currency        = m_currencyInput.data();
        m_backend.transactions().insert(t);
        refreshTransactions();
        TRADER_LOG_INFO("Transaction added: {} {} {} {:.2f} {}",
                        t.tradeDate, t.symbol, t.transactionType, t.amount, t.currency);
    }
    ImGui::SameLine();
    if (ImGui::Button("Clear##tx")) {
        m_dateInput    = {"2026-06-04"};
        m_symbolInput  = {'\0'};
        m_amountInput  = 0.0f;
        m_typeIndex    = 0;
        m_currencyInput = {"USD"};
    }
}

void Window::buildTransactionTable()
{
    ImGui::Text("Transactions (%d)", static_cast<int>(m_transactions.size()));

    constexpr ImGuiTableFlags kTableFlags =
        ImGuiTableFlags_Borders       |
        ImGuiTableFlags_RowBg         |
        ImGuiTableFlags_ScrollY       |
        ImGuiTableFlags_SizingFixedFit;

    const float tableHeight = ImGui::GetContentRegionAvail().y;
    if (!ImGui::BeginTable("##txTable", 7, kTableFlags, ImVec2(0.0f, tableHeight))) {
        return;
    }

    ImGui::TableSetupScrollFreeze(0, 1);
    ImGui::TableSetupColumn("Date",     ImGuiTableColumnFlags_WidthFixed,   92.0f);
    ImGui::TableSetupColumn("Symbol",   ImGuiTableColumnFlags_WidthFixed,   70.0f);
    ImGui::TableSetupColumn("Type",     ImGuiTableColumnFlags_WidthFixed,   46.0f);
    ImGui::TableSetupColumn("CCY",      ImGuiTableColumnFlags_WidthFixed,   46.0f);
    ImGui::TableSetupColumn("Amount",   ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn("Device",   ImGuiTableColumnFlags_WidthFixed,   50.0f);
    ImGui::TableSetupColumn("##del",    ImGuiTableColumnFlags_WidthFixed,   22.0f);
    ImGui::TableHeadersRow();

    std::int64_t toDelete = 0;
    for (const auto& tx : m_transactions) {
        ImGui::TableNextRow();

        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted(tx.tradeDate.c_str());
        ImGui::TableSetColumnIndex(1); ImGui::TextUnformatted(tx.symbol.c_str());
        ImGui::TableSetColumnIndex(2); ImGui::TextUnformatted(tx.transactionType.c_str());
        ImGui::TableSetColumnIndex(3); ImGui::TextUnformatted(tx.currency.c_str());
        ImGui::TableSetColumnIndex(4); ImGui::Text("%.2f", tx.amount);
        ImGui::TableSetColumnIndex(5); ImGui::TextUnformatted(tx.sourceDevice.c_str());
        ImGui::TableSetColumnIndex(6);
        ImGui::PushID(static_cast<int>(tx.id));
        if (ImGui::SmallButton("X")) {
            toDelete = tx.id;
        }
        ImGui::PopID();
    }

    ImGui::EndTable();

    if (toDelete > 0) {
        m_backend.transactions().remove(toDelete);
        refreshTransactions();
        TRADER_LOG_INFO("Transaction {} deleted", toDelete);
    }
}

} // namespace trader::ui

