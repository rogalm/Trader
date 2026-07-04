set(TRADER_CORE_TARGET "${TRADER_TARGET}_core")

add_library(${TRADER_CORE_TARGET}
        src/core/Log.cpp
        src/storage/Database.cpp
        src/storage/Migration.cpp
        src/storage/TransactionRepository.cpp
        src/storage/HttpTransactionRepository.cpp
        src/storage/GrpcTransactionRepository.cpp
        src/storage/LocalStorageBackend.cpp
        src/storage/RemoteStorageBackend.cpp
        src/storage/AppSettingsRepository.cpp
        src/storage/MemoryAppSettingsRepository.cpp
        src/ui/FormDefinitionLoader.cpp
)

target_include_directories(${TRADER_CORE_TARGET} PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(${TRADER_CORE_TARGET} PUBLIC
        spdlog::spdlog
        SQLite::SQLite3
        yaml-cpp::yaml-cpp
        nlohmann_json::nlohmann_json
)

add_executable(${TRADER_TARGET}
        src/main.cpp
        src/ui/Window.cpp
        src/ui/TradingDiary.cpp
        src/ui/OptionsWindow.cpp
        src/ui/I18n.cpp
)

# ImGui-Core kommt aus Conan.
target_link_libraries(${TRADER_TARGET} PRIVATE
        ${TRADER_CORE_TARGET}
        imgui::imgui
        ${GLFW_TARGET}
        OpenGL::GL
)

target_sources(${TRADER_TARGET} PRIVATE
        "${IMGUI_BINDINGS_DIR}/imgui_impl_glfw.cpp"
        "${IMGUI_BINDINGS_DIR}/imgui_impl_opengl3.cpp"
)

target_include_directories(${TRADER_TARGET} PRIVATE
        "${IMGUI_BINDINGS_DIR}"
)

if(APPLE)
    target_compile_definitions(${TRADER_TARGET} PRIVATE GL_SILENCE_DEPRECATION)
endif()

# Log directory (relative to project root; created at runtime if missing).
set(TRADER_LOG_DIR        "${PROJECT_SOURCE_DIR}/log")
set(TRADER_DATA_DIR       "${PROJECT_SOURCE_DIR}/data")
set(TRADER_MIGRATIONS_DIR "${PROJECT_SOURCE_DIR}/db/migrations")
target_compile_definitions(${TRADER_TARGET} PRIVATE
        TRADER_LOG_DIR="${TRADER_LOG_DIR}"
        TRADER_DATA_DIR="${TRADER_DATA_DIR}"
        TRADER_MIGRATIONS_DIR="${TRADER_MIGRATIONS_DIR}"
        SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_TRACE
)

if(MSVC)
    target_compile_options(${TRADER_CORE_TARGET} PRIVATE /W4 /permissive-)
    target_compile_options(${TRADER_TARGET} PRIVATE /W4 /permissive-)
else()
    target_compile_options(${TRADER_CORE_TARGET} PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(${TRADER_TARGET} PRIVATE -Wall -Wextra -Wpedantic)
endif()

# --------------------------------------------------
# cmake messages
# --------------------------------------------------
message(STATUS ">>>>>>>>>>>>>>>>>>>>>>>>>> Root Trader/CMakeLists.txt <<<<<<<<<<<<<<<<<<<<<<<<<<<<<")
message(STATUS "IMGUI_BINDINGS_DIR : " ${IMGUI_BINDINGS_DIR})
message(STATUS "GLFW_TARGET : " ${GLFW_TARGET})
message(STATUS "imgui_SRC_DIRS : " ${imgui_SRC_DIRS})
message(STATUS ">>>>>>>>>>>>>>>>>>>>>>>>>> Root Trader/CMakeLists.txt <<<<<<<<<<<<<<<<<<<<<<<<<<<<<")