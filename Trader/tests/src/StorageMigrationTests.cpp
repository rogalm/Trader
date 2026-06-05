#include "trader/storage/Database.h"
#include "trader/storage/Migration.h"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <filesystem>
#include <string>

namespace {
std::filesystem::path makeUniqueTempDir()
{
    const auto timestamp = std::chrono::steady_clock::now().time_since_epoch().count();
    auto dir = std::filesystem::temp_directory_path() / ("trader-storage-tests-" + std::to_string(timestamp));
    std::filesystem::create_directories(dir);
    return dir;
}
}

TEST_CASE("MigrationRunner applies all local schema migrations", "[unit][storage][migration]")
{
    const auto tempDir = makeUniqueTempDir();
    const auto dbFile = tempDir / "test.db";

    trader::storage::Database database(dbFile);

    REQUIRE_NOTHROW(trader::storage::MigrationRunner::migrate(database, TRADER_MIGRATIONS_DIR));
    REQUIRE(database.tableExists("schema_migrations"));
    REQUIRE(database.tableExists("transactions"));
    REQUIRE(database.tableExists("app_settings"));

    const auto appliedCount = database.queryInt64("SELECT COUNT(*) FROM schema_migrations;");
    REQUIRE(appliedCount == 4);

    // Idempotency: running again must be a no-op
    REQUIRE_NOTHROW(trader::storage::MigrationRunner::migrate(database, TRADER_MIGRATIONS_DIR));
    REQUIRE(database.queryInt64("SELECT COUNT(*) FROM schema_migrations;") == 4);

    // V002 columns
    REQUIRE(database.queryInt64(
        "SELECT COUNT(*) FROM pragma_table_info('transactions') WHERE name='source_device';") == 1);

    // V003 columns
    REQUIRE(database.queryInt64(
        "SELECT COUNT(*) FROM pragma_table_info('transactions') WHERE name='transaction_type';") == 1);
    REQUIRE(database.queryInt64(
        "SELECT COUNT(*) FROM pragma_table_info('transactions') WHERE name='currency';") == 1);

    // V004 - app_settings table exists with default language
    const auto defaultLanguage = database.queryInt64(
        "SELECT COUNT(*) FROM app_settings WHERE key='language' AND value='English';");
    REQUIRE(defaultLanguage == 1);

    std::filesystem::remove_all(tempDir);
}



