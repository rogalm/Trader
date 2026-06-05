#include "trader/ui/OptionsWindow.h"
#include "trader/ui/I18n.h"
#include "trader/ui/Localization.h"

#include <imgui.h>

namespace trader::ui {

OptionsWindow::OptionsWindow(AppSettings& appSettings, I18n& i18n)
    : m_appSettings(appSettings), m_i18n(i18n)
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

    if (ImGui::Begin(tr(m_appSettings.language, TextId::OptionsWindowTitle), &isOpen, windowFlags)) {
        if (!isOpen) {
            m_isOpen = false;
        }

        // Main layout: tree on left, settings panel on right
        if (ImGui::BeginTable("OptionsLayout", 2,
                              ImGuiTableFlags_Resizable | ImGuiTableFlags_BordersInnerV))
        {
            ImGui::TableSetupColumn(tr(m_appSettings.language, TextId::SettingsRoot), ImGuiTableColumnFlags_WidthFixed, 170.0f);
            ImGui::TableSetupColumn(tr(m_appSettings.language, TextId::SettingsRoot), ImGuiTableColumnFlags_WidthStretch);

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

    if (ImGui::TreeNodeEx(tr(m_appSettings.language, TextId::SettingsRoot), ImGuiTreeNodeFlags_DefaultOpen)) {
        if (ImGui::Selectable(tr(m_appSettings.language, TextId::ViewOptions), m_selectedCategory == 0)) {
            m_selectedCategory = 0;
        }
        if (ImGui::Selectable(tr(m_appSettings.language, TextId::Language), m_selectedCategory == 1)) {
            m_selectedCategory = 1;
        }
        ImGui::TreePop();
    }

    ImGui::EndChild();
}

void OptionsWindow::buildSettingsPanel()
{
    ImGui::BeginChild("SettingsPanel", ImVec2(0, 0), false);

    if (m_selectedCategory == 0) {
        buildViewOptionsPanel();
    } else if (m_selectedCategory == 1) {
        buildLanguagePanel();
    }

    ImGui::EndChild();
}

void OptionsWindow::buildViewOptionsPanel()
{
    ImGui::TextUnformatted(tr(m_appSettings.language, TextId::ViewOptions));
    ImGui::Separator();
    ImGui::Spacing();

    ImGui::Text("%s:", tr(m_appSettings.language, TextId::BackgroundColor));
    ImGui::ColorEdit4("##BackgroundColor", m_appSettings.backgroundColor.data(),
                      ImGuiColorEditFlags_DisplayRGB);
    ImGui::Spacing();

    ImGui::Text("%s:", tr(m_appSettings.language, TextId::TextColor));
    ImGui::ColorEdit3("##TextColor", m_appSettings.textColor.data(),
                      ImGuiColorEditFlags_DisplayRGB);
    ImGui::Spacing();

    ImGui::Text("%s:", tr(m_appSettings.language, TextId::AccentColor));
    ImGui::ColorEdit3("##AccentColor", m_appSettings.accentColor.data(),
                      ImGuiColorEditFlags_DisplayRGB);
    ImGui::Spacing();

    ImGui::Text("%s:", tr(m_appSettings.language, TextId::SuccessColor));
    ImGui::ColorEdit3("##SuccessColor", m_appSettings.successColor.data(),
                      ImGuiColorEditFlags_DisplayRGB);
    ImGui::Spacing();

    ImGui::Text("%s:", tr(m_appSettings.language, TextId::WarningColor));
    ImGui::ColorEdit3("##WarningColor", m_appSettings.warningColor.data(),
                      ImGuiColorEditFlags_DisplayRGB);
    ImGui::Spacing();

    ImGui::Text("%s:", tr(m_appSettings.language, TextId::ErrorColor));
    ImGui::ColorEdit3("##ErrorColor", m_appSettings.errorColor.data(),
                      ImGuiColorEditFlags_DisplayRGB);
    ImGui::Spacing();

    // Buttons
    ImGui::Separator();
    if (ImGui::Button(tr(m_appSettings.language, TextId::Apply), ImVec2(100.0f, 0.0f))) {
        // Apply button logic can be added here if needed
    }
    ImGui::SameLine();
    if (ImGui::Button(tr(m_appSettings.language, TextId::Close), ImVec2(100.0f, 0.0f))) {
        close();
    }
}

void OptionsWindow::buildLanguagePanel()
{
    ImGui::TextUnformatted(tr(m_appSettings.language, TextId::Language));
    ImGui::Separator();
    ImGui::Spacing();

    int languageIndex = static_cast<int>(m_appSettings.language);

    if (ImGui::RadioButton(tr(m_appSettings.language, TextId::LanguageEnglish), languageIndex == 0)) {
        m_i18n.setLanguage(Language::English);
        m_appSettings.language = Language::English;
    }
    if (ImGui::RadioButton(tr(m_appSettings.language, TextId::LanguageGerman), languageIndex == 1)) {
        m_i18n.setLanguage(Language::German);
        m_appSettings.language = Language::German;
    }
}

} // namespace trader::ui


