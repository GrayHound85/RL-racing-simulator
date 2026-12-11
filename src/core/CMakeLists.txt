add_library(race_core)

target_sources(race_core
    PRIVATE
        math.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${PROJECT_SOURCE_DIR}/include/race
        FILES
            ${PROJECT_SOURCE_DIR}/include/race/core/math.hpp
)

target_compile_options(race_core
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)