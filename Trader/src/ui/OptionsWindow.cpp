#include "trader/ui/OptionsWindow.h"

#include <imgui.h>

namespace trader::ui {

OptionsWindow::OptionsWindow(AppSettings& appSettings)
    : m_appSettings(appSettings)
{
}

OptionsWindow::~OptionsWindow()
{
}

bool OptionsWindow::buildWindow()
{
    if (!m_isOpen) {
        return false;
    }

    ImGui::SetNextWindowSize(ImVec2(700.0f, 500.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(290.0f, 110.0f), ImGuiCond_FirstUseEver);

    bool isOpen = true;
    const ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoCollapse;

    if (ImGui::Begin("Options##OptionsWindow", &isOpen, windowFlags)) {
        if (!isOpen) {
            m_isOpen = false;
        }

        // Main layout: tree on left, settings panel on right
        if (ImGui::BeginTable("OptionsLayout", 2,
                              ImGuiTableFlags_Resizable | ImGuiTableFlags_BordersInnerV))
        {
            ImGui::TableSetupColumn("Categories", ImGuiTableColumnFlags_WidthFixed, 150.0f);
            ImGui::TableSetupColumn("Settings", ImGuiTableColumnFlags_WidthStretch);

            ImGui::TableNextColumn();
            buildTreeView();

            ImGui::TableNextColumn();
            buildSettingsPanel();

            ImGui::EndTable();
        }
    }
    ImGui::End();

    return m_isOpen;
}

void OptionsWindow::buildTreeView()
{
    ImGui::BeginChild("OptionsTreeView", ImVec2(0, 0), true);

    // View Options (category 0)
    const bool viewOptionsSelected = (m_selectedCategory == 0);

    if (ImGui::Selectable("View Options", viewOptionsSelected)) {
        m_selectedCategory = 0;
    }

    // Add more categories here in the future
    // if (ImGui::Selectable("Other Category", m_selectedCategory == 1)) {
    //     m_selectedCategory = 1;
    // }

    ImGui::EndChild();
}

void OptionsWindow::buildSettingsPanel()
{
    ImGui::BeginChild("SettingsPanel", ImVec2(0, 0), false);

    if (m_selectedCategory == 0) {
        buildViewOptionsPanel();
    }

    ImGui::EndChild();
}

void OptionsWindow::buildViewOptionsPanel()
{
    ImGui::TextUnformatted("View Options");
    ImGui::Separator();
    ImGui::Spacing();

    // Background Color
    ImGui::Text("Background Color:");
    ImGui::ColorEdit4("##BackgroundColor", m_appSettings.backgroundColor.data(),
                      ImGuiColorEditFlags_DisplayRGB);
    ImGui::Spacing();

    // Text Color
    ImGui::Text("Text Color:");
    ImGui::ColorEdit3("##TextColor", m_appSettings.textColor.data(),
                      ImGuiColorEditFlags_DisplayRGB);
    ImGui::Spacing();

    // Accent Color
    ImGui::Text("Accent Color:");
    ImGui::ColorEdit3("##AccentColor", m_appSettings.accentColor.data(),
                      ImGuiColorEditFlags_DisplayRGB);
    ImGui::Spacing();

    // Success Color
    ImGui::Text("Success Color:");
    ImGui::ColorEdit3("##SuccessColor", m_appSettings.successColor.data(),
                      ImGuiColorEditFlags_DisplayRGB);
    ImGui::Spacing();

    // Warning Color
    ImGui::Text("Warning Color:");
    ImGui::ColorEdit3("##WarningColor", m_appSettings.warningColor.data(),
                      ImGuiColorEditFlags_DisplayRGB);
    ImGui::Spacing();

    // Error Color
    ImGui::Text("Error Color:");
    ImGui::ColorEdit3("##ErrorColor", m_appSettings.errorColor.data(),
                      ImGuiColorEditFlags_DisplayRGB);
    ImGui::Spacing();

    // Buttons
    ImGui::Separator();
    if (ImGui::Button("Apply", ImVec2(100.0f, 0.0f))) {
        // Apply button logic can be added here if needed
    }
    ImGui::SameLine();
    if (ImGui::Button("Close", ImVec2(100.0f, 0.0f))) {
        close();
    }
}

} // namespace trader::ui


