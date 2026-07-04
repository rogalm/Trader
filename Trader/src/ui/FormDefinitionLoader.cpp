#include "trader/ui/FormDefinitionLoader.h"
#include <spdlog/spdlog.h>
#include <yaml-cpp/yaml.h>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <filesystem>

namespace trader::ui {

namespace fs = std::filesystem;

/**
 * Convert YAML node to nlohmann::json recursively.
 */
static json yamlToJson(const YAML::Node& node) {
    if (!node.IsDefined()) {
        return json();
    }

    if (node.IsNull()) {
        return json();
    }

    if (node.IsScalar()) {
        std::string scalar = node.as<std::string>();
        // Try to parse as number
        if (!scalar.empty() && (std::isdigit(scalar[0]) || scalar[0] == '-' || scalar[0] == '.')) {
            try {
                if (scalar.find('.') != std::string::npos) {
                    return json(std::stod(scalar));
                } else {
                    return json(std::stoi(scalar));
                }
            } catch (...) {
                // Not a number, treat as string
            }
        }
        // Check for booleans
        if (scalar == "true" || scalar == "True" || scalar == "TRUE") {
            return json(true);
        }
        if (scalar == "false" || scalar == "False" || scalar == "FALSE") {
            return json(false);
        }
        return json(scalar);
    }

    if (node.IsSequence()) {
        json arr = json::array();
        for (size_t i = 0; i < node.size(); ++i) {
            arr.push_back(yamlToJson(node[i]));
        }
        return arr;
    }

    if (node.IsMap()) {
        json obj = json::object();
        for (auto it = node.begin(); it != node.end(); ++it) {
            std::string key = it->first.as<std::string>();
            obj[key] = yamlToJson(it->second);
        }
        return obj;
    }

    return json();
}

bool FormDefinitionLoader::fileExists(const std::string& path) {
    return fs::exists(path) && fs::is_regular_file(path);
}

FieldDefinition FormDefinitionLoader::parseField(const json& fieldJson) {
    FieldDefinition field;

    field.id = fieldJson.at("id").get<std::string>();
    field.label = fieldJson.at("label").get<std::string>();

    if (fieldJson.contains("help")) {
        field.help = fieldJson["help"].get<std::string>();
    }

    field.type = fieldJson.at("type").get<std::string>();
    field.editor = fieldJson.at("editor").get<std::string>();
    field.required = fieldJson.at("required").get<bool>();
    field.editable = fieldJson.at("editable").get<std::string>();

    if (fieldJson.contains("default")) {
        const auto& def = fieldJson["default"];
        if (def.is_string()) {
            field.defaultValue = def.get<std::string>();
        } else if (def.is_number_float()) {
            field.defaultValue = def.get<double>();
        } else if (def.is_number_integer()) {
            field.defaultValue = def.get<int>();
        } else if (def.is_boolean()) {
            field.defaultValue = def.get<bool>();
        } else if (def.is_object() || def.is_array()) {
            field.defaultValue = def;
        }
    }

    if (fieldJson.contains("options")) {
        field.options = fieldJson["options"];
    }

    if (fieldJson.contains("validation")) {
        field.validation = fieldJson["validation"];
    }

    field.storage = fieldJson.at("storage");

    return field;
}

FormDefinition FormDefinitionLoader::load(const std::string& yamlPath) {
    if (!fileExists(yamlPath)) {
        auto msg = fmt::format("YAML file not found: {}", yamlPath);
        spdlog::error(msg);
        throw std::runtime_error(msg);
    }

    try {
        YAML::Node yamlNode = YAML::LoadFile(yamlPath);
        json formJson = yamlToJson(yamlNode);

        FormDefinition def;
        def.version = formJson.at("version").get<int>();
        def.formId = formJson.at("formId").get<std::string>();
        def.entity = formJson.at("entity").get<std::string>();

        if (formJson.contains("layout")) {
            def.layout = formJson["layout"];
        }

        // Parse fields
        const auto& fieldsJson = formJson.at("fields");
        for (const auto& fieldJson : fieldsJson) {
            def.fields.push_back(parseField(fieldJson));
        }

        spdlog::info("Successfully loaded form definition: {} (version {})", def.formId, def.version);
        return def;

    } catch (const YAML::Exception& e) {
        auto msg = fmt::format("YAML parsing error in {}: {}", yamlPath, e.what());
        spdlog::error(msg);
        throw std::runtime_error(msg);
    } catch (const std::exception& e) {
        auto msg = fmt::format("Error loading form definition from {}: {}", yamlPath, e.what());
        spdlog::error(msg);
        throw std::runtime_error(msg);
    }
}

void FormDefinitionLoader::validate(const json& formJson, const std::string& schemaPath) {
    if (!fileExists(schemaPath)) {
        auto msg = fmt::format("Schema file not found: {}", schemaPath);
        spdlog::error(msg);
        throw std::runtime_error(msg);
    }

    try {
        std::ifstream schemaFile(schemaPath);
        json schemaJson;
        schemaFile >> schemaJson;

        // Simple schema validation (JSON Schema draft validation would require external library)
        // For now, we do basic structural validation

        // Check required top-level fields
        std::vector<std::string> requiredFields = {"version", "formId", "entity", "fields"};
        for (const auto& field : requiredFields) {
            if (!formJson.contains(field)) {
                auto msg = fmt::format("Missing required field in form definition: '{}'", field);
                spdlog::error(msg);
                throw std::runtime_error(msg);
            }
        }

        // Validate version
        if (!formJson["version"].is_number_integer() || formJson["version"].get<int>() < 1) {
            auto msg = "Invalid 'version' field: must be an integer >= 1";
            spdlog::error(msg);
            throw std::runtime_error(msg);
        }

        // Validate formId and entity format
        for (const auto& key : {"formId", "entity"}) {
            if (!formJson[key].is_string()) {
                auto msg = fmt::format("Invalid '{}' field: must be a string", key);
                spdlog::error(msg);
                throw std::runtime_error(msg);
            }
        }

        // Validate fields array
        if (!formJson["fields"].is_array() || formJson["fields"].size() < 1) {
            auto msg = "Field 'fields' must be a non-empty array";
            spdlog::error(msg);
            throw std::runtime_error(msg);
        }

        // Validate each field structure
        for (size_t i = 0; i < formJson["fields"].size(); ++i) {
            const auto& fieldJson = formJson["fields"][i];
            std::vector<std::string> requiredFieldKeys = {
                "id", "label", "type", "editor", "required", "editable", "storage"
            };

            for (const auto& fkey : requiredFieldKeys) {
                if (!fieldJson.contains(fkey)) {
                    auto msg = fmt::format("Field index {} missing required key: '{}'", i, fkey);
                    spdlog::error(msg);
                    throw std::runtime_error(msg);
                }
            }

            // Validate field type
            std::string fieldType = fieldJson["type"].get<std::string>();
            std::vector<std::string> validTypes = {
                "string", "int", "decimal", "bool", "date", "datetime", "enum", "multienum"
            };
            if (std::find(validTypes.begin(), validTypes.end(), fieldType) == validTypes.end()) {
                std::string validTypesStr;
                for (size_t i = 0; i < validTypes.size(); ++i) {
                    if (i > 0) validTypesStr += ", ";
                    validTypesStr += validTypes[i];
                }
                auto msg = fmt::format("Field '{}': invalid type '{}'. Must be one of: {}",
                    fieldJson["id"].get<std::string>(), fieldType, validTypesStr);
                spdlog::error(msg);
                throw std::runtime_error(msg);
            }

            // Validate enum fields have options
            if ((fieldType == "enum" || fieldType == "multienum") && !fieldJson.contains("options")) {
                auto msg = fmt::format("Field '{}': type '{}' requires 'options' field",
                    fieldJson["id"].get<std::string>(), fieldType);
                spdlog::error(msg);
                throw std::runtime_error(msg);
            }

            // Validate storage mapping
            if (!fieldJson["storage"].contains("column") || !fieldJson["storage"].contains("nullable")) {
                auto msg = fmt::format("Field '{}': storage must contain 'column' and 'nullable'",
                    fieldJson["id"].get<std::string>());
                spdlog::error(msg);
                throw std::runtime_error(msg);
            }
        }

        spdlog::info("Form definition validation passed for: {}", formJson["formId"].get<std::string>());

    } catch (const std::exception& e) {
        auto msg = fmt::format("Schema validation error: {}", e.what());
        spdlog::error(msg);
        throw std::runtime_error(msg);
    }
}

FormDefinition FormDefinitionLoader::loadAndValidate(const std::string& yamlPath,
                                                      const std::string& schemaPath) {
    // Load YAML
    FormDefinition def = load(yamlPath);

    // Convert back to JSON for validation
    json formJson;
    formJson["version"] = def.version;
    formJson["formId"] = def.formId;
    formJson["entity"] = def.entity;

    if (def.layout) {
        formJson["layout"] = *def.layout;
    }

    json fieldsArr = json::array();
    for (const auto& field : def.fields) {
        json fieldJson;
        fieldJson["id"] = field.id;
        fieldJson["label"] = field.label;
        if (field.help) {
            fieldJson["help"] = *field.help;
        }
        fieldJson["type"] = field.type;
        fieldJson["editor"] = field.editor;
        fieldJson["required"] = field.required;
        fieldJson["editable"] = field.editable;

        // Store default value
        if (std::holds_alternative<std::string>(field.defaultValue)) {
            fieldJson["default"] = std::get<std::string>(field.defaultValue);
        } else if (std::holds_alternative<double>(field.defaultValue)) {
            fieldJson["default"] = std::get<double>(field.defaultValue);
        } else if (std::holds_alternative<int>(field.defaultValue)) {
            fieldJson["default"] = std::get<int>(field.defaultValue);
        } else if (std::holds_alternative<bool>(field.defaultValue)) {
            fieldJson["default"] = std::get<bool>(field.defaultValue);
        } else if (std::holds_alternative<json>(field.defaultValue)) {
            fieldJson["default"] = std::get<json>(field.defaultValue);
        }

        if (field.options) {
            fieldJson["options"] = *field.options;
        }
        if (field.validation) {
            fieldJson["validation"] = *field.validation;
        }
        fieldJson["storage"] = field.storage;

        fieldsArr.push_back(fieldJson);
    }
    formJson["fields"] = fieldsArr;

    // Validate
    validate(formJson, schemaPath);

    spdlog::info("Form '{}' successfully loaded and validated", def.formId);
    return def;
}

} // namespace trader::ui



