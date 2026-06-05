#pragma once

#include "trader/storage/AppSettingsRepository.h"
#include "trader/storage/Database.h"
#include "trader/storage/IStorageBackend.h"
#include "trader/storage/TransactionRepository.h"

#include <filesystem>

namespace trader::storage {

/**
 * SQLite-backed local storage backend.
 *
 * Owns the Database and all repositories.
 * Runs all pending migrations automatically in the constructor.
 */
class LocalStorageBackend : public IStorageBackend {
public:
    LocalStorageBackend(const std::filesystem::path& dbPath,
                        const std::filesystem::path& migrationsDir);

    ITransactionRepository& transactions() override;
    IAppSettingsRepository& appSettings() override;

private:
    Database                m_db;      // must be declared before repositories
    TransactionRepository   m_txRepo;
    AppSettingsRepository   m_settingsRepo;
};

} // namespace trader::storage

