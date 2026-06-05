#pragma once

#include "trader/ui/Localization.h"

namespace trader::storage { class IStorageBackend; }

namespace trader::ui {

/**
 * Internationalization manager.
 * Handles language selection, persistence to database, and text lookup.
 */
class I18n {
public:
    I18n(trader::storage::IStorageBackend& backend);
    ~I18n();

    I18n(const I18n&)            = delete;
    I18n& operator=(const I18n&) = delete;
    I18n(I18n&&)                 = delete;
    I18n& operator=(I18n&&)      = delete;

    /**
     * Load the language setting from the database.
     */
    void loadLanguageFromDatabase();

    /**
     * Save the current language setting to the database.
     */
    void saveLanguageToDatabase();

    /**
     * Get the currently selected language.
     */
    Language getLanguage() const { return m_language; }

    /**
     * Set the language and save to database.
     */
    void setLanguage(Language language);

    /**
     * Translate a text ID to the current language.
     */
    const char* tr(TextId id) const;

    /**
     * Get the language name in the given language.
     */
    static const char* getLanguageName(Language lang, Language displayLang);

private:
    trader::storage::IStorageBackend& m_backend;
    Language                          m_language{Language::English};
};

} // namespace trader::ui

