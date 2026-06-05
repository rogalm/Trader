#include "trader/ui/I18n.h"
#include "trader/ui/Localization.h"
#include "trader/storage/IStorageBackend.h"
#include "trader/storage/IAppSettingsRepository.h"
#include "trader/core/Log.h"

namespace trader::ui {

I18n::I18n(trader::storage::IStorageBackend& backend)
    : m_backend(backend)
{
    loadLanguageFromDatabase();
}

I18n::~I18n() = default;

void I18n::loadLanguageFromDatabase()
{
    try {
        auto& settingsRepo = m_backend.appSettings();
        std::string langStr = settingsRepo.getSetting("language");

        if (langStr == "German") {
            m_language = Language::German;
        } else if (langStr == "English") {
            m_language = Language::English;
        } else {
            // Default to English if not found or invalid
            m_language = Language::English;
        }

        TRADER_LOG_DEBUG("Language loaded from database: {}", langStr);
    } catch (const std::exception& e) {
        TRADER_LOG_WARN("Failed to load language from database: {}", e.what());
        m_language = Language::English;
    }
}

void I18n::saveLanguageToDatabase()
{
    try {
        auto& settingsRepo = m_backend.appSettings();
        std::string langStr = (m_language == Language::German) ? "German" : "English";
        settingsRepo.setSetting("language", langStr);
        TRADER_LOG_DEBUG("Language saved to database: {}", langStr);
    } catch (const std::exception& e) {
        TRADER_LOG_WARN("Failed to save language to database: {}", e.what());
    }
}

void I18n::setLanguage(Language language)
{
    m_language = language;
    saveLanguageToDatabase();
}

const char* I18n::tr(TextId id) const
{
    // Use the inline tr() function from Localization.h
    return trader::ui::tr(m_language, id);
}

const char* I18n::getLanguageName(Language lang, Language displayLang)
{
    if (lang == Language::English) {
        if (displayLang == Language::English) {
            return "English";
        } else {
            return "Englisch";
        }
    } else {
        if (displayLang == Language::English) {
            return "German";
        } else {
            return "Deutsch";
        }
    }
}

} // namespace trader::ui

