cmake_minimum_required(VERSION 3.23)

project(RaceRL
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Dependencies
#-------------------------------------------
# Catch2
Include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1 # or a later release
)

FetchContent_MakeAvailable(Catch2)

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

add_library(race_sanitizers INTERFACE)

target_compile_options(race_sanitizers
    INTERFACE
        "$<$<CONFIG:Debug>:-fsanitize=address,undefined;-fno-sanitize-recover=undefined;-fno-omit-frame-pointer>"
)

target_link_options(race_sanitizers
    INTERFACE
        "$<$<CONFIG:Debug>:-fsanitize=address,undefined;-fno-sanitize-recover=undefined>"
)

add_subdirectory(src/core)
add_subdirectory(src/sim)

# Executables
#-------------------------------------------
add_subdirectory(apps/demo)

if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()
