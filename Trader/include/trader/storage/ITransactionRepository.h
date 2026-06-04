#pragma once

#include "trader/storage/Transaction.h"

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace trader::storage {

/**
 * Repository interface for transactions.
 *
 * The concrete implementation is chosen at startup:
 *   - TransactionRepository     -> local SQLite (current)
 *   - HttpTransactionRepository -> central REST API (future)
 *
 * All UI and business-logic code must depend only on this interface.
 */
class ITransactionRepository {
public:
    virtual ~ITransactionRepository() = default;

    /** Inserts @p t, assigns t.id, and returns the new row id. */
    virtual std::int64_t insert(Transaction& t) = 0;

    /** Returns the transaction with the given id, or nullopt if not found. */
    virtual std::optional<Transaction> findById(std::int64_t id) const = 0;

    /** Returns all transactions ordered by trade_date DESC, id DESC. */
    virtual std::vector<Transaction> findAll() const = 0;

    /** Returns all transactions for @p symbol, ordered by trade_date DESC. */
    virtual std::vector<Transaction> findBySymbol(const std::string& symbol) const = 0;

    /**
     * Updates the row matching t.id.
     * Returns true if a row was changed, false if the id was not found.
     */
    virtual bool update(const Transaction& t) = 0;

    /**
     * Deletes the row with the given id.
     * Returns true if a row was deleted, false if the id was not found.
     */
    virtual bool remove(std::int64_t id) = 0;

    /** Total number of rows. */
    virtual std::int64_t count() const = 0;
};

} // namespace trader::storage

