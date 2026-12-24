#pragma once

namespace race::demo
{
    class Scene
    {
    public:
        virtual ~Scene() = default;

        // Required
        virtual const char *name() const = 0;
        virtual void fixedUpdate(double dt) = 0;
        virtual void draw(double alpha) = 0;

        // Optional
        virtual double fixedDt() const { return 1.0 / 120.0; }
        virtual void handleInput() {}
        virtual void drawUI() {}
    };
}