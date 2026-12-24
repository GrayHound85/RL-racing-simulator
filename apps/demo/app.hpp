#pragma once

#include "scene.hpp"

#include <memory>

namespace race::demo
{
    class App
    {
    public:
        explicit App();
        ~App();

        void run();

    private:
        void drawMenu();
        std::unique_ptr<Scene> scene_;
    };
}