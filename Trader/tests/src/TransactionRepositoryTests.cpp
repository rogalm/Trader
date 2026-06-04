#include "trader/storage/Database.h"
#include "trader/storage/GrpcTransactionRepository.h"
#include "trader/storage/HttpTransactionRepository.h"
#include "trader/storage/ITransactionRepository.h"
#include "trader/storage/Migration.h"
#include "trader/storage/Transaction.h"
#include "trader/storage/TransactionRepository.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <chrono>
#include <filesystem>

namespace {

struct RepoFixture {
    std::filesystem::path tempDir;
    trader::storage::Database db;
    trader::storage::TransactionRepository concreteRepo;
    trader::storage::ITransactionRepository& repo; // all tests use the interface

    RepoFixture()
        : tempDir(makeTempDir())
        , db(tempDir / "test.db")
        , concreteRepo(db)
        , repo(concreteRepo)
    {
        trader::storage::MigrationRunner::migrate(db, TRADER_MIGRATIONS_DIR);
    }

    ~RepoFixture()
    {
        std::filesystem::remove_all(tempDir);
    }

    static trader::storage::Transaction makeTransaction(
        const std::string& symbol = "AAPL",
        const std::string& date   = "2026-06-04",
        double             amount = 100.0)
    {
        trader::storage::Transaction t;
        t.symbol    = symbol;
        t.tradeDate = date;
        t.amount    = amount;
        return t;
    }

private:
    static std::filesystem::path makeTempDir()
    {
        const auto ts = std::chrono::steady_clock::now().time_since_epoch().count();
        auto dir = std::filesystem::temp_directory_path()
                   / ("trader-repo-tests-" + std::to_string(ts));
        std::filesystem::create_directories(dir);
        return dir;
    }
};

} // namespace

// ---------------------------------------------------------------------------
// INSERT / findById
// ---------------------------------------------------------------------------
TEST_CASE("TransactionRepository: insert assigns id and findById retrieves it",
          "[unit][storage][repository]")
{
    RepoFixture f;

    auto t = RepoFixture::makeTransaction("AAPL", "2026-06-04", 1500.50);
    const auto id = f.repo.insert(t);

    REQUIRE(id > 0);
    REQUIRE(t.id == id);

    const auto found = f.repo.findById(id);
    REQUIRE(found.has_value());
    REQUIRE(found->symbol    == "AAPL");
    REQUIRE(found->tradeDate == "2026-06-04");
    REQUIRE_THAT(found->amount, Catch::Matchers::WithinAbs(1500.50, 0.001));
    REQUIRE(found->sourceDevice == "local");
}

TEST_CASE("TransactionRepository: findById returns nullopt for unknown id",
          "[unit][storage][repository]")
{
    RepoFixture f;
    REQUIRE_FALSE(f.repo.findById(999).has_value());
}

// ---------------------------------------------------------------------------
// findAll / count
// ---------------------------------------------------------------------------
TEST_CASE("TransactionRepository: findAll returns entries ordered by date DESC",
          "[unit][storage][repository]")
{
    RepoFixture f;

    auto t1 = RepoFixture::makeTransaction("GOOG", "2026-01-01", 200.0);
    auto t2 = RepoFixture::makeTransaction("MSFT", "2026-06-04", 350.0);
    f.repo.insert(t1);
    f.repo.insert(t2);

    const auto all = f.repo.findAll();
    REQUIRE(all.size() == 2);
    REQUIRE(all[0].symbol == "MSFT"); // newer date first
    REQUIRE(all[1].symbol == "GOOG");
    REQUIRE(f.repo.count() == 2);
}

// ---------------------------------------------------------------------------
// findBySymbol
// ---------------------------------------------------------------------------
TEST_CASE("TransactionRepository: findBySymbol filters correctly",
          "[unit][storage][repository]")
{
    RepoFixture f;

    for (int i = 0; i < 3; ++i) {
        auto t = RepoFixture::makeTransaction("AAPL", "2026-06-04", static_cast<double>(i) * 50.0);
        f.repo.insert(t);
    }
    auto tGoog = RepoFixture::makeTransaction("GOOG", "2026-06-04", 99.0);
    f.repo.insert(tGoog);

    REQUIRE(f.repo.findBySymbol("AAPL").size() == 3);
    REQUIRE(f.repo.findBySymbol("GOOG").size() == 1);
    REQUIRE(f.repo.findBySymbol("TSLA").empty());
}

// ---------------------------------------------------------------------------
// update
// ---------------------------------------------------------------------------
TEST_CASE("TransactionRepository: update changes fields and returns true",
          "[unit][storage][repository]")
{
    RepoFixture f;

    auto t = RepoFixture::makeTransaction("AAPL", "2026-06-04", 100.0);
    f.repo.insert(t);

    t.amount    = 999.99;
    t.symbol    = "AAPL_MOD";
    t.tradeDate = "2026-12-31";
    REQUIRE(f.repo.update(t));

    const auto found = f.repo.findById(t.id);
    REQUIRE(found.has_value());
    REQUIRE(found->symbol    == "AAPL_MOD");
    REQUIRE(found->tradeDate == "2026-12-31");
    REQUIRE_THAT(found->amount, Catch::Matchers::WithinAbs(999.99, 0.001));
}

TEST_CASE("TransactionRepository: update returns false for unknown id",
          "[unit][storage][repository]")
{
    RepoFixture f;

    trader::storage::Transaction ghost;
    ghost.id        = 9999;
    ghost.symbol    = "X";
    ghost.tradeDate = "2026-01-01";
    ghost.amount    = 1.0;

    REQUIRE_FALSE(f.repo.update(ghost));
}

// ---------------------------------------------------------------------------
// remove
// ---------------------------------------------------------------------------
TEST_CASE("TransactionRepository: remove deletes row and returns true",
          "[unit][storage][repository]")
{
    RepoFixture f;

    auto t = RepoFixture::makeTransaction();
    f.repo.insert(t);

    REQUIRE(f.repo.count() == 1);
    REQUIRE(f.repo.remove(t.id));
    REQUIRE(f.repo.count() == 0);
    REQUIRE_FALSE(f.repo.findById(t.id).has_value());
}

// ---------------------------------------------------------------------------
// GrpcTransactionRepository stub – mirrors the HTTP stub test above.
// ---------------------------------------------------------------------------
TEST_CASE("GrpcTransactionRepository: all operations throw logic_error (stub)",
          "[unit][storage][grpc]")
{
    trader::storage::GrpcTransactionRepository grpcRepo("trader.example.com:50051");

    trader::storage::ITransactionRepository& iface = grpcRepo;

    trader::storage::Transaction t;
    t.symbol    = "TEST";
    t.tradeDate = "2026-06-04";
    t.amount    = 1.0;

    REQUIRE_THROWS_AS(iface.insert(t),         std::logic_error);
    REQUIRE_THROWS_AS(iface.findById(1),        std::logic_error);
    REQUIRE_THROWS_AS(iface.findAll(),          std::logic_error);
    REQUIRE_THROWS_AS(iface.findBySymbol("X"),  std::logic_error);
    REQUIRE_THROWS_AS(iface.update(t),          std::logic_error);
    REQUIRE_THROWS_AS(iface.remove(1),          std::logic_error);
    REQUIRE_THROWS_AS(iface.count(),            std::logic_error);
}

TEST_CASE("TransactionRepository: transaction_type and currency are stored and retrieved",
          "[unit][storage][repository]")
{
    RepoFixture f;

    auto t = RepoFixture::makeTransaction("TSLA", "2026-06-04", 250.0);
    t.transactionType = "SELL";
    t.currency        = "EUR";
    f.repo.insert(t);

    const auto found = f.repo.findById(t.id);
    REQUIRE(found.has_value());
    REQUIRE(found->transactionType == "SELL");
    REQUIRE(found->currency        == "EUR");
}

// ---------------------------------------------------------------------------
// HttpTransactionRepository stub – verifies the interface contract compiles
// and that all methods throw until a real HTTP backend is wired in.
// ---------------------------------------------------------------------------
TEST_CASE("HttpTransactionRepository: all operations throw logic_error (stub)",
          "[unit][storage][http]")
{
    trader::storage::HttpTransactionRepository httpRepo("https://trader.example.com/api/v1");

    trader::storage::ITransactionRepository& iface = httpRepo;

    trader::storage::Transaction t;
    t.symbol    = "TEST";
    t.tradeDate = "2026-06-04";
    t.amount    = 1.0;

    REQUIRE_THROWS_AS(iface.insert(t),         std::logic_error);
    REQUIRE_THROWS_AS(iface.findById(1),        std::logic_error);
    REQUIRE_THROWS_AS(iface.findAll(),          std::logic_error);
    REQUIRE_THROWS_AS(iface.findBySymbol("X"),  std::logic_error);
    REQUIRE_THROWS_AS(iface.update(t),          std::logic_error);
    REQUIRE_THROWS_AS(iface.remove(1),          std::logic_error);
    REQUIRE_THROWS_AS(iface.count(),            std::logic_error);
}









