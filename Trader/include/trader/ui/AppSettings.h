#pragma once

#include "trader/ui/Localization.h"

#include <array>

namespace trader::ui {

/**
 * Application-wide settings and preferences.
 */
struct AppSettings {
public:
    // Constructor initializes with default values
    AppSettings() = default;

    Language language{Language::English};

    // View Options - Color Settings
    std::array<float, 4> backgroundColor{0.1f, 0.1f, 0.12f, 1.0f};
    std::array<float, 3> textColor{0.9f, 0.9f, 0.9f};
    std::array<float, 3> accentColor{0.2f, 0.6f, 1.0f};
    std::array<float, 3> successColor{0.2f, 0.8f, 0.2f};
    std::array<float, 3> warningColor{0.8f, 0.6f, 0.2f};
    std::array<float, 3> errorColor{0.8f, 0.2f, 0.2f};
};

} // namespace trader::ui

