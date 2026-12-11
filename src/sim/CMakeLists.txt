add_library(race_sim)

target_sources(race_sim
    PRIVATE
        sim.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${PROJECT_SOURCE_DIR}/include/race
        FILES
            ${PROJECT_SOURCE_DIR}/include/race/sim/sim.hpp
            ${PROJECT_SOURCE_DIR}/include/race/sim/car_state.hpp
)

target_compile_options(race_sim
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)
