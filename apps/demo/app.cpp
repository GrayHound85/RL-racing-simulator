#include "app.hpp"
#include "scenes/car_sandbox_scene/car_sandbox_scene.hpp"

#include "raylib.h"
#include "rlImGui.h"
#include "imgui.h"

#include <memory>

namespace race::demo
{
    App::App()
    {
        // Window settings
        SetConfigFlags(FLAG_WINDOW_RESIZABLE);
        InitWindow(800, 450, "Test");
        rlImGuiSetup(true); // Set false for light theme
        SetTargetFPS(60);
    };

    App::~App()
    {
        rlImGuiShutdown();
        CloseWindow();
    }

    void App::run()
    {
        ImGui::GetIO().IniFilename = nullptr;

        // Accumulator
        double accumulator = 0.0;

        while (!WindowShouldClose())
        {
            // Update
            double frameTime = GetFrameTime();
            if (frameTime > 0.25f)
                frameTime = 0.25f;

            BeginDrawing();
            ClearBackground(GRAY);

            if (scene_)
            {
                // Update
                scene_->handleInput();
                accumulator += frameTime;
                const double deltaTime = scene_->fixedDt();
                while (accumulator >= deltaTime)
                {
                    scene_->fixedUpdate(deltaTime);
                    accumulator -= deltaTime;
                };
                // Draw
                scene_->draw(accumulator / deltaTime);
                scene_->drawUI();
            }
            else
            {
                drawMenu();
            }

            EndDrawing();
        }
    };

    void App::drawMenu()
    {
        rlImGuiBegin();
        ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(300, 200), ImGuiCond_FirstUseEver);
        ImGui::Begin("Select a scene", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground);

        if (ImGui::Button("Car Sandbox"))
        {
            scene_ = std::make_unique<CarSandboxScene>();
        };

        ImGui::End();
        rlImGuiEnd();
    };
}
