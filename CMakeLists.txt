cmake_minimum_required(VERSION 4.2)

project(Trader VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --------------------------------------------------
# Optionen
# --------------------------------------------------
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)
include(CTest)

# --------------------------------------------------
# GLFW
# --------------------------------------------------
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

# --------------------------------------------------
# External dependencies
# --------------------------------------------------
list(APPEND CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/cmake)
include(ExternalDependency)

# --------------------------------------------------
# Target settings and subdirectories
# --------------------------------------------------
set(TRADER_TARGET "Trader")
set(TRADER_PATH "${PROJECT_SOURCE_DIR}/${TRADER_TARGET}")

add_subdirectory(${TRADER_PATH})

if(BUILD_TESTING)
	add_subdirectory(${TRADER_PATH}/tests)
endif()


# --------------------------------------------------
# cmake messages
# --------------------------------------------------
message(STATUS ">>>>>>>>>>>>>>>>>>>>>>>>>> Root CMakeLists.txt <<<<<<<<<<<<<<<<<<<<<<<<<<<<<")
message(STATUS "TRADER_TARGET : " ${TRADER_TARGET})
message(STATUS "TRADER_PATH : " ${TRADER_PATH})
message(STATUS ">>>>>>>>>>>>>>>>>>>>>>>>>> Root CMakeLists.txt <<<<<<<<<<<<<<<<<<<<<<<<<<<<<")