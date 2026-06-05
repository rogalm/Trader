#pragma once

#include "trader/storage/IAppSettingsRepository.h"

#include <map>
#include <string>

namespace trader::storage {

/**
 * In-memory application settings repository.
 * Used by RemoteStorageBackend as a fallback.
 */
class MemoryAppSettingsRepository : public IAppSettingsRepository {
public:
    MemoryAppSettingsRepository() = default;

    std::string getSetting(const std::string& key) const override;
    void setSetting(const std::string& key, const std::string& value) override;
    bool hasSetting(const std::string& key) const override;

private:
    mutable std::map<std::string, std::string> m_settings;
};

} // namespace trader::storage

