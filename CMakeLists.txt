cmake_minimum_required(VERSION 3.23)

project(RaceRL
    VERSION 0.1.0
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Options
#-------------------------------------------
include(CTest)

option(RACE_BUILD_DEMO "Build the raylib demo app" ON)
option(RACE_BUILD_GAME "Build the OpenGL game app (needs glad files, see cmake/Dependencies.cmake)" OFF)

# Build settings
#-------------------------------------------
add_library(race_warnings INTERFACE)

target_compile_options(race_warnings
    INTERFACE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wsign-conversion
        -Wshadow
)

add_library(race_sanitizers INTERFACE)

target_compile_options(race_sanitizers
    INTERFACE
        "$<$<CONFIG:Debug>:-fsanitize=address,undefined;-fno-sanitize-recover=undefined;-fno-omit-frame-pointer>"
)

target_link_options(race_sanitizers
    INTERFACE
        "$<$<CONFIG:Debug>:-fsanitize=address,undefined;-fno-sanitize-recover=undefined>"
)

# External dependencies
#-------------------------------------------
include(cmake/Dependencies.cmake)
# Catch2, Raylib, IamGUI

# Libraries
#-------------------------------------------
add_subdirectory(src/core)
add_subdirectory(src/sim)

# Executables
#-------------------------------------------
if(RACE_BUILD_DEMO)
    add_subdirectory(apps/demo)
endif()

# if(RACE_BUILD_GAME)
#     add_subdirectory(apps/game)
# endif()

# add_subdirectory(apps/trainer)

# Tests
#-------------------------------------------
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()