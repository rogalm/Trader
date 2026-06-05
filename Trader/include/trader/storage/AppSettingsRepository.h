#pragma once

#include "trader/storage/IAppSettingsRepository.h"

namespace trader::storage {

class Database;

/**
 * SQLite-backed repository for application settings.
 * Stores key-value pairs in the app_settings table.
 */
class AppSettingsRepository : public IAppSettingsRepository {
public:
    explicit AppSettingsRepository(Database& db);

    std::string getSetting(const std::string& key) const override;
    void setSetting(const std::string& key, const std::string& value) override;
    bool hasSetting(const std::string& key) const override;

private:
    Database& m_db;
};

} // namespace trader::storage

