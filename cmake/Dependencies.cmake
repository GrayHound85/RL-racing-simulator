
include(FetchContent)

# ---------------------------------------------------------------------------
# Catch2 - unit tests (only when tests are on)
# ---------------------------------------------------------------------------
if(BUILD_TESTING)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG        v3.8.1
        GIT_SHALLOW    TRUE          # download only that version, not the whole history
    )
    FetchContent_MakeAvailable(Catch2)
endif()

# ---------------------------------------------------------------------------
# Dear ImGui core - used by both the demo and the game
# ImGui has no CMake support, so we download it and make the target ourselves.
# ---------------------------------------------------------------------------
if(RACE_BUILD_DEMO OR RACE_BUILD_GAME)
    FetchContent_Declare(
        imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG        v1.92.7       # the version rlImGui is tested with
        GIT_SHALLOW    TRUE
        SOURCE_SUBDIR  do-not-add    # download only; don't look for a CMakeLists.txt
    )
    FetchContent_MakeAvailable(imgui)

    add_library(imgui_core STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/imgui_demo.cpp     # ImGui::ShowDemoWindow(), the best ImGui tutorial
    )
    # SYSTEM: our strict warnings won't complain about ImGui's own headers
    target_include_directories(imgui_core SYSTEM PUBLIC ${imgui_SOURCE_DIR})
endif()

# ---------------------------------------------------------------------------
# raylib + rlImGui - demo only
# ---------------------------------------------------------------------------
if(RACE_BUILD_DEMO)
    # raylib's own options, set before it is added so it uses them
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG        5.5
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(raylib)        # raylib has CMake support: gives us the 'raylib' target

    # rlImGui connects ImGui to raylib (input + drawing).
    # This tag is made for raylib 5.5 and ImGui 1.92.7, so change all three together.
    FetchContent_Declare(
        rlimgui
        GIT_REPOSITORY https://github.com/raylib-extras/rlImGui.git
        GIT_TAG        Raylib_5_5
        GIT_SHALLOW    TRUE
        SOURCE_SUBDIR  do-not-add
    )
    FetchContent_MakeAvailable(rlimgui)

    add_library(rlimgui STATIC ${rlimgui_SOURCE_DIR}/rlImGui.cpp)
    target_include_directories(rlimgui SYSTEM PUBLIC ${rlimgui_SOURCE_DIR})
    target_link_libraries(rlimgui PUBLIC imgui_core raylib)
endif()

# ---------------------------------------------------------------------------
# GLFW + glad + OpenGL + ImGui OpenGL backend - game only (OFF until M7)
#
# Before turning RACE_BUILD_GAME on:
#   1. Generate glad (OpenGL 3.3, Core profile, C/C++) with the glad web generator.
#   2. Put the files in:  third_party/glad/include/glad/glad.h
#                         third_party/glad/include/KHR/khrplatform.h
#                         third_party/glad/src/glad.c
# ---------------------------------------------------------------------------
if(RACE_BUILD_GAME)
    find_package(OpenGL REQUIRED)             # from your graphics driver: gives OpenGL::GL

    set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG        3.4
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(glfw)          # gives us the 'glfw' target

    add_library(glad STATIC ${PROJECT_SOURCE_DIR}/third_party/glad/src/glad.c)
    target_include_directories(glad SYSTEM PUBLIC ${PROJECT_SOURCE_DIR}/third_party/glad/include)

    add_library(imgui_gl3 STATIC
        ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
    )
    target_include_directories(imgui_gl3 SYSTEM PUBLIC ${imgui_SOURCE_DIR}/backends)
    target_link_libraries(imgui_gl3 PUBLIC imgui_core glfw OpenGL::GL)
endif()