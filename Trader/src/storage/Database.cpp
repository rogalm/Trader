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

} // namespace

Database::Database(const std::filesystem::path& dbFilePath)
{
    const std::string filePath = dbFilePath.string();
    if (sqlite3_open(filePath.c_str(), &m_db) != SQLITE_OK) {
        throwSqliteError(m_db, "Failed to open SQLite database");
    }

    execute("PRAGMA foreign_keys = ON;");
}

Database::~Database()
{
    if (m_db != nullptr) {
        sqlite3_close(m_db);
    }
}

void Database::execute(std::string_view sql) const
{
    char* errorMessage = nullptr;
    const int rc = sqlite3_exec(m_db, sql.data(), nullptr, nullptr, &errorMessage);
    if (rc != SQLITE_OK) {
        const std::string message = errorMessage != nullptr ? errorMessage : "unknown sqlite error";
        sqlite3_free(errorMessage);
        throw std::runtime_error("SQLite execution failed: " + message);
    }
}

std::int64_t Database::queryInt64(std::string_view sql) const
{
    sqlite3_stmt* statement = nullptr;
    if (sqlite3_prepare_v2(m_db, sql.data(), static_cast<int>(sql.size()), &statement, nullptr) != SQLITE_OK) {
        throwSqliteError(m_db, "Failed to prepare SQLite query");
    }

    const int stepResult = sqlite3_step(statement);
    if (stepResult != SQLITE_ROW) {
        sqlite3_finalize(statement);
        throw std::runtime_error("SQLite query returned no rows");
    }

    const std::int64_t value = sqlite3_column_int64(statement, 0);
    sqlite3_finalize(statement);
    return value;
}

bool Database::tableExists(std::string_view tableName) const
{
    constexpr const char* query =
        "SELECT COUNT(*) FROM sqlite_master WHERE type='table' AND name = ?1;";

    sqlite3_stmt* statement = nullptr;
    if (sqlite3_prepare_v2(m_db, query, -1, &statement, nullptr) != SQLITE_OK) {
        throwSqliteError(m_db, "Failed to prepare table-exists query");
    }

    if (sqlite3_bind_text(statement, 1, tableName.data(), static_cast<int>(tableName.size()), SQLITE_TRANSIENT) != SQLITE_OK) {
        sqlite3_finalize(statement);
        throwSqliteError(m_db, "Failed to bind table name");
    }

    const int stepResult = sqlite3_step(statement);
    const bool exists = (stepResult == SQLITE_ROW) && (sqlite3_column_int64(statement, 0) > 0);
    sqlite3_finalize(statement);
    return exists;
}

} // namespace trader::storage

