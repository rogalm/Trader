#include "trader/storage/LocalStorageBackend.h"

#include "trader/storage/Migration.h"

namespace trader::storage {

LocalStorageBackend::LocalStorageBackend(const std::filesystem::path& dbPath,
                                         const std::filesystem::path& migrationsDir)
    : m_db(dbPath)
    , m_txRepo(m_db)
{
    MigrationRunner::migrate(m_db, migrationsDir);
}

ITransactionRepository& LocalStorageBackend::transactions()
{
    return m_txRepo;
}

} // namespace trader::storage

