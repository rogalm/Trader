#pragma once

namespace trader::ui {

enum class Language {
    English = 0,
    German  = 1,
};

enum class TextId {
    // Window & Dialog titles
    WorkspaceTitle,
    OptionsWindowTitle,

    // Settings / Categories
    SettingsRoot,
    ViewOptions,
    Language,
    LanguageEnglish,
    LanguageGerman,

    // Menu items
    MenuFile,
    MenuView,
    MenuEdit,
    MenuExit,
    MenuOptions,
    MenuBackground,
    MenuNewEntry,
    MenuOpen,

    // Left panel
    Navigation,
    Dashboard,
    Transactions,
    Reports,
    Settings,
    Summary,
    Total,
    BuyCount,
    SellCount,
    TradingDiary,
    RiskManager,

    // Toolbar
    ToolbarBackground,

    // Trading Diary - Tabs
    TradingDiaryTabStocks,
    TradingDiaryTabOptions,

    // Trading Diary - Form
    NewTransaction,
    Date,
    Symbol,
    Amount,
    Type,
    Currency,
    AddTransaction,
    Edit,
    Cancel,
    Clear,

    // Trading Diary - Table
    TransactionsCount,
    TableDate,
    TableSymbol,
    TableType,
    TableCurrency,
    TableAmount,
    TableDevice,
    Delete,

    // Options - View Colors
    BackgroundColor,
    TextColor,
    AccentColor,
    SuccessColor,
    WarningColor,
    ErrorColor,

    // Buttons
    Apply,
    Close,

    // Messages
    ComingSoon,

    // Trade types
    TradeBuy,
    TradeSell,
};

inline const char* tr(Language language, TextId id)
{
    switch (language) {
    case Language::English:
        switch (id) {
        case TextId::WorkspaceTitle:      return "Trader Workspace";
        case TextId::OptionsWindowTitle:   return "Options";
        case TextId::SettingsRoot:        return "Application Settings";
        case TextId::ViewOptions:         return "View Options";
        case TextId::Language:            return "Language";
        case TextId::LanguageEnglish:     return "English";
        case TextId::LanguageGerman:      return "German";
        case TextId::MenuFile:            return "File";
        case TextId::MenuView:            return "View";
        case TextId::MenuEdit:            return "Edit";
        case TextId::MenuExit:            return "Exit";
        case TextId::MenuOptions:         return "Options";
        case TextId::MenuBackground:      return "Background";
        case TextId::MenuNewEntry:        return "New Entry";
        case TextId::MenuOpen:            return "Open...";
        case TextId::Navigation:          return "Navigation";
        case TextId::Dashboard:           return "Dashboard";
        case TextId::Transactions:        return "Transactions";
        case TextId::Reports:             return "Reports";
        case TextId::Settings:            return "Settings";
        case TextId::Summary:             return "Summary";
        case TextId::Total:               return "Total:";
        case TextId::BuyCount:            return "BUY:";
        case TextId::SellCount:           return "SELL:";
        case TextId::TradingDiary:        return "Trading Diary";
        case TextId::RiskManager:         return "Risk Manager";
        case TextId::ToolbarBackground:   return "Background";
        case TextId::TradingDiaryTabStocks:return "Stocks";
        case TextId::TradingDiaryTabOptions:return "Options";
        case TextId::NewTransaction:      return "New Transaction";
        case TextId::Date:                return "Date";
        case TextId::Symbol:              return "Symbol";
        case TextId::Amount:              return "Amount";
        case TextId::Type:                return "Type";
        case TextId::Currency:            return "CCY";
        case TextId::AddTransaction:      return "Add Transaction";
        case TextId::Edit:                return "Edit Transaction";
        case TextId::Cancel:              return "Cancel";
        case TextId::Clear:               return "Clear";
        case TextId::TransactionsCount:   return "Transactions";
        case TextId::TableDate:           return "Date";
        case TextId::TableSymbol:         return "Symbol";
        case TextId::TableType:           return "Type";
        case TextId::TableCurrency:       return "CCY";
        case TextId::TableAmount:         return "Amount";
        case TextId::TableDevice:         return "Device";
        case TextId::Delete:              return "Delete";
        case TextId::BackgroundColor:     return "Background Color";
        case TextId::TextColor:           return "Text Color";
        case TextId::AccentColor:         return "Accent Color";
        case TextId::SuccessColor:        return "Success Color";
        case TextId::WarningColor:        return "Warning Color";
        case TextId::ErrorColor:          return "Error Color";
        case TextId::Apply:               return "Apply";
        case TextId::Close:               return "Close";
        case TextId::ComingSoon:          return "Options trading coming soon...";
        case TextId::TradeBuy:            return "BUY";
        case TextId::TradeSell:           return "SELL";
        }
        break;
    case Language::German:
        switch (id) {
        case TextId::WorkspaceTitle:      return "Trader-Arbeitsbereich";
        case TextId::OptionsWindowTitle:   return "Optionen";
        case TextId::SettingsRoot:        return "Anwendungseinstellungen";
        case TextId::ViewOptions:         return "Anzeigeoptionen";
        case TextId::Language:            return "Sprache";
        case TextId::LanguageEnglish:     return "Englisch";
        case TextId::LanguageGerman:      return "Deutsch";
        case TextId::MenuFile:            return "Datei";
        case TextId::MenuView:            return "Ansicht";
        case TextId::MenuEdit:            return "Bearbeiten";
        case TextId::MenuExit:            return "Beenden";
        case TextId::MenuOptions:         return "Optionen";
        case TextId::MenuBackground:      return "Hintergrund";
        case TextId::MenuNewEntry:        return "Neuer Eintrag";
        case TextId::MenuOpen:            return "Öffnen...";
        case TextId::Navigation:          return "Navigation";
        case TextId::Dashboard:           return "Übersicht";
        case TextId::Transactions:        return "Transaktionen";
        case TextId::Reports:             return "Berichte";
        case TextId::Settings:            return "Einstellungen";
        case TextId::Summary:             return "Zusammenfassung";
        case TextId::Total:               return "Gesamt:";
        case TextId::BuyCount:            return "KAUF:";
        case TextId::SellCount:           return "VERKAUF:";
        case TextId::TradingDiary:        return "Trading Diary";
        case TextId::RiskManager:         return "Risikomanager";
        case TextId::ToolbarBackground:   return "Hintergrund";
        case TextId::TradingDiaryTabStocks:return "Aktien";
        case TextId::TradingDiaryTabOptions:return "Optionen";
        case TextId::NewTransaction:      return "Neue Transaktion";
        case TextId::Date:                return "Datum";
        case TextId::Symbol:              return "Symbol";
        case TextId::Amount:              return "Betrag";
        case TextId::Type:                return "Typ";
        case TextId::Currency:            return "WÄH";
        case TextId::AddTransaction:      return "Transaktion hinzufügen";
        case TextId::Edit:                return "Transaktion bearbeiten";
        case TextId::Cancel:              return "Abbrechen";
        case TextId::Clear:               return "Löschen";
        case TextId::TransactionsCount:   return "Transaktionen";
        case TextId::TableDate:           return "Datum";
        case TextId::TableSymbol:         return "Symbol";
        case TextId::TableType:           return "Typ";
        case TextId::TableCurrency:       return "WÄH";
        case TextId::TableAmount:         return "Betrag";
        case TextId::TableDevice:         return "Gerät";
        case TextId::Delete:              return "Löschen";
        case TextId::BackgroundColor:     return "Hintergrundfarbe";
        case TextId::TextColor:           return "Textfarbe";
        case TextId::AccentColor:         return "Akzentfarbe";
        case TextId::SuccessColor:        return "Erfolgsfarbe";
        case TextId::WarningColor:        return "Warnfarbe";
        case TextId::ErrorColor:          return "Fehlerfarbe";
        case TextId::Apply:               return "Übernehmen";
        case TextId::Close:               return "Schließen";
        case TextId::ComingSoon:          return "Optionshandel kommt bald...";
        case TextId::TradeBuy:            return "KAUF";
        case TextId::TradeSell:           return "VERKAUF";
        }
        break;
    }
    return "";
}

} // namespace trader::ui


