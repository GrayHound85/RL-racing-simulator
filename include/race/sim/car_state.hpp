#pragma once

#include "core/vec2.hpp"

namespace race::sim {

struct CarState {
    race::core::vec2 location{};
    double heading = 0.0;
    double speed = 0.0;
};

}