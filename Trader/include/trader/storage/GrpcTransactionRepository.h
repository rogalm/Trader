#pragma once

#include "trader/storage/ITransactionRepository.h"

#include <string>

namespace trader::storage {

/**
 * Future central-storage implementation via gRPC.
 *
 * Currently a stub: every method throws std::logic_error.
 *
 * Migration path:
 *   1.  Define a .proto service (e.g. transactions.proto)
 *   2.  Add grpc and protobuf via Conan:
 *           self.requires("grpc/1.54.3")
 *           self.requires("protobuf/3.21.12")
 *   3.  Generate C++ stubs with protoc + grpc_cpp_plugin
 *   4.  Replace each notImplemented() call with a generated stub call
 *   5.  In main.cpp, swap TransactionRepository for GrpcTransactionRepository
 *
 * Everything that depends on ITransactionRepository requires zero changes.
 *
 * Comparison with HttpTransactionRepository:
 *   REST/HTTP  -> simpler setup, easier debugging, good for web frontends
 *   gRPC       -> strongly typed contract (.proto), streaming support,
 *                 better performance, ideal for service-to-service
 */
class GrpcTransactionRepository : public ITransactionRepository {
public:
    /**
     * @param serverAddress  gRPC server address, e.g. "trader.example.com:50051"
     */
    explicit GrpcTransactionRepository(std::string serverAddress);

    std::int64_t               insert(Transaction& t) override;
    std::optional<Transaction> findById(std::int64_t id) const override;
    std::vector<Transaction>   findAll() const override;
    std::vector<Transaction>   findBySymbol(const std::string& symbol) const override;
    bool                       update(const Transaction& t) override;
    bool                       remove(std::int64_t id) override;
    std::int64_t               count() const override;

private:
    std::string m_serverAddress;
    // Future: std::shared_ptr<grpc::Channel> m_channel;
    // Future: std::unique_ptr<transactions::TransactionService::Stub> m_stub;
};

} // namespace trader::storage

