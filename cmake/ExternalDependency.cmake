find_package(imgui REQUIRED CONFIG)
find_package(glfw3 REQUIRED CONFIG)
find_package(OpenGL REQUIRED)

# Resolve backend sources from the Conan imgui package (res/bindings).
if(CMAKE_BUILD_TYPE)
    string(TOUPPER "${CMAKE_BUILD_TYPE}" TRADER_BUILD_TYPE_UPPER)
    set(_IMGUI_PACKAGE_FOLDER_VAR "imgui_PACKAGE_FOLDER_${TRADER_BUILD_TYPE_UPPER}")
endif()

if(DEFINED _IMGUI_PACKAGE_FOLDER_VAR AND DEFINED ${_IMGUI_PACKAGE_FOLDER_VAR})
    set(IMGUI_BINDINGS_DIR "${${_IMGUI_PACKAGE_FOLDER_VAR}}/res/bindings")
elseif(DEFINED imgui_PACKAGE_FOLDER_DEBUG)
    set(IMGUI_BINDINGS_DIR "${imgui_PACKAGE_FOLDER_DEBUG}/res/bindings")
elseif(DEFINED imgui_PACKAGE_FOLDER_RELEASE)
    set(IMGUI_BINDINGS_DIR "${imgui_PACKAGE_FOLDER_RELEASE}/res/bindings")
endif()

if(NOT IMGUI_BINDINGS_DIR OR NOT EXISTS "${IMGUI_BINDINGS_DIR}/imgui_impl_glfw.cpp")
    message(FATAL_ERROR "ImGui backend bindings were not found in the Conan package")
endif()

# GLFW-Target aus Conan ist normalerweise "glfw"
if(TARGET glfw)
    set(GLFW_TARGET glfw)
elseif(TARGET glfw3::glfw)
    set(GLFW_TARGET glfw3::glfw)
else()
    message(FATAL_ERROR "Kein bekanntes GLFW-CMake-Target gefunden")
endif()