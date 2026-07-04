# FormDefinitionLoader - Dokumentation

## Überblick

Der `FormDefinitionLoader` ist ein Utility für deklarative Formular-Definitionen im Trading Diary. Er lädt und validiert YAML-Dateien gegen ein JSON Schema und stellt eine typsichere C++-API bereit.

## Features

✅ **YAML-basierte Formular-Definitionen** — einfach lesbar und editierbar  
✅ **JSON Schema Validierung** — verhindert fehlerhafte Konfigurationen  
✅ **Klare Fehlermeldungen** — hilft bei der Fehlerbehebung  
✅ **Typsichere C++ API** — mit `FieldDefinition` und `FormDefinition` Strukturen  
✅ **Vollständig getestet** — 3 Unit-Test-Kategorien mit 18 Tests  

## Dateistruktur

```
config/
├── trading_diary_form.schema.json      # JSON Schema für Validierung
├── trading_diary_shares.example.yaml   # Beispiel für Shares-Form
```

## Verwendung

### Grundlegende Verwendung

```cpp
#include "trader/ui/FormDefinitionLoader.h"

using namespace trader::ui;

// Load and validate
try {
    FormDefinition def = FormDefinitionLoader::loadAndValidate(
        "/path/to/config/trading_diary_shares.example.yaml",
        "/path/to/config/trading_diary_form.schema.json"
    );
    
    // Zugriff auf Metadaten
    std::cout << "Form: " << def.formId << std::endl;
    std::cout << "Felder: " << def.fields.size() << std::endl;
    
    // Iterate through fields
    for (const auto& field : def.fields) {
        std::cout << "  - " << field.id << " (" << field.type << ")" << std::endl;
    }
    
} catch (const std::runtime_error& e) {
    std::cerr << "Fehler beim Laden: " << e.what() << std::endl;
}
```

### Nur Load (ohne Validierung)

```cpp
try {
    FormDefinition def = FormDefinitionLoader::load("/path/to/file.yaml");
    // ...
} catch (const std::runtime_error& e) {
    // YAML parsing error
}
```

## Feldstruktur

Jedes Feld in einer Form hat folgende Attribute:

```yaml
- id: trade_date                    # Eindeutige technische ID
  label: td.field.trade_date        # i18n-Schlüssel für Anzeige
  help: Optional description        # Hilfetext (optional)
  type: date                         # Datentyp: string, int, decimal, bool, date, datetime, enum, multienum
  editor: date_picker               # UI-Element: text, number, select, radio, checkbox, date_picker, etc.
  required: true                    # Pflichtfeld ja/nein
  default: today()                  # Standardwert oder Ausdruck
  editable: always                  # Bearbeitbarkeit: always, on_create, on_edit, never
  
  validation:                       # Validierungsregeln (optional)
    max: today()                    # Maximum value
    pattern: "^[A-Z0-9]+$"         # Regex pattern
    min: 0
    
  options:                          # Für enum/multienum (erforderlich bei diesen Typen)
    source: static                  # static oder dynamic
    values:                         # Statische Werte
      - value: BUY
        label: td.value.buy
      - value: SELL
        label: td.value.sell
  
  storage:                          # Datenbankabbildung (erforderlich)
    column: trade_date              # Spaltenname in DB
    nullable: false                 # Null-Werte erlaubt?
```

## Validierungsregeln

Der Validator prüft:

1. **Erforderliche Top-Level-Felder**: `version`, `formId`, `entity`, `fields`
2. **Feldtyp-Konsistenz**: z. B. `enum` erfordert `options`, `date` nur `date_picker` oder `text` als editor
3. **Erforderliche Feldattribute**: `id`, `label`, `type`, `editor`, `required`, `editable`, `storage`
4. **Datentypunterstützung**: `string`, `int`, `decimal`, `bool`, `date`, `datetime`, `enum`, `multienum`
5. **Editor-Konsistenz**: Passende Editor-Typen für jeden Feldtyp
6. **Speichermapping**: `column` und `nullable` müssen definiert sein

## Beispiele

### Statische Select-Liste (Enums)

```yaml
- id: side
  label: td.field.side
  type: enum
  editor: select
  required: true
  default: BUY
  options:
    source: static
    values:
      - value: BUY
        label: td.value.buy
      - value: SELL
        label: td.value.sell
  storage:
    column: transaction_type
    nullable: false
```

### Textfeld mit Validierung

```yaml
- id: symbol
  label: td.field.symbol
  type: string
  editor: text
  required: true
  validation:
    pattern: "^[A-Z0-9._-]{1,15}$"
    minLength: 1
    maxLength: 15
  storage:
    column: symbol
    nullable: false
```

### Dezimalzahl mit Precision

```yaml
- id: quantity
  label: td.field.quantity
  type: decimal
  editor: number
  required: true
  validation:
    min: 0.0001
    step: 0.0001
    precision: 4
  storage:
    column: quantity
    nullable: false
```

### Optionales Feld

```yaml
- id: note
  label: td.field.note
  type: string
  editor: textarea
  required: false
  default: ""
  editable: always
  storage:
    column: notes
    nullable: true
```

## Integration mit TradingDiary

Um die FormDefinition in `TradingDiary` zu verwenden:

```cpp
class TradingDiary {
private:
    std::optional<FormDefinition> m_sharesFormDef;
    
    void loadFormDefinition() {
        try {
            m_sharesFormDef = FormDefinitionLoader::loadAndValidate(
                PROJECT_SOURCE_DIR "/config/trading_diary_shares.example.yaml",
                PROJECT_SOURCE_DIR "/config/trading_diary_form.schema.json"
            );
            spdlog::info("Shares form definition loaded successfully");
        } catch (const std::runtime_error& e) {
            spdlog::error("Failed to load form definition: {}", e.what());
            // Fallback zu hard-codierten Feldern
        }
    }
};
```

## Fehlerbehandlung

Der Loader gibt **sehr detaillierte Fehlermeldungen** aus:

```
Form definition validation failed:
  Field 'side': invalid type 'invalid_enum'. Must be one of: string, int, decimal, bool, date, datetime, enum, multienum
  
Field index 2 missing required key: 'storage'

Missing required field in form definition: 'fields'
```

## Testing

Alle Tests befinden sich in `Trader/tests/src/FormDefinitionLoaderTests.cpp`:

```bash
ctest --test-dir build/Debug --output-on-failure
```

**Testabdeckung:**
- ✅ Erfolgreiches Laden und Validieren
- ✅ Feldstruktur-Validierung
- ✅ Enum-Optionen
- ✅ Speicher-Mapping
- ✅ Fehlende Dateien
- ✅ Ungültige YAML-Syntax
- ✅ Fehlende erforderliche Felder
- ✅ Ungültige Feldtypen
- ✅ Enum ohne Optionen

## Zukünftige Erweiterungen

- [ ] Dynamische Optionen (Provider-basiert)
- [ ] Custom Validation Rules
- [ ] Feld-Abhängigkeiten (field visibility rules)
- [ ] Multi-language Label Support
- [ ] ImGui Form Generator (auto-generate UI)
- [ ] Database Schema Generator (auto-create tables)

## Fehlersuche

**Problem**: "YAML file not found"  
**Lösung**: Stelle sicher, dass die Pfade absolut oder relativ zum Build-Verzeichnis sind. Verwende `PROJECT_SOURCE_DIR`.

**Problem**: "Missing required field in form definition"  
**Lösung**: Überprüfe die YAML-Struktur gegen das Schema in `config/trading_diary_form.schema.json`.

**Problem**: "Field 'xyz': invalid type"  
**Lösung**: Verwende nur diese Typen: `string`, `int`, `decimal`, `bool`, `date`, `datetime`, `enum`, `multienum`.

## API-Referenz

### FormDefinitionLoader

```cpp
// Load and validate
static FormDefinition loadAndValidate(
    const std::string& yamlPath,
    const std::string& schemaPath
);

// Load only (no validation)
static FormDefinition load(const std::string& yamlPath);

// Validate only
static void validate(const json& formJson, const std::string& schemaPath);
```

### FieldDefinition

```cpp
struct FieldDefinition {
    std::string id;                                    // z. B. "trade_date"
    std::string label;                                 // z. B. "td.field.trade_date"
    std::optional<std::string> help;                   // Optional help text
    std::string type;                                  // z. B. "date"
    std::string editor;                                // z. B. "date_picker"
    bool required;                                     // true/false
    std::variant<std::string, double, int, bool, json> defaultValue;
    std::string editable;                              // "always", "on_create", "on_edit", "never"
    std::optional<json> options;                       // Für enum/multienum
    std::optional<json> validation;                    // Validierungsregeln
    json storage;                                      // DB-Mapping
};
```

### FormDefinition

```cpp
struct FormDefinition {
    int version;                           // z. B. 1
    std::string formId;                    // z. B. "trading_diary_shares"
    std::string entity;                    // z. B. "share_transaction"
    std::optional<json> layout;            // Layout-Info (optional)
    std::vector<FieldDefinition> fields;   // Array von Feldern
};
```

---

**Autor**: FormDefinitionLoader  
**Version**: 1.0  
**Letzte Aktualisierung**: Juni 2026

