#include "trader/storage/TransactionRepository.h"

#include "trader/storage/Database.h"

#include <sqlite3.h>

#include <stdexcept>

namespace trader::storage {
namespace {

[[noreturn]] void throwSqliteError(sqlite3* db, std::string_view context)
{
    const char* message = sqlite3_errmsg(db);
    throw std::runtime_error(std::string(context) + ": " + (message != nullptr ? message : "unknown sqlite error"));
}

Transaction rowToTransaction(sqlite3_stmt* stmt)
{
    auto colText = [&](int col) -> std::string {
        const auto* text = reinterpret_cast<const char*>(sqlite3_column_text(stmt, col));
        return text != nullptr ? text : "";
    };

    Transaction t;
    t.id              = sqlite3_column_int64(stmt, 0);
    t.tradeDate       = colText(1);
    t.symbol          = colText(2);
    t.amount          = sqlite3_column_double(stmt, 3);
    t.createdAt       = colText(4);
    t.sourceDevice    = colText(5);
    t.transactionType = colText(6);
    t.currency        = colText(7);
    return t;
}

} // namespace

TransactionRepository::TransactionRepository(Database& db)
    : m_db(db)
{}

std::int64_t TransactionRepository::insert(Transaction& t)
{
    constexpr const char* sql = R"(
        INSERT INTO transactions (trade_date, symbol, amount, source_device, transaction_type, currency)
        VALUES (?1, ?2, ?3, ?4, ?5, ?6);
    )";

    sqlite3* raw = m_db.rawHandle();
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(raw, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throwSqliteError(raw, "TransactionRepository::insert prepare");
    }

    sqlite3_bind_text  (stmt, 1, t.tradeDate.c_str(),       -1, SQLITE_TRANSIENT);
    sqlite3_bind_text  (stmt, 2, t.symbol.c_str(),          -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 3, t.amount);
    sqlite3_bind_text  (stmt, 4, t.sourceDevice.c_str(),    -1, SQLITE_TRANSIENT);
    sqlite3_bind_text  (stmt, 5, t.transactionType.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text  (stmt, 6, t.currency.c_str(),        -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        sqlite3_finalize(stmt);
        throwSqliteError(raw, "TransactionRepository::insert step");
    }
    sqlite3_finalize(stmt);

    t.id = sqlite3_last_insert_rowid(raw);
    return t.id;
}

std::optional<Transaction> TransactionRepository::findById(std::int64_t id) const
{
    constexpr const char* sql = R"(
        SELECT id, trade_date, symbol, amount, created_at, source_device, transaction_type, currency
        FROM transactions WHERE id = ?1;
    )";

    sqlite3* raw = m_db.rawHandle();
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(raw, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throwSqliteError(raw, "TransactionRepository::findById prepare");
    }

    sqlite3_bind_int64(stmt, 1, id);

    std::optional<Transaction> result;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        result = rowToTransaction(stmt);
    }
    sqlite3_finalize(stmt);
    return result;
}

std::vector<Transaction> TransactionRepository::findAll() const
{
    constexpr const char* sql = R"(
        SELECT id, trade_date, symbol, amount, created_at, source_device, transaction_type, currency
        FROM transactions ORDER BY trade_date DESC, id DESC;
    )";

    sqlite3* raw = m_db.rawHandle();
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(raw, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throwSqliteError(raw, "TransactionRepository::findAll prepare");
    }

    std::vector<Transaction> results;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        results.push_back(rowToTransaction(stmt));
    }
    sqlite3_finalize(stmt);
    return results;
}

std::vector<Transaction> TransactionRepository::findBySymbol(const std::string& symbol) const
{
    constexpr const char* sql = R"(
        SELECT id, trade_date, symbol, amount, created_at, source_device, transaction_type, currency
        FROM transactions WHERE symbol = ?1 ORDER BY trade_date DESC, id DESC;
    )";

    sqlite3* raw = m_db.rawHandle();
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(raw, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throwSqliteError(raw, "TransactionRepository::findBySymbol prepare");
    }

    sqlite3_bind_text(stmt, 1, symbol.c_str(), -1, SQLITE_TRANSIENT);

    std::vector<Transaction> results;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        results.push_back(rowToTransaction(stmt));
    }
    sqlite3_finalize(stmt);
    return results;
}

bool TransactionRepository::update(const Transaction& t)
{
    constexpr const char* sql = R"(
        UPDATE transactions
        SET trade_date = ?1, symbol = ?2, amount = ?3, source_device = ?4,
            transaction_type = ?5, currency = ?6
        WHERE id = ?7;
    )";

    sqlite3* raw = m_db.rawHandle();
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(raw, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throwSqliteError(raw, "TransactionRepository::update prepare");
    }

    sqlite3_bind_text  (stmt, 1, t.tradeDate.c_str(),       -1, SQLITE_TRANSIENT);
    sqlite3_bind_text  (stmt, 2, t.symbol.c_str(),          -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 3, t.amount);
    sqlite3_bind_text  (stmt, 4, t.sourceDevice.c_str(),    -1, SQLITE_TRANSIENT);
    sqlite3_bind_text  (stmt, 5, t.transactionType.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text  (stmt, 6, t.currency.c_str(),        -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64 (stmt, 7, t.id);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        sqlite3_finalize(stmt);
        throwSqliteError(raw, "TransactionRepository::update step");
    }

    const bool changed = sqlite3_changes(raw) > 0;
    sqlite3_finalize(stmt);
    return changed;
}

bool TransactionRepository::remove(std::int64_t id)
{
    constexpr const char* sql = "DELETE FROM transactions WHERE id = ?1;";

    sqlite3* raw = m_db.rawHandle();
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(raw, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throwSqliteError(raw, "TransactionRepository::remove prepare");
    }

    sqlite3_bind_int64(stmt, 1, id);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        sqlite3_finalize(stmt);
        throwSqliteError(raw, "TransactionRepository::remove step");
    }

    const bool changed = sqlite3_changes(raw) > 0;
    sqlite3_finalize(stmt);
    return changed;
}

std::int64_t TransactionRepository::count() const
{
    return m_db.queryInt64("SELECT COUNT(*) FROM transactions;");
}

} // namespace trader::storage









