cmake_minimum_required(VERSION 3.23)

project(RaceRL
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Libraries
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

add_subdirectory(src/core)
add_subdirectory(src/sim)

# Executables
#-------------------------------------------
add_subdirectory(apps/demo)
