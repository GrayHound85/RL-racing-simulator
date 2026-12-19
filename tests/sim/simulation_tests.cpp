#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "core/math.hpp"
#include "sim/sim.hpp"

#include <algorithm>
#include <cmath>

using Catch::Matchers::WithinAbs;
using race::sim::CarState;
using race::sim::ControlInput;
using race::sim::Sim;
using race::sim::SimConfig;

namespace {

constexpr double time_step = 1.0 / 120.0; // seconds
constexpr int steps_per_second = 120;

} // namespace

TEST_CASE("car at rest with no input stays at rest") {
    Sim simulation;

    for (int i = 0; i < 10 * steps_per_second; ++i) {
        simulation.step(ControlInput{}, time_step);
    }

    // Exact comparison is safe here: nothing should ever change these zeros.
    const CarState& car = simulation.state();
    REQUIRE(car.x == 0.0);
    REQUIRE(car.y == 0.0);
    REQUIRE(car.heading == 0.0);
    REQUIRE(car.speed == 0.0);
}

TEST_CASE("braking stops the car without making its speed negative") {
    Sim simulation;
    simulation.reset(CarState{.speed = 10.0});

    const ControlInput full_brake{.brake = 1.0};

    // 10 m/s at 10 m/s^2 takes at most 1 second to stop, so 3 seconds
    // also checks that the car stays stopped while still braking.
    for (int i = 0; i < 3 * steps_per_second; ++i) {
        simulation.step(full_brake, time_step);
        REQUIRE(simulation.state().speed >= 0.0);
    }

    REQUIRE(simulation.state().speed == 0.0);
}

TEST_CASE("full throttle converges to the top speed") {
    // Written out so this test still works if the defaults change.
    const SimConfig config{.acceleration = 5.0, .drag = 0.1};
    Sim simulation{config};

    const ControlInput full_throttle{.throttle = 1.0};

    // The car only creeps up on its top speed, so give it plenty of time.
    for (int i = 0; i < 200 * steps_per_second; ++i) {
        simulation.step(full_throttle, time_step);
    }

    // Top speed is where drag cancels the engine: acceleration / drag = 50 m/s.
    REQUIRE_THAT(simulation.state().speed, WithinAbs(50.0, 1e-3));
}

TEST_CASE("constant steering drives a circle of the expected radius") {
    // No drag, so the car keeps a constant speed without any throttle.
    const SimConfig config{
        .drag = 0.0,
        .wheelbase = 2.5,
        .max_steering_angle = 0.5
    };
    Sim simulation{config};
    simulation.reset(CarState{.speed = 10.0});

    const ControlInput full_steering{.steering = 1.0};

    // One lap takes about 2.9 seconds, so 4 seconds covers the whole circle.
    // The furthest the car gets from its start is the circle's diameter.
    double diameter = 0.0;
    for (int i = 0; i < 4 * steps_per_second; ++i) {
        simulation.step(full_steering, time_step);

        const CarState& car = simulation.state();
        diameter = std::max(
            diameter,
            race::core::distance(0.0, 0.0, car.x, car.y)
        );
    }

    const double expected_radius =
        config.wheelbase / std::tan(config.max_steering_angle);

    REQUIRE_THAT(diameter / 2.0, WithinAbs(expected_radius, 0.01));
}

TEST_CASE("same inputs give exactly the same result") {
    Sim first;
    Sim second;

    for (int i = 0; i < 10 * steps_per_second; ++i) {
        // Change the controls over time so the whole model gets used.
        const double time = i * time_step;
        const ControlInput input{
            .steering = std::sin(time),
            .throttle = 1.0,
            .brake = i % 240 < 30 ? 1.0 : 0.0
        };

        first.step(input, time_step);
        second.step(input, time_step);
    }

    // Exact comparison on purpose: "nearly the same" is not deterministic.
    REQUIRE(first.state().x == second.state().x);
    REQUIRE(first.state().y == second.state().y);
    REQUIRE(first.state().heading == second.state().heading);
    REQUIRE(first.state().speed == second.state().speed);
}
