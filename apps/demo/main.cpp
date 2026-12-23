#include "sim/sim.hpp"
#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"

#include <iostream>
#include <vector>
#include <iomanip>

Vector2 world_to_screen(const race::core::vec2 &world)
{
    constexpr double pixels_per_metre = 10.0;
    return {
        static_cast<float>(GetScreenWidth() / 2.0 + world.x * pixels_per_metre),
        static_cast<float>(GetScreenHeight() / 2.0 - world.y * pixels_per_metre)};
}

std::vector<Vector2> points_to_loop(const std::vector<Vector2> points)
{
    std::vector<Vector2> loop;
    loop.reserve(points.size() + 3);

    loop.push_back(points.back());
    loop.insert(loop.end(), points.begin(), points.end());
    loop.push_back(points[0]);
    loop.push_back(points[1]);

    return loop;
}

int main()
{
    /*
    race::sim::Sim simulation;

    constexpr double time_step = 1.0 / 120.0;
    constexpr int number_of_steps = 1200;

    const race::sim::ControlInput input{
        .steering = 0.2,
        .throttle = 1.0,
        .brake = 0.0};

    for (int i = 0; i < number_of_steps; ++i)
    {
        simulation.step(input, time_step);
    }

    const auto &car = simulation.state();

    std::cout << "Simulation complete\n";
    std::cout << "Simulated time: " << number_of_steps * time_step << " s\n";
    std::cout << "Position: (" << car.location.x << ", " << car.location.y << ")\n";
    std::cout << "Speed: " << car.speed << " m/s\n";
    std::cout << "Heading: " << car.heading << " radians\n";
    */

    // Raylib test
    //-----------------------------------------
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 450, "Test");
    SetTargetFPS(60);

    rlImGuiSetup(true); // Set false for light theme
    ImGui::GetIO().IniFilename = nullptr;

    // Settings
    float carWidth = 80.0f;
    float carHeight = 40.0f;
    float carSteering = 5.0f;
    float carThrottle = 4000.0f;
    float carBrake = 5000.0f;

    const std::vector<Vector2> points = {
        {150.0f, 225.0f},
        {250.0f, 100.0f},
        {550.0f, 100.0f},
        {650.0f, 225.0f},
        {550.0f, 350.0f},
        {250.0f, 350.0f},
    };
    const std::vector<Vector2> track_points = points_to_loop(points);

    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    race::sim::Sim simulation;
    constexpr double sim_dt = 1.0 / 20.0;
    double accumulator = 0.0;

    Vector2 carPos = {float(screenWidth / 2), float(screenHeight / 2)};

    while (!WindowShouldClose())
    {
        // Update
        double frameTime = GetFrameTime();
        if (frameTime > 0.25)
            frameTime = 0.25;
        accumulator += frameTime;

        race::sim::ControlInput carInput;

        if (IsKeyDown(KEY_UP))
            carInput.throttle += carThrottle;
        if (IsKeyDown(KEY_DOWN))
            carInput.brake += carBrake;
        if (IsKeyDown(KEY_LEFT))
            carInput.steering += carSteering;
        if (IsKeyDown(KEY_RIGHT))
            carInput.steering -= carSteering;
        if (IsKeyDown(KEY_R))
            simulation.reset();

        while (accumulator >= sim_dt)
        {
            simulation.step(carInput, sim_dt);
            accumulator -= sim_dt;
        }

        const auto &carState = simulation.state();
        carPos = world_to_screen(carState.location);

        Rectangle carObject = {carPos.x, carPos.y, carWidth, carHeight};
        Vector2 carOrigin = {carWidth / 2, carHeight / 2};
        float carRotation = static_cast<float>(-carState.heading * RAD2DEG);

        // Draw
        BeginDrawing();
        ClearBackground(GRAY);
        DrawSplineCatmullRom(track_points.data(), static_cast<int>(track_points.size()), 120.0f, DARKGRAY);
        DrawRectanglePro(carObject, carOrigin, carRotation, BLACK);

        rlImGuiBegin();
        ImGui::Begin("Stats");
        ImGui::Text("FPS: %d", GetFPS());
        ImGui::End();
        rlImGuiEnd();

        // DrawText("Wow it works", 100, 100, 26, WHITE);
        EndDrawing();
    }

    rlImGuiShutdown();
    CloseWindow();

    return 0;
}