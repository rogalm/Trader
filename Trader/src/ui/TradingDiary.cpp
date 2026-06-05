#include "trader/ui/TradingDiary.h"
#include "trader/core/Log.h"
#include "trader/storage/IStorageBackend.h"
#include "trader/storage/ITransactionRepository.h"
#include "trader/ui/Localization.h"

#include <imgui.h>

namespace trader::ui {

TradingDiary::TradingDiary(trader::storage::IStorageBackend& backend, AppSettings& appSettings)
    : m_backend(backend), m_appSettings(appSettings)
{
    refreshTransactions();
}

TradingDiary::~TradingDiary() = default;

void TradingDiary::refreshTransactions()
{
    m_transactions = m_backend.transactions().findAll();
}

const std::vector<trader::storage::Transaction>& TradingDiary::getTransactions() const
{
    return m_transactions;
}

void TradingDiary::buildPanel()
{
    ImGui::BeginChild("RightPanel", ImVec2(0.0f, 0.0f), false);

    if (ImGui::BeginTabBar("TradingDiaryTabs")) {
        if (ImGui::BeginTabItem(tr(m_appSettings.language, TextId::TradingDiaryTabStocks))) {
            buildStocksTab();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem(tr(m_appSettings.language, TextId::TradingDiaryTabOptions))) {
            buildOptionsTab();
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }

    ImGui::EndChild();
}

void TradingDiary::buildStocksTab()
{
    buildInputForm();
    ImGui::Spacing();
    ImGui::Separator();
    buildTransactionTable();
}

void TradingDiary::buildOptionsTab()
{
    ImGui::TextDisabled("%s", tr(m_appSettings.language, TextId::ComingSoon));
}

void TradingDiary::buildInputForm()
{
    ImGui::TextUnformatted(tr(m_appSettings.language, TextId::NewTransaction));
    ImGui::Separator();

    ImGui::SetNextItemWidth(160.0f);
    ImGui::InputText(tr(m_appSettings.language, TextId::Date),   m_dateInput.data(),   m_dateInput.size());
    ImGui::SameLine();
    ImGui::SetNextItemWidth(110.0f);
    ImGui::InputText(tr(m_appSettings.language, TextId::Symbol), m_symbolInput.data(), m_symbolInput.size());

    ImGui::SetNextItemWidth(160.0f);
    ImGui::InputFloat(tr(m_appSettings.language, TextId::Amount), &m_amountInput, 1.0f, 10.0f, "%.2f");
    ImGui::SameLine();
    const char* types[] = {
        tr(m_appSettings.language, TextId::TradeBuy),
        tr(m_appSettings.language, TextId::TradeSell)
    };
    ImGui::SetNextItemWidth(90.0f);
    ImGui::Combo(tr(m_appSettings.language, TextId::Type), &m_typeIndex, types, IM_ARRAYSIZE(types));
    ImGui::SameLine();
    ImGui::SetNextItemWidth(70.0f);
    ImGui::InputText(tr(m_appSettings.language, TextId::Currency), m_currencyInput.data(), m_currencyInput.size());

    if (ImGui::Button(tr(m_appSettings.language, TextId::AddTransaction))) {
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
    if (ImGui::Button(tr(m_appSettings.language, TextId::Clear))) {
        m_dateInput    = {"2026-06-04"};
        m_symbolInput  = {'\0'};
        m_amountInput  = 0.0f;
        m_typeIndex    = 0;
        m_currencyInput = {"USD"};
    }
}

void TradingDiary::buildTransactionTable()
{
    ImGui::Text("%s (%d)", tr(m_appSettings.language, TextId::TransactionsCount), static_cast<int>(m_transactions.size()));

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
    ImGui::TableSetupColumn(tr(m_appSettings.language, TextId::TableDate),     ImGuiTableColumnFlags_WidthFixed,   92.0f);
    ImGui::TableSetupColumn(tr(m_appSettings.language, TextId::TableSymbol),   ImGuiTableColumnFlags_WidthFixed,   70.0f);
    ImGui::TableSetupColumn(tr(m_appSettings.language, TextId::TableType),     ImGuiTableColumnFlags_WidthFixed,   56.0f);
    ImGui::TableSetupColumn(tr(m_appSettings.language, TextId::TableCurrency), ImGuiTableColumnFlags_WidthFixed,   46.0f);
    ImGui::TableSetupColumn(tr(m_appSettings.language, TextId::TableAmount),   ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn(tr(m_appSettings.language, TextId::TableDevice),   ImGuiTableColumnFlags_WidthFixed,   50.0f);
    ImGui::TableSetupColumn("##del",    ImGuiTableColumnFlags_WidthFixed,   22.0f);
    ImGui::TableHeadersRow();

    std::int64_t toDelete = 0;
    for (const auto& tx : m_transactions) {
        ImGui::TableNextRow();

        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted(tx.tradeDate.c_str());
        ImGui::TableSetColumnIndex(1); ImGui::TextUnformatted(tx.symbol.c_str());
        ImGui::TableSetColumnIndex(2); ImGui::TextUnformatted(tx.transactionType == "BUY"
            ? tr(m_appSettings.language, TextId::TradeBuy)
            : tr(m_appSettings.language, TextId::TradeSell));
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


