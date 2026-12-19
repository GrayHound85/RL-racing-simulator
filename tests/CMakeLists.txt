add_executable(race_tests
    core/math_tests.cpp
    sim/simulation_tests.cpp
)

target_link_libraries(race_tests
    PRIVATE
        race_sim
        race_core
        race_warnings            # same strictness as the real code
        race_sanitizers
        Catch2::Catch2WithMain     # Catch2, plus a ready-made main()
)

# Make Catch2's CMake helpers available, then register every TEST_CASE with CTest
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(race_tests)