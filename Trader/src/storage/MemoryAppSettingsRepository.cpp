#include "trader/storage/MemoryAppSettingsRepository.h"

namespace trader::storage {

std::string MemoryAppSettingsRepository::getSetting(const std::string& key) const
{
    auto it = m_settings.find(key);
    return (it != m_settings.end()) ? it->second : "";
}

void MemoryAppSettingsRepository::setSetting(const std::string& key, const std::string& value)
{
    m_settings[key] = value;
}

bool MemoryAppSettingsRepository::hasSetting(const std::string& key) const
{
    return m_settings.find(key) != m_settings.end();
}

} // namespace trader::storage

