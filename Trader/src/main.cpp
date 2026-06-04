#include "trader/core/Log.h"
#include "trader/ui/Window.h"

#include <cstdio>
#include <stdexcept>

int main()
{
    // Logging must be the very first thing that is initialised.
    trader::core::Log::init(TRADER_LOG_DIR);
    TRADER_LOG_INFO("Trader starting up — log directory: {}", TRADER_LOG_DIR);

    try {
        trader::ui::Window window(1280, 720, "Trader");
        TRADER_LOG_INFO("Window created successfully");
        window.run();
    } catch (const std::exception& e) {
        TRADER_LOG_CRITICAL("Fatal error: {}", e.what());
        std::fprintf(stderr, "Fatal error: %s\n", e.what());
        return 1;
    }

    TRADER_LOG_INFO("Trader shut down cleanly");
    return 0;
}