#include "trader/core/Log.h"

#include <catch2/catch_test_macros.hpp>
#include <spdlog/spdlog.h>

#include <chrono>
#include <filesystem>
#include <string>

namespace {
std::filesystem::path makeUniqueTempDir()
{
    const auto timestamp = std::chrono::steady_clock::now().time_since_epoch().count();
    auto dir = std::filesystem::temp_directory_path() / ("trader-log-tests-" + std::to_string(timestamp));
    std::filesystem::create_directories(dir);
    return dir;
}
}

TEST_CASE("Log::init configures logger and creates log output", "[unit][core][log]")
{
    const auto tempDir = makeUniqueTempDir();

    REQUIRE_NOTHROW(trader::core::Log::init(tempDir.string()));
    REQUIRE(trader::core::Log::get() != nullptr);

    TRADER_LOG_WARN("catch2 smoke warning to force flush");

    bool hasLogFile = false;
    for (const auto& entry : std::filesystem::directory_iterator(tempDir)) {
        if (entry.is_regular_file()) {
            hasLogFile = true;
            break;
        }
    }

    REQUIRE(hasLogFile);

    spdlog::drop_all();
    std::filesystem::remove_all(tempDir);
}

