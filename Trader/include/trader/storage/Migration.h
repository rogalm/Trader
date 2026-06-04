#pragma once

#include <filesystem>

namespace trader::storage {

class Database;

class MigrationRunner {
public:
    /**
     * Scans @p migrationsDir for files named V{N}__<name>.sql,
     * sorts them by version number, and applies any that have not yet
     * been recorded in the schema_migrations table.
     *
     * Idempotent: already-applied migrations are skipped.
     */
    static void migrate(Database& database, const std::filesystem::path& migrationsDir);
};

} // namespace trader::storage
