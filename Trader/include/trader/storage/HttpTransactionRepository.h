#pragma once

#include "trader/storage/ITransactionRepository.h"

#include <string>

namespace trader::storage {

/**
 * Future central-storage implementation via HTTP REST API.
 *
 * Currently a stub: every method throws std::logic_error.
 *
 * Migration path:
 *   1.  Bring up a backend service (e.g. C++ Crow / Python FastAPI / Go)
 *   2.  Add an HTTP client library via Conan (e.g. cpp-httplib, cpr)
 *   3.  Replace each notImplemented() call with a real HTTP request
 *   4.  In main.cpp, swap TransactionRepository for HttpTransactionRepository
 *
 * Everything that depends on ITransactionRepository requires zero changes.
 */
class HttpTransactionRepository : public ITransactionRepository {
public:
    /**
     * @param baseUrl  Base URL of the backend service,
     *                 e.g. "https://trader.example.com/api/v1"
     */
    explicit HttpTransactionRepository(std::string baseUrl);

    std::int64_t               insert(Transaction& t) override;
    std::optional<Transaction> findById(std::int64_t id) const override;
    std::vector<Transaction>   findAll() const override;
    std::vector<Transaction>   findBySymbol(const std::string& symbol) const override;
    bool                       update(const Transaction& t) override;
    bool                       remove(std::int64_t id) override;
    std::int64_t               count() const override;

private:
    std::string m_baseUrl;
};

} // namespace trader::storage

