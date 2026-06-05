#pragma once

namespace trader::storage {

class ITransactionRepository;
class IAppSettingsRepository;

/**
 * Facade that groups all repositories under a single backend handle.
 *
 * Implementations:
 *   LocalStorageBackend  -> SQLite, all data local
 *   RemoteStorageBackend -> HTTP or gRPC, data on a central server
 *
 * All UI and business logic must depend only on this interface.
 * Switching backends at startup requires changing a single line in main.cpp.
 */
class IStorageBackend {
public:
    virtual ~IStorageBackend() = default;

    virtual ITransactionRepository& transactions() = 0;
    virtual IAppSettingsRepository& appSettings() = 0;

    // Future repositories can be added here without touching existing code:
    // virtual IPortfolioRepository&   portfolios() = 0;
};

} // namespace trader::storage

