#include "trader/storage/HttpTransactionRepository.h"

#include <stdexcept>
#include <string>

namespace trader::storage {
namespace {

[[noreturn]] void notImplemented(const char* method)
{
    throw std::logic_error(
        std::string("HttpTransactionRepository::") + method +
        " — replace with actual HTTP client calls once the backend service is available.");
}

} // namespace

HttpTransactionRepository::HttpTransactionRepository(std::string baseUrl)
    : m_baseUrl(std::move(baseUrl))
{}

std::int64_t HttpTransactionRepository::insert(Transaction&)
    { notImplemented("insert"); }

std::optional<Transaction> HttpTransactionRepository::findById(std::int64_t) const
    { notImplemented("findById"); }

std::vector<Transaction> HttpTransactionRepository::findAll() const
    { notImplemented("findAll"); }

std::vector<Transaction> HttpTransactionRepository::findBySymbol(const std::string&) const
    { notImplemented("findBySymbol"); }

bool HttpTransactionRepository::update(const Transaction&)
    { notImplemented("update"); }

bool HttpTransactionRepository::remove(std::int64_t)
    { notImplemented("remove"); }

std::int64_t HttpTransactionRepository::count() const
    { notImplemented("count"); }

} // namespace trader::storage

