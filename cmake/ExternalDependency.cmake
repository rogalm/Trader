find_package(imgui REQUIRED CONFIG)
find_package(glfw3 REQUIRED CONFIG)
find_package(OpenGL REQUIRED)
find_package(spdlog REQUIRED CONFIG)
find_package(SQLite3 REQUIRED)
find_package(yaml-cpp REQUIRED CONFIG)
find_package(nlohmann_json REQUIRED CONFIG)

# Resolve backend sources from the local repository copy.
set(IMGUI_BINDINGS_DIR "${PROJECT_SOURCE_DIR}/external/imgui/backends")
if(NOT EXISTS "${IMGUI_BINDINGS_DIR}/imgui_impl_glfw.cpp")
    message(FATAL_ERROR "ImGui backend bindings were not found in the repository: ${IMGUI_BINDINGS_DIR}")
endif()

# GLFW-Target aus Conan ist normalerweise "glfw"
if(TARGET glfw)
    set(GLFW_TARGET glfw)
elseif(TARGET glfw3::glfw)
    set(GLFW_TARGET glfw3::glfw)
else()
    message(FATAL_ERROR "Kein bekanntes GLFW-CMake-Target gefunden")
endif()