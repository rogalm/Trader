#include "trader/ui/TradingDiary.h"
#include "trader/core/Log.h"
#include "trader/storage/IStorageBackend.h"
#include "trader/storage/ITransactionRepository.h"

#include <imgui.h>

namespace trader::ui {

TradingDiary::TradingDiary(trader::storage::IStorageBackend& backend)
    : m_backend(backend)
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
        if (ImGui::BeginTabItem("Stocks")) {
            buildStocksTab();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Options")) {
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
    ImGui::TextDisabled("Options trading coming soon...");
}

void TradingDiary::buildInputForm()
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

void TradingDiary::buildTransactionTable()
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


