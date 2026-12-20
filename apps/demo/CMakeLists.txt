add_executable(race_demo)

target_sources(race_demo
    PRIVATE
        main.cpp
)

target_link_libraries(race_demo
    PRIVATE
        race_warnings
        race_sanitizers
        race_core
        race_sim
        rlimgui
)
