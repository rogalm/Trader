#pragma once

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <variant>
#include <nlohmann/json.hpp>

namespace trader::ui {

using json = nlohmann::json;

/**
 * Represents a single field in a form definition.
 */
struct FieldDefinition {
    std::string id;
    std::string label;
    std::optional<std::string> help;
    std::string type;        // string, int, decimal, bool, date, datetime, enum, multienum
    std::string editor;      // text, number, select, radio, checkbox, date_picker, textarea, etc.
    bool required;
    std::variant<std::string, double, int, bool, json> defaultValue;
    std::string editable;    // always, on_create, on_edit, never

    // Options for enum/multienum
    std::optional<json> options;

    // Validation rules
    std::optional<json> validation;

    // Storage mapping
    json storage;
};

/**
 * Represents a complete form definition loaded from YAML.
 */
struct FormDefinition {
    int version;
    std::string formId;
    std::string entity;
    std::optional<json> layout;
    std::vector<FieldDefinition> fields;
};

/**
 * Loads and validates form definitions from YAML files.
 * Validates YAML against JSON Schema and provides clear error messages.
 */
class FormDefinitionLoader {
public:
    /**
     * Load and validate a form definition from a YAML file.
     * @param yamlPath Path to the YAML file
     * @param schemaPath Path to the JSON Schema file for validation
     * @return FormDefinition if successful
     * @throws std::runtime_error with detailed error message if validation fails
     */
    static FormDefinition loadAndValidate(const std::string& yamlPath, const std::string& schemaPath);

    /**
     * Load a form definition from YAML without validation.
     * @param yamlPath Path to the YAML file
     * @return FormDefinition if successful
     * @throws std::runtime_error if YAML is malformed
     */
    static FormDefinition load(const std::string& yamlPath);

    /**
     * Validate a parsed form definition against a JSON Schema.
     * @param formJson Parsed JSON representation of the form
     * @param schemaPath Path to the JSON Schema file
     * @throws std::runtime_error with detailed error message if validation fails
     */
    static void validate(const json& formJson, const std::string& schemaPath);

private:
    /**
     * Parse field definition from JSON.
     */
    static FieldDefinition parseField(const json& fieldJson);

    /**
     * Check if a file exists.
     */
    static bool fileExists(const std::string& path);

    /**
     * Format validation error messages clearly.
     */
    static std::string formatValidationError(const json& schemaJson, const json& formJson);
};

} // namespace trader::ui

