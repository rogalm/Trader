/**
 * Example: How to use FormDefinitionLoader
 *
 * To integrate form definitions into TradingDiary:
 *
 * 1. In TradingDiary constructor, load the form:
 *
 *     auto formDef = trader::ui::FormDefinitionLoader::loadAndValidate(
 *         PROJECT_SOURCE_DIR "/config/trading_diary_shares.example.yaml",
 *         PROJECT_SOURCE_DIR "/config/trading_diary_form.schema.json"
 *     );
 *
 * 2. Access fields:
 *
 *     for (const auto& field : formDef.fields) {
 *         std::cout << "Field: " << field.id
 *                   << " Type: " << field.type
 *                   << " Required: " << field.required << std::endl;
 *     }
 *
 * 3. Dynamically generate ImGui forms based on FieldDefinition:
 *
 *     for (const auto& field : formDef.fields) {
 *         ImGui::Text(field.label.c_str());
 *
 *         if (field.type == "string" && field.editor == "text") {
 *             ImGui::InputText(field.id.c_str(), &buffer);
 *         } else if (field.type == "enum" && field.editor == "select") {
 *             // Render select dropdown
 *             // Use field.options to populate combo box
 *         }
 *     }
 *
 * 4. Error Handling:
 *
 *     try {
 *         auto def = FormDefinitionLoader::loadAndValidate(yamlPath, schemaPath);
 *     } catch (const std::runtime_error& e) {
 *         spdlog::error("Form loading failed: {}", e.what());
 *         // Handle gracefully
 *     }
 *
 */

#include "trader/ui/FormDefinitionLoader.h"

// Example function (not part of TradingDiary yet, just documentation)
void exampleFormUsage() {
    using namespace trader::ui;

    try {
        // Load and validate the shares form definition
        FormDefinition sharesForm = FormDefinitionLoader::loadAndValidate(
            "/path/to/config/trading_diary_shares.example.yaml",
            "/path/to/config/trading_diary_form.schema.json"
        );

        // Access loaded form properties
        std::cout << "Form ID: " << sharesForm.formId << std::endl;
        std::cout << "Entity: " << sharesForm.entity << std::endl;
        std::cout << "Total fields: " << sharesForm.fields.size() << std::endl;

        // Iterate through fields
        for (const auto& field : sharesForm.fields) {
            std::cout << "\n  Field: " << field.id << std::endl;
            std::cout << "    Label: " << field.label << std::endl;
            std::cout << "    Type: " << field.type << std::endl;
            std::cout << "    Editor: " << field.editor << std::endl;
            std::cout << "    Required: " << (field.required ? "yes" : "no") << std::endl;
            std::cout << "    Editable: " << field.editable << std::endl;

            if (field.validation) {
                std::cout << "    Validation rules defined" << std::endl;
            }

            if (field.options) {
                std::cout << "    Has selection options" << std::endl;
            }
        }

    } catch (const std::runtime_error& e) {
        std::cerr << "Error loading form: " << e.what() << std::endl;
    }
}

