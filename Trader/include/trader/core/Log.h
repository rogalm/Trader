#pragma once

// spdlog forward-declaration of logger to keep compile times low.
// The full spdlog headers are only included in Log.cpp.
#include <spdlog/fwd.h>

#include <memory>
#include <string>

namespace trader::core {

/**
 * Central logger for the Trader application.
 *
 * Two sinks are active simultaneously:
 *   - Console  (stdout, coloured, INFO and above)
 *   - Daily file (<logDir>/trader_YYYY-MM-DD.log, TRACE and above)
 *
 * Call Log::init() once at application start before using any log macro.
 */
class Log {
public:
    /** Creates the log directory (if missing) and configures both sinks. */
    static void init(const std::string& logDir);

    /** Returns the shared logger instance. Prefer the TRADER_LOG_* macros. */
    static std::shared_ptr<spdlog::logger>& get() { return s_logger; }

private:
    static std::shared_ptr<spdlog::logger> s_logger;
};

} // namespace trader::core

// ---------------------------------------------------------------------------
// Convenience macros — include source file + line automatically via spdlog.
// ---------------------------------------------------------------------------
#include <spdlog/spdlog.h>

// clang-format off
#define TRADER_LOG_TRACE(...)    SPDLOG_LOGGER_TRACE(   ::trader::core::Log::get(), __VA_ARGS__)
#define TRADER_LOG_DEBUG(...)    SPDLOG_LOGGER_DEBUG(   ::trader::core::Log::get(), __VA_ARGS__)
#define TRADER_LOG_INFO(...)     SPDLOG_LOGGER_INFO(    ::trader::core::Log::get(), __VA_ARGS__)
#define TRADER_LOG_WARN(...)     SPDLOG_LOGGER_WARN(    ::trader::core::Log::get(), __VA_ARGS__)
#define TRADER_LOG_ERROR(...)    SPDLOG_LOGGER_ERROR(   ::trader::core::Log::get(), __VA_ARGS__)
#define TRADER_LOG_CRITICAL(...) SPDLOG_LOGGER_CRITICAL(::trader::core::Log::get(), __VA_ARGS__)
// clang-format on

