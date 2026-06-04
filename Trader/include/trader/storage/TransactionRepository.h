#pragma once

#include "trader/storage/ITransactionRepository.h"
#include "trader/storage/Transaction.h"

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace trader::storage {

class Database;

/**
 * SQLite-backed CRUD repository for the transactions table.
 *
 * Implements ITransactionRepository; depends on Database (does NOT own it).
 * All migrations must have been applied before constructing this object.
 */
class TransactionRepository : public ITransactionRepository {
public:
    explicit TransactionRepository(Database& db);

    std::int64_t insert(Transaction& t) override;
    std::optional<Transaction> findById(std::int64_t id) const override;
    std::vector<Transaction>   findAll() const override;
    std::vector<Transaction>   findBySymbol(const std::string& symbol) const override;
    bool         update(const Transaction& t) override;
    bool         remove(std::int64_t id) override;
    std::int64_t count() const override;

private:
    Database& m_db;
};

} // namespace trader::storage



