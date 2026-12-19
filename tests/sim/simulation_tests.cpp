#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "core/math.hpp"
#include "sim/sim.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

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
    REQUIRE(car.location.x == 0.0);
    REQUIRE(car.location.y == 0.0);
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

TEST_CASE("heading of zero drives straight along the x axis") {
    // No drag, so the car keeps a constant speed without any throttle.
    Sim simulation{SimConfig{.drag = 0.0}};
    simulation.reset(CarState{.speed = 10.0});

    for (int i = 0; i < steps_per_second; ++i) {
        simulation.step(ControlInput{}, time_step);
    }

    // 10 m/s for 1 second is 10 metres, all of it along x.
    const CarState& car = simulation.state();
    REQUIRE_THAT(car.location.x, WithinAbs(10.0, 1e-9));
    REQUIRE_THAT(car.location.y, WithinAbs(0.0, 1e-9));
    REQUIRE(car.heading == 0.0);
}

TEST_CASE("constant steering drives a circle of the expected radius") {
    // No drag, so the car keeps a constant speed without any throttle.
    const SimConfig config{
        .drag = 0.0,
        .wheelbase = 2.5,
        .max_steering_angle = 0.5
    };
    Sim simulation{config};

    // Slow enough that the tyres never reach their grip limit.
    simulation.reset(CarState{.speed = 5.0});

    const ControlInput full_steering{.steering = 1.0};

    // One lap takes about 5.8 seconds, so 7 seconds covers the whole circle.
    // The furthest the car gets from its start is the circle's diameter.
    double diameter = 0.0;
    for (int i = 0; i < 7 * steps_per_second; ++i) {
        simulation.step(full_steering, time_step);

        const CarState& car = simulation.state();
        diameter = std::max(
            diameter,
            race::core::distance(0.0, 0.0, car.location.x, car.location.y)
        );
    }

    const double expected_radius =
        config.wheelbase / std::tan(config.max_steering_angle);

    REQUIRE_THAT(diameter / 2.0, WithinAbs(expected_radius, 0.01));
}

TEST_CASE("sideways acceleration reaches the grip limit but never exceeds it") {
    const SimConfig config{.max_lateral_acceleration = 10.0};

    // Steer fully one way, then fully the other.
    for (const double steering : {1.0, -1.0}) {
        Sim simulation{config};
        const ControlInput input{.steering = steering, .throttle = 1.0};

        double largest = 0.0; // m/s^2
        for (int i = 0; i < 20 * steps_per_second; ++i) {
            const double old_heading = simulation.state().heading;
            simulation.step(input, time_step);

            const CarState& car = simulation.state();
            const double turning_rate = (car.heading - old_heading) / time_step;
            largest = std::max(largest, std::abs(car.speed * turning_rate));
        }

        // Too high means the limit is broken. Too low means the car never
        // cornered hard enough to test it.
        REQUIRE_THAT(largest, WithinAbs(config.max_lateral_acceleration, 1e-6));
    }
}

TEST_CASE("negative grip limit is rejected") {
    const SimConfig config{.max_lateral_acceleration = -1.0};

    REQUIRE_THROWS_AS(Sim{config}, std::invalid_argument);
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
    REQUIRE(first.state().location.x == second.state().location.x);
    REQUIRE(first.state().location.y == second.state().location.y);
    REQUIRE(first.state().heading == second.state().heading);
    REQUIRE(first.state().speed == second.state().speed);
}
