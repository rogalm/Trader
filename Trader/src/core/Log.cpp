#include "trader/core/Log.h"

// Pull in the heavy spdlog headers only here.
#include <spdlog/sinks/daily_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

#include <filesystem>
#include <stdexcept>
#include <vector>

namespace trader::core {

std::shared_ptr<spdlog::logger> Log::s_logger;

void Log::init(const std::string& logDir)
{
    // Ensure the log directory exists.
    std::filesystem::create_directories(logDir);

    // ----- Sinks -----

    // Daily rotating file: trader_YYYY-MM-DD.log, rotates at 00:00.
    const std::string logFile = logDir + "/trader.log";
    auto fileSink = std::make_shared<spdlog::sinks::daily_file_sink_mt>(
        logFile,
        /*hour=*/0, /*minute=*/0);
    fileSink->set_level(spdlog::level::trace);
    fileSink->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%-8l%$] [%s:%#] %v");

    // Coloured console output for quick developer feedback.
    auto consoleSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    consoleSink->set_level(spdlog::level::info);
    consoleSink->set_pattern("[%H:%M:%S.%e] [%^%-8l%$] %v");

    // ----- Logger -----
    s_logger = std::make_shared<spdlog::logger>(
        "trader",
        spdlog::sinks_init_list{consoleSink, fileSink});

    // Let each sink decide its own level; the logger itself passes everything.
    s_logger->set_level(spdlog::level::trace);

    // Make it the default so bare spdlog::info(...) calls also work.
    spdlog::register_logger(s_logger);
    spdlog::set_default_logger(s_logger);

    // Flush on warnings and above to ensure nothing is lost on a crash.
    spdlog::flush_on(spdlog::level::warn);
}

} // namespace trader::core

