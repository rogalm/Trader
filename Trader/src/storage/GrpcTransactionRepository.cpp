#include "trader/storage/GrpcTransactionRepository.h"

#include <stdexcept>
#include <string>

namespace trader::storage {
namespace {

[[noreturn]] void notImplemented(const char* method)
{
    throw std::logic_error(
        std::string("GrpcTransactionRepository::") + method +
        " — add grpc/protobuf via Conan, generate stubs from .proto,"
        " then replace this call with the generated service stub.");
}

} // namespace

GrpcTransactionRepository::GrpcTransactionRepository(std::string serverAddress)
    : m_serverAddress(std::move(serverAddress))
    // Future: m_channel(grpc::CreateChannel(m_serverAddress, grpc::InsecureChannelCredentials()))
    // Future: m_stub(transactions::TransactionService::NewStub(m_channel))
{}

std::int64_t GrpcTransactionRepository::insert(Transaction&)
    { notImplemented("insert"); }

std::optional<Transaction> GrpcTransactionRepository::findById(std::int64_t) const
    { notImplemented("findById"); }

std::vector<Transaction> GrpcTransactionRepository::findAll() const
    { notImplemented("findAll"); }

std::vector<Transaction> GrpcTransactionRepository::findBySymbol(const std::string&) const
    { notImplemented("findBySymbol"); }

bool GrpcTransactionRepository::update(const Transaction&)
    { notImplemented("update"); }

bool GrpcTransactionRepository::remove(std::int64_t)
    { notImplemented("remove"); }

std::int64_t GrpcTransactionRepository::count() const
    { notImplemented("count"); }

} // namespace trader::storage

