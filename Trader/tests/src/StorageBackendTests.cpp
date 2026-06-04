#include "trader/storage/GrpcTransactionRepository.h"
#include "trader/storage/HttpTransactionRepository.h"
#include "trader/storage/IStorageBackend.h"
#include "trader/storage/LocalStorageBackend.h"
#include "trader/storage/RemoteStorageBackend.h"
#include "trader/storage/Transaction.h"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <filesystem>
#include <memory>

namespace {
std::filesystem::path makeTempDir()
{
    const auto ts = std::chrono::steady_clock::now().time_since_epoch().count();
    auto dir = std::filesystem::temp_directory_path()
               / ("trader-backend-tests-" + std::to_string(ts));
    std::filesystem::create_directories(dir);
    return dir;
}
} // namespace

// ---------------------------------------------------------------------------
// LocalStorageBackend
// ---------------------------------------------------------------------------
TEST_CASE("LocalStorageBackend: initializes and provides a working TransactionRepository",
          "[unit][storage][backend][local]")
{
    const auto tempDir = makeTempDir();

    {
        trader::storage::LocalStorageBackend backend(tempDir / "test.db", TRADER_MIGRATIONS_DIR);

        // accessible as IStorageBackend
        trader::storage::IStorageBackend& iface = backend;
        REQUIRE(iface.transactions().count() == 0);

        trader::storage::Transaction t;
        t.symbol          = "AAPL";
        t.tradeDate       = "2026-06-04";
        t.amount          = 100.0;
        t.transactionType = "BUY";
        t.currency        = "USD";
        iface.transactions().insert(t);
        REQUIRE(iface.transactions().count() == 1);
    }

    // Reopen — data must persist
    {
        trader::storage::LocalStorageBackend backend(tempDir / "test.db", TRADER_MIGRATIONS_DIR);
        REQUIRE(backend.transactions().count() == 1);
    }

    std::filesystem::remove_all(tempDir);
}

// ---------------------------------------------------------------------------
// RemoteStorageBackend (with HTTP stub)
// ---------------------------------------------------------------------------
TEST_CASE("RemoteStorageBackend: delegates to the provided repository stub (HTTP)",
          "[unit][storage][backend][remote]")
{
    auto txRepo = std::make_unique<trader::storage::HttpTransactionRepository>(
        "https://trader.example.com/api/v1");

    trader::storage::RemoteStorageBackend backend(std::move(txRepo));
    trader::storage::IStorageBackend&     iface = backend;

    trader::storage::Transaction t;
    t.symbol = "X"; t.tradeDate = "2026-06-04"; t.amount = 1.0;

    REQUIRE_THROWS_AS(iface.transactions().insert(t), std::logic_error);
    REQUIRE_THROWS_AS(iface.transactions().count(),   std::logic_error);
}

// ---------------------------------------------------------------------------
// RemoteStorageBackend (with gRPC stub)
// ---------------------------------------------------------------------------
TEST_CASE("RemoteStorageBackend: delegates to the provided repository stub (gRPC)",
          "[unit][storage][backend][remote]")
{
    auto txRepo = std::make_unique<trader::storage::GrpcTransactionRepository>(
        "trader.example.com:50051");

    trader::storage::RemoteStorageBackend backend(std::move(txRepo));
    trader::storage::IStorageBackend&     iface = backend;

    trader::storage::Transaction t;
    t.symbol = "X"; t.tradeDate = "2026-06-04"; t.amount = 1.0;

    REQUIRE_THROWS_AS(iface.transactions().insert(t), std::logic_error);
    REQUIRE_THROWS_AS(iface.transactions().findAll(), std::logic_error);
}

