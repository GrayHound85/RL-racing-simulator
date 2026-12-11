add_executable(race_rl)

target_sources(race_rl
    PRIVATE
        main.cpp
)

target_link_libraries(race_rl
    PRIVATE
        race_warnings
        race_sanitizers
        race_core
        race_sim
)
