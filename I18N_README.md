# Internationalization (I18n) Module

## Überblick

Das Trader-Projekt ist jetzt vollständig mehrsprachig (Deutsch/Englisch) mit automatischer Persistierung der Spracheinstellung in der SQLite-Datenbank.

## Komponenten

### 1. Localization.h
- Zentrale Definition aller UI-Texte (`TextId` enum)
- Unterstützung für Englisch und Deutsch
- Inline `tr(Language, TextId)` Funktion für Übersetzungen

### 2. I18n.h / I18n.cpp
- **I18n Manager-Klasse**: Verwaltet die aktuelle Sprache
- **Laden aus DB**: Sprache wird beim Start aus der DB geladen
- **Speichern in DB**: Sprachänderungen werden sofort persisted
- **Zentrale API**: `tr(TextId)` delegiert an Localization basierend auf der aktuellen Sprache

### 3. Storage-Layer
Neue Repositories für App-Einstellungen:

#### IAppSettingsRepository
- Interface für Key-Value-Speicherung
- Implementationen:
  - **AppSettingsRepository**: SQLite-Backend (LocalStorageBackend)
  - **MemoryAppSettingsRepository**: In-Memory (RemoteStorageBackend)

#### IStorageBackend Update
- Neue Methode: `IAppSettingsRepository& appSettings()`
- All Storage-Backends implementieren jetzt App-Einstellungen

### 4. Database Migration (V004)
```sql
CREATE TABLE IF NOT EXISTS app_settings (
    key   TEXT PRIMARY KEY,
    value TEXT NOT NULL
);

INSERT OR IGNORE INTO app_settings (key, value) VALUES ('language', 'English');
```

## UI-Integration

### OptionsWindow
- **Language Panel**: Neue Radio-Button-UI zur Sprachauswahl
- Sofortige Persistierung via `I18n::setLanguage()`
- Baum-Struktur:
  - Application Settings
    - View Options (Farben)
    - Language (Deutsch/Englisch)

### Alle UI-Komponenten
- **Window**: Menüs, Schaltflächen, Überschriften
- **TradingDiary**: Formulare, Tabellenspalten, Nachrichten
- **OptionsWindow**: Alle Einstellungstexte

## Verwendung

### Im Code
```cpp
// I18n wird mit dem Storage-Backend initialisiert
auto i18n = std::make_unique<I18n>(backend);

// Sprache lesen
Language currentLang = i18n->getLanguage();

// Sprache ändern (speichert automatisch in DB)
i18n->setLanguage(Language::German);

// Text übersetzen
const char* label = i18n->tr(TextId::TradingDiaryTabStocks);
```

### Neue Texte hinzufügen
1. `TextId` Enum in `Localization.h` erweitern
2. Translations in der `tr()` Funktion hinzufügen
3. In UI-Code mit `tr(m_language, TextId::YourNewText)` verwenden

## Persistierung

Die Sprache wird in der DB-Tabelle `app_settings` gespeichert:

```bash
# Sprache lesen:
sqlite3 data/trader.db "SELECT * FROM app_settings WHERE key='language';"

# Beispiel Output:
language|German
```

## Testing

Die Migration Tests wurden aktualisiert:
- Jetzt 4 Migrationen statt 3 erwartend
- Überprüfung der app_settings Tabelle
- Überprüfung des Default-Wertes (English)

Alle Tests bestehen ✅

## Zukünftige Erweiterungen

- Weitere Sprachen hinzufügen (Französisch, Spanisch, etc.)
- Export/Import von lokalisierten Texten
- Unterstützung für RTL-Sprachen (Arabisch, Hebräisch)
- Dynamisches Laden von Sprach-Ressourcen aus Dateien

## Architektur-Vorteile

✅ **Zentral**: Alle Texte an einem Ort  
✅ **Persistent**: Sprache wird zwischen Sessions beibehalten  
✅ **Agnostisch**: Frontend und Backend völlig entkoppelt  
✅ **Testbar**: Units Tests für Migration und Settings  
✅ **Skalierbar**: Leicht neue Sprachen/Settings hinzufügbar

