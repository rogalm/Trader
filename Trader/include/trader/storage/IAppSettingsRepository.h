#pragma once

#include <string>

namespace trader::storage {

/**
 * Repository interface for application settings.
 * Supports storing and retrieving key-value pairs.
 */
class IAppSettingsRepository {
public:
    virtual ~IAppSettingsRepository() = default;

    /**
     * Get a setting value by key. Returns empty string if not found.
     */
    virtual std::string getSetting(const std::string& key) const = 0;

    /**
     * Set a setting value.
     */
    virtual void setSetting(const std::string& key, const std::string& value) = 0;

    /**
     * Check if a setting exists.
     */
    virtual bool hasSetting(const std::string& key) const = 0;
};

} // namespace trader::storage

