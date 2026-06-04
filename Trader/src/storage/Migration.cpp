#include "trader/storage/Migration.h"

#include "trader/storage/Database.h"

#include <sqlite3.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace trader::storage {
namespace {

struct MigrationFile {
    int version;
    std::string name;          // filename stem, e.g. "V001__create_transactions_table"
    std::filesystem::path path;
};

[[noreturn]] void throwSqliteError(sqlite3* db, std::string_view context)
{
    const char* message = sqlite3_errmsg(db);
    throw std::runtime_error(std::string(context) + ": " + (message != nullptr ? message : "unknown sqlite error"));
}

// Parse version number from stem "V{N}__<name>" -> N
std::optional<int> parseVersion(const std::string& stem)
{
    if (stem.empty() || stem[0] != 'V') return std::nullopt;
    const auto sep = stem.find("__");
    if (sep == std::string::npos) return std::nullopt;
    try {
        return std::stoi(stem.substr(1, sep - 1));
    } catch (...) {
        return std::nullopt;
    }
}

std::string readFile(const std::filesystem::path& path)
{
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open migration file: " + path.string());
    }
    std::ostringstream buf;
    buf << file.rdbuf();
    return buf.str();
}

std::vector<MigrationFile> collectMigrations(const std::filesystem::path& migrationsDir)
{
    if (!std::filesystem::is_directory(migrationsDir)) {
        throw std::runtime_error("Migrations directory not found: " + migrationsDir.string());
    }

    std::vector<MigrationFile> migrations;
    for (const auto& entry : std::filesystem::directory_iterator(migrationsDir)) {
        if (!entry.is_regular_file()) continue;
        if (entry.path().extension() != ".sql") continue;

        const std::string stem = entry.path().stem().string();
        const auto version = parseVersion(stem);
        if (!version.has_value()) continue;

        migrations.push_back({*version, stem, entry.path()});
    }

    std::sort(migrations.begin(), migrations.end(),
              [](const MigrationFile& a, const MigrationFile& b) {
                  return a.version < b.version;
              });
    return migrations;
}

bool migrationApplied(sqlite3* db, int version)
{
    constexpr const char* query =
        "SELECT COUNT(*) FROM schema_migrations WHERE version = ?1;";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, query, -1, &stmt, nullptr) != SQLITE_OK) {
        throwSqliteError(db, "migration lookup prepare");
    }

    if (sqlite3_bind_int(stmt, 1, version) != SQLITE_OK) {
        sqlite3_finalize(stmt);
        throwSqliteError(db, "migration lookup bind");
    }

    const int rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        sqlite3_finalize(stmt);
        throw std::runtime_error("Failed to read migration lookup result");
    }

    const bool applied = sqlite3_column_int64(stmt, 0) > 0;
    sqlite3_finalize(stmt);
    return applied;
}

void recordMigration(sqlite3* db, int version, const std::string& name)
{
    constexpr const char* sql =
        "INSERT INTO schema_migrations(version, name) VALUES(?1, ?2);";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throwSqliteError(db, "migration record prepare");
    }

    sqlite3_bind_int(stmt, 1, version);
    sqlite3_bind_text(stmt, 2, name.c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        sqlite3_finalize(stmt);
        throwSqliteError(db, "migration record step");
    }
    sqlite3_finalize(stmt);
}

} // namespace

void MigrationRunner::migrate(Database& database, const std::filesystem::path& migrationsDir)
{
    database.execute(R"(
        CREATE TABLE IF NOT EXISTS schema_migrations (
            version    INTEGER PRIMARY KEY,
            name       TEXT    NOT NULL,
            applied_at TEXT    NOT NULL DEFAULT CURRENT_TIMESTAMP
        );
    )");

    const auto migrations = collectMigrations(migrationsDir);
    sqlite3* db = database.rawHandle();

    for (const auto& migration : migrations) {
        if (migrationApplied(db, migration.version)) {
            continue;
        }

        const std::string sql = readFile(migration.path);

        database.execute("BEGIN TRANSACTION;");
        try {
            database.execute(sql);
            recordMigration(db, migration.version, migration.name);
            database.execute("COMMIT;");
        } catch (...) {
            database.execute("ROLLBACK;");
            throw;
        }
    }
}

} // namespace trader::storage


