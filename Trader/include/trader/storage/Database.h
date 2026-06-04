#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>

struct sqlite3;

namespace trader::storage {

class Database {
public:
    explicit Database(const std::filesystem::path& dbFilePath);
    ~Database();

    Database(const Database&)            = delete;
    Database& operator=(const Database&) = delete;
    Database(Database&&)                 = delete;
    Database& operator=(Database&&)      = delete;

    void execute(std::string_view sql) const;
    std::int64_t queryInt64(std::string_view sql) const;
    bool tableExists(std::string_view tableName) const;

    sqlite3* rawHandle() const { return m_db; }

private:
    sqlite3* m_db{nullptr};
};

} // namespace trader::storage

