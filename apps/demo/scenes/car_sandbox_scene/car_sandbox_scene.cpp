#include "car_sandbox_scene.hpp"

#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"

#include <vector>

namespace race::demo
{
    // Public
    CarSandboxScene::CarSandboxScene()
    {
        trackPoints = pointsToTrack(trackShapePoints);
    };

    const char *CarSandboxScene::name() const
    {
        return "Car Sandbox";
    };

    void CarSandboxScene::fixedUpdate(double deltaTime)
    {
        carSim.step(carInput, deltaTime);
        const race::sim::CarState &carState = carSim.state();
        const Vector2 carPos = worldToScreen(carState.location);
        carSprite.carObject = {carPos.x, carPos.y, carWidth, carHeight};
        carSprite.carOrigin = {carWidth / 2, carHeight / 2};
        carSprite.carRotation = static_cast<float>(-carState.heading * RAD2DEG);
    };

    void CarSandboxScene::draw(double)
    {
        DrawSplineCatmullRom(trackPoints.data(), static_cast<int>(trackPoints.size()), 120.0f, DARKGRAY);
        DrawRectanglePro(carSprite.carObject, carSprite.carOrigin, carSprite.carRotation, BLACK);
    };

    void CarSandboxScene::handleInput()
    {
        carInput = {};

        if (IsKeyDown(KEY_UP))
            carInput.throttle += carThrottle;
        if (IsKeyDown(KEY_DOWN))
            carInput.brake += carBrake;
        if (IsKeyDown(KEY_LEFT))
            carInput.steering += carSteering;
        if (IsKeyDown(KEY_RIGHT))
            carInput.steering -= carSteering;
        if (IsKeyDown(KEY_R))
            carSim.reset();
    };

    double CarSandboxScene::fixedDt() const
    {
        return 1.0 / 120.0;
    };

    void CarSandboxScene::drawUI()
    {
        ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(300, 200), ImGuiCond_FirstUseEver);
        rlImGuiBegin();
        ImGui::Begin("Stats", nullptr, ImGuiWindowFlags_NoMove);
        ImGui::Text("FPS: %d", GetFPS());
        ImGui::End();
        rlImGuiEnd();
    }

    // Private
    std::vector<Vector2> CarSandboxScene::pointsToTrack(const std::vector<Vector2> &points)
    {
        std::vector<Vector2> loop;
        loop.reserve(points.size() + 3);

        loop.push_back(points.back());
        loop.insert(loop.end(), points.begin(), points.end());
        loop.push_back(points[0]);
        loop.push_back(points[1]);

        return loop;
    };

    Vector2 CarSandboxScene::worldToScreen(const race::core::Vec2 &world)
    {
        constexpr double pixels_per_metre = 10.0;
        return {
            static_cast<float>(GetScreenWidth() / 2.0 + world.x * pixels_per_metre),
            static_cast<float>(GetScreenHeight() / 2.0 - world.y * pixels_per_metre)};
    };
}