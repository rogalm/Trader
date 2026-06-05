#pragma once

#include "trader/storage/Transaction.h"
#include "trader/ui/AppSettings.h"

#include <array>
#include <vector>

namespace trader::storage { class IStorageBackend; }

namespace trader::ui {

/**
 * Trading Diary panel that displays transaction input form and transaction table.
 */
class TradingDiary {
public:
    TradingDiary(trader::storage::IStorageBackend& backend, AppSettings& appSettings);
    ~TradingDiary();

    TradingDiary(const TradingDiary&)            = delete;
    TradingDiary& operator=(const TradingDiary&) = delete;
    TradingDiary(TradingDiary&&)                 = delete;
    TradingDiary& operator=(TradingDiary&&)      = delete;

    void buildPanel();
    void refreshTransactions();
    const std::vector<trader::storage::Transaction>& getTransactions() const;

private:
    void buildStocksTab();
    void buildOptionsTab();
    void buildInputForm();
    void buildTransactionTable();

    trader::storage::IStorageBackend&         m_backend;
    AppSettings&                              m_appSettings;
    std::vector<trader::storage::Transaction> m_transactions;

    std::array<char, 16> m_dateInput{"2026-06-04"};
    std::array<char, 16> m_symbolInput{""};
    float                m_amountInput{0.0f};
    int                  m_typeIndex{0};          // 0 = BUY, 1 = SELL
    std::array<char, 8>  m_currencyInput{"USD"};
};

} // namespace trader::ui


