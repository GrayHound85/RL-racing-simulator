add_executable(race_demo)

target_sources(race_demo
    PRIVATE
        main.cpp
        app.cpp
        scenes/car_sandbox_scene/car_sandbox_scene.cpp
)

target_include_directories(race_demo
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(race_demo
    PRIVATE
        race_warnings
        race_sanitizers
        race_core
        race_sim
        rlimgui
)
