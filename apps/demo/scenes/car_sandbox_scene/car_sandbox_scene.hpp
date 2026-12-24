#pragma once

#include "scene.hpp"
#include "sim/car_state.hpp"
#include "sim/sim.hpp"
#include "core/vec2.hpp"

#include "raylib.h"

#include <vector>

namespace race::demo
{
    class CarSandboxScene : public Scene
    {
    public:
        explicit CarSandboxScene();
        const char *name() const override;
        void fixedUpdate(double dt) override;
        void draw(double alpha) override;
        void handleInput() override;
        double fixedDt() const override;
        void drawUI() override;

    private:
        float carWidth = 80.0f;
        float carHeight = 40.0f;
        float carSteering = 5.0f;
        float carThrottle = 4000.0f;
        float carBrake = 5000.0f;

        struct CarSprite
        {
            Rectangle carObject;
            Vector2 carOrigin;
            float carRotation;
        };
        CarSprite carSprite{};

        race::sim::Sim carSim;
        race::sim::ControlInput carInput;
        std::vector<Vector2> trackShapePoints = {
            {150.0f, 225.0f},
            {250.0f, 100.0f},
            {550.0f, 100.0f},
            {650.0f, 225.0f},
            {550.0f, 350.0f},
            {250.0f, 350.0f},
        };
        std::vector<Vector2> trackPoints;

        Vector2 worldToScreen(const race::core::Vec2 &worldCoords);
        std::vector<Vector2> pointsToTrack(const std::vector<Vector2> &points);
    };

}