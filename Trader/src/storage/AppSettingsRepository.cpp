#include "trader/storage/AppSettingsRepository.h"
#include "trader/storage/Database.h"
#include "trader/core/Log.h"

#include <sqlite3.h>
#include <sstream>

namespace trader::storage {

AppSettingsRepository::AppSettingsRepository(Database& db)
    : m_db(db)
{
}

std::string AppSettingsRepository::getSetting(const std::string& key) const
{
    constexpr const char* query =
        "SELECT value FROM app_settings WHERE key = ?1;";

    sqlite3_stmt* statement = nullptr;
    if (sqlite3_prepare_v2(m_db.rawHandle(), query, -1, &statement, nullptr) != SQLITE_OK) {
        TRADER_LOG_WARN("Failed to prepare app_settings query");
        return "";
    }

    if (sqlite3_bind_text(statement, 1, key.c_str(), -1, SQLITE_STATIC) != SQLITE_OK) {
        sqlite3_finalize(statement);
        TRADER_LOG_WARN("Failed to bind key to app_settings query");
        return "";
    }

    std::string result;
    if (sqlite3_step(statement) == SQLITE_ROW) {
        const unsigned char* value = sqlite3_column_text(statement, 0);
        if (value) {
            result = reinterpret_cast<const char*>(value);
        }
    }

    sqlite3_finalize(statement);
    return result;
}

void AppSettingsRepository::setSetting(const std::string& key, const std::string& value)
{
    constexpr const char* query =
        "INSERT OR REPLACE INTO app_settings (key, value) VALUES (?1, ?2);";

    sqlite3_stmt* statement = nullptr;
    if (sqlite3_prepare_v2(m_db.rawHandle(), query, -1, &statement, nullptr) != SQLITE_OK) {
        TRADER_LOG_WARN("Failed to prepare app_settings insert query");
        return;
    }

    if (sqlite3_bind_text(statement, 1, key.c_str(), -1, SQLITE_STATIC) != SQLITE_OK ||
        sqlite3_bind_text(statement, 2, value.c_str(), -1, SQLITE_STATIC) != SQLITE_OK) {
        sqlite3_finalize(statement);
        TRADER_LOG_WARN("Failed to bind values to app_settings insert query");
        return;
    }

    if (sqlite3_step(statement) != SQLITE_DONE) {
        sqlite3_finalize(statement);
        TRADER_LOG_WARN("Failed to execute app_settings insert query");
        return;
    }

    sqlite3_finalize(statement);
    TRADER_LOG_DEBUG("Setting '{}' saved to app_settings", key);
}

bool AppSettingsRepository::hasSetting(const std::string& key) const
{
    constexpr const char* query =
        "SELECT COUNT(*) FROM app_settings WHERE key = ?1;";

    sqlite3_stmt* statement = nullptr;
    if (sqlite3_prepare_v2(m_db.rawHandle(), query, -1, &statement, nullptr) != SQLITE_OK) {
        return false;
    }

    if (sqlite3_bind_text(statement, 1, key.c_str(), -1, SQLITE_STATIC) != SQLITE_OK) {
        sqlite3_finalize(statement);
        return false;
    }

    bool exists = false;
    if (sqlite3_step(statement) == SQLITE_ROW) {
        exists = sqlite3_column_int64(statement, 0) > 0;
    }

    sqlite3_finalize(statement);
    return exists;
}

} // namespace trader::storage

