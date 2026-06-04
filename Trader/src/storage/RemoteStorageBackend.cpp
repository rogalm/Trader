#include "trader/storage/RemoteStorageBackend.h"

namespace trader::storage {

RemoteStorageBackend::RemoteStorageBackend(std::unique_ptr<ITransactionRepository> txRepo)
    : m_txRepo(std::move(txRepo))
{}

ITransactionRepository& RemoteStorageBackend::transactions()
{
    return *m_txRepo;
}

} // namespace trader::storage

