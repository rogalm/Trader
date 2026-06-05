#include "trader/storage/LocalStorageBackend.h"

#include "trader/storage/Migration.h"

namespace trader::storage {

LocalStorageBackend::LocalStorageBackend(const std::filesystem::path& dbPath,
                                         const std::filesystem::path& migrationsDir)
    : m_db(dbPath)
    , m_txRepo(m_db)
    , m_settingsRepo(m_db)
{
    MigrationRunner::migrate(m_db, migrationsDir);
}

ITransactionRepository& LocalStorageBackend::transactions()
{
    return m_txRepo;
}

IAppSettingsRepository& LocalStorageBackend::appSettings()
{
    return m_settingsRepo;
}

} // namespace trader::storage

