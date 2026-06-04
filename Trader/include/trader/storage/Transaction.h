#pragma once

#include <cstdint>
#include <string>

namespace trader::storage {

/**
 * Domain object representing a single trade transaction.
 *
 * id == 0  ->  not yet persisted (assigned by the DB on INSERT).
 */
struct Transaction {
    std::int64_t id{0};
    std::string  tradeDate;             // ISO 8601, e.g. "2026-06-04"
    std::string  symbol;                // e.g. "AAPL"
    double       amount{0.0};
    std::string  createdAt;             // filled by the DB DEFAULT
    std::string  sourceDevice{"local"}; // "local" until central sync is added
    std::string  transactionType{"BUY"};  // BUY | SELL
    std::string  currency{"USD"};
};

} // namespace trader::storage
