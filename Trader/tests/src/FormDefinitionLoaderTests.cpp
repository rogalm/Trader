#include <catch2/catch_test_macros.hpp>
#include "trader/ui/FormDefinitionLoader.h"
#include <stdexcept>
#include <fstream>

using namespace trader::ui;

TEST_CASE("FormDefinitionLoader - Load and validate form definition", "[FormDefinitionLoader]") {
    // Using the example YAML and schema from config/
    std::string yamlPath = PROJECT_SOURCE_DIR "/config/trading_diary_shares.example.yaml";
    std::string schemaPath = PROJECT_SOURCE_DIR "/config/trading_diary_form.schema.json";

    SECTION("Load and validate successful") {
        FormDefinition def = FormDefinitionLoader::loadAndValidate(yamlPath, schemaPath);

        REQUIRE(def.version == 1);
        REQUIRE(def.formId == "trading_diary_shares");
        REQUIRE(def.entity == "share_transaction");
        REQUIRE(def.fields.size() >= 5);

        // Check specific fields exist
        auto findField = [&](const std::string& id) {
            auto it = std::find_if(def.fields.begin(), def.fields.end(),
                [&id](const FieldDefinition& f) { return f.id == id; });
            return it != def.fields.end();
        };

        REQUIRE(findField("trade_date"));
        REQUIRE(findField("symbol"));
        REQUIRE(findField("side"));
        REQUIRE(findField("quantity"));
        REQUIRE(findField("currency"));
    }

    SECTION("Field structure validation") {
        FormDefinition def = FormDefinitionLoader::loadAndValidate(yamlPath, schemaPath);

        // Find trade_date field
        auto tradeDateIt = std::find_if(def.fields.begin(), def.fields.end(),
            [](const FieldDefinition& f) { return f.id == "trade_date"; });

        REQUIRE(tradeDateIt != def.fields.end());
        REQUIRE(tradeDateIt->label == "td.field.trade_date");
        REQUIRE(tradeDateIt->type == "date");
        REQUIRE(tradeDateIt->editor == "date_picker");
        REQUIRE(tradeDateIt->required == true);
        REQUIRE(tradeDateIt->editable == "always");
    }

    SECTION("Enum field with options") {
        FormDefinition def = FormDefinitionLoader::loadAndValidate(yamlPath, schemaPath);

        // Find side field (BUY/SELL)
        auto sideIt = std::find_if(def.fields.begin(), def.fields.end(),
            [](const FieldDefinition& f) { return f.id == "side"; });

        REQUIRE(sideIt != def.fields.end());
        REQUIRE(sideIt->type == "enum");
        REQUIRE(sideIt->options.has_value());
    }

    SECTION("Storage mapping") {
        FormDefinition def = FormDefinitionLoader::loadAndValidate(yamlPath, schemaPath);

        auto symbolIt = std::find_if(def.fields.begin(), def.fields.end(),
            [](const FieldDefinition& f) { return f.id == "symbol"; });

        REQUIRE(symbolIt != def.fields.end());
        REQUIRE(symbolIt->storage.contains("column"));
        REQUIRE(symbolIt->storage["column"] == "symbol");
        REQUIRE(symbolIt->storage.contains("nullable"));
        REQUIRE(symbolIt->storage["nullable"] == false);
    }
}

TEST_CASE("FormDefinitionLoader - Error handling", "[FormDefinitionLoader]") {
    std::string schemaPath = PROJECT_SOURCE_DIR "/config/trading_diary_form.schema.json";

    SECTION("File not found") {
        REQUIRE_THROWS_AS(
            FormDefinitionLoader::load("/nonexistent/path.yaml"),
            std::runtime_error
        );
    }

    SECTION("Invalid YAML syntax") {
        // Create a temporary invalid YAML file
        std::string invalidYaml = "/tmp/invalid_form.yaml";
        std::ofstream file(invalidYaml);
        file << "invalid: yaml: syntax: [";
        file.close();

        REQUIRE_THROWS_AS(
            FormDefinitionLoader::load(invalidYaml),
            std::runtime_error
        );
    }
}

TEST_CASE("FormDefinitionLoader - Validation errors", "[FormDefinitionLoader]") {
    SECTION("Missing required fields") {
        std::string invalidYaml = "/tmp/missing_fields.yaml";
        std::string schemaPath = PROJECT_SOURCE_DIR "/config/trading_diary_form.schema.json";

        std::ofstream file(invalidYaml);
        file << "version: 1\nformId: test\n";  // Missing entity and fields
        file.close();

        REQUIRE_THROWS_AS(
            FormDefinitionLoader::loadAndValidate(invalidYaml, schemaPath),
            std::runtime_error
        );
    }

    SECTION("Invalid field type") {
        std::string invalidYaml = "/tmp/invalid_field_type.yaml";
        std::string schemaPath = PROJECT_SOURCE_DIR "/config/trading_diary_form.schema.json";

        std::ofstream file(invalidYaml);
        file << R"(
version: 1
formId: test_form
entity: test_entity
fields:
  - id: test_field
    label: Test
    type: invalid_type
    editor: text
    required: true
    editable: always
    storage:
      column: test
      nullable: false
)";
        file.close();

        REQUIRE_THROWS_AS(
            FormDefinitionLoader::loadAndValidate(invalidYaml, schemaPath),
            std::runtime_error
        );
    }

    SECTION("Enum field without options") {
        std::string invalidYaml = "/tmp/enum_no_options.yaml";
        std::string schemaPath = PROJECT_SOURCE_DIR "/config/trading_diary_form.schema.json";

        std::ofstream file(invalidYaml);
        file << R"(
version: 1
formId: test_form
entity: test_entity
fields:
  - id: test_field
    label: Test
    type: enum
    editor: select
    required: true
    editable: always
    storage:
      column: test
      nullable: false
)";  // Missing options
        file.close();

        REQUIRE_THROWS_AS(
            FormDefinitionLoader::loadAndValidate(invalidYaml, schemaPath),
            std::runtime_error
        );
    }
}


