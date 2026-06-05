#pragma once

#include "trader/storage/IStorageBackend.h"
#include "trader/storage/ITransactionRepository.h"
#include "trader/storage/MemoryAppSettingsRepository.h"

#include <memory>

namespace trader::storage {

/**
 * Remote storage backend (HTTP REST or gRPC).
 *
 * Takes ownership of a concrete ITransactionRepository stub.
 * The caller decides which transport to use:
 *
 *   // HTTP:
 *   auto repo = std::make_unique<HttpTransactionRepository>("https://api.example.com");
 *   RemoteStorageBackend backend(std::move(repo));
 *
 *   // gRPC:
 *   auto repo = std::make_unique<GrpcTransactionRepository>("api.example.com:50051");
 *   RemoteStorageBackend backend(std::move(repo));
 */
class RemoteStorageBackend : public IStorageBackend {
public:
    explicit RemoteStorageBackend(std::unique_ptr<ITransactionRepository> txRepo);

    ITransactionRepository& transactions() override;
    IAppSettingsRepository& appSettings() override;

private:
    std::unique_ptr<ITransactionRepository> m_txRepo;
    MemoryAppSettingsRepository             m_settingsRepo;
};

} // namespace trader::storage

