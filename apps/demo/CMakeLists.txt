add_executable(race_rl)

target_sources(race_rl
    PRIVATE
        main.cpp
)

target_compile_options(race_rl
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

target_link_libraries(race_rl
    PRIVATE
        race_core
        race_sim
)
