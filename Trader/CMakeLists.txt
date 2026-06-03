

set(TRADER_SOURCES
        src/main.cpp
)

add_executable(${TRADER_TARGET} ${TRADER_SOURCES})

# ImGui-Core kommt aus Conan.
target_link_libraries(${TRADER_TARGET} PRIVATE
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