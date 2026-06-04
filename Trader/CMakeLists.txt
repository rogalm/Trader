

set(TRADER_SOURCES
        src/main.cpp
        src/ui/Window.cpp
        src/core/Log.cpp
)

add_executable(${TRADER_TARGET} ${TRADER_SOURCES})

# ImGui-Core kommt aus Conan.
target_link_libraries(${TRADER_TARGET} PRIVATE
        imgui::imgui
        ${GLFW_TARGET}
        OpenGL::GL
        spdlog::spdlog
)

target_sources(${TRADER_TARGET} PRIVATE
        "${IMGUI_BINDINGS_DIR}/imgui_impl_glfw.cpp"
        "${IMGUI_BINDINGS_DIR}/imgui_impl_opengl3.cpp"
)

target_include_directories(${TRADER_TARGET} PRIVATE
        "${IMGUI_BINDINGS_DIR}"
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

if(APPLE)
    target_compile_definitions(${TRADER_TARGET} PRIVATE GL_SILENCE_DEPRECATION)
endif()

# Log directory (relative to project root; created at runtime if missing).
set(TRADER_LOG_DIR "${PROJECT_SOURCE_DIR}/log")
target_compile_definitions(${TRADER_TARGET} PRIVATE
        TRADER_LOG_DIR="${TRADER_LOG_DIR}"
        SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_TRACE
)

if(MSVC)
    target_compile_options(${TRADER_TARGET} PRIVATE /W4 /permissive-)
else()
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