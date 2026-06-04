#include "trader/core/Log.h"
#include "trader/storage/GrpcTransactionRepository.h"
#include "trader/storage/HttpTransactionRepository.h"
#include "trader/storage/LocalStorageBackend.h"
#include "trader/storage/RemoteStorageBackend.h"
#include "trader/ui/Window.h"

#include <cstdio>
#include <filesystem>
#include <stdexcept>

int main()
{
    trader::core::Log::init(TRADER_LOG_DIR);
    TRADER_LOG_INFO("Trader starting up — log directory: {}", TRADER_LOG_DIR);

    try {
        std::filesystem::create_directories(TRADER_DATA_DIR);
        const auto dbPath = std::filesystem::path(TRADER_DATA_DIR) / "trader.db";

        // -------------------------------------------------------------------
        // Storage backend — swap exactly these lines to change the backend.
        // The Window and all other code depend only on IStorageBackend.
        //
        //  Option A  local SQLite (current):
        trader::storage::LocalStorageBackend storage(dbPath, TRADER_MIGRATIONS_DIR);
        //
        //  Option B  central HTTP REST (future):
        //  auto txRepo = std::make_unique<trader::storage::HttpTransactionRepository>(
        //      "https://trader.example.com/api/v1");
        //  trader::storage::RemoteStorageBackend storage(std::move(txRepo));
        //
        //  Option C  central gRPC (future):
        //  auto txRepo = std::make_unique<trader::storage::GrpcTransactionRepository>(
        //      "trader.example.com:50051");
        //  trader::storage::RemoteStorageBackend storage(std::move(txRepo));
        // -------------------------------------------------------------------

        TRADER_LOG_INFO("Storage ready — {} transactions",
                        storage.transactions().count());

        trader::ui::Window window(1280, 720, "Trader", storage);
        TRADER_LOG_INFO("Window created successfully");
        window.run();

    } catch (const std::exception& e) {
        TRADER_LOG_CRITICAL("Fatal error: {}", e.what());
        std::fprintf(stderr, "Fatal error: %s\n", e.what());
        return 1;
    }

    TRADER_LOG_INFO("Trader shut down cleanly");
    return 0;
}