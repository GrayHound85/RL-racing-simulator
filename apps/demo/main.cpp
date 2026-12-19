#include "sim/sim.hpp"

#include <iostream>
#include <iomanip>

int main() {
    race::sim::Sim simulation;

    constexpr double time_step = 1.0 / 120.0;
    constexpr int number_of_steps = 1200;

    const race::sim::ControlInput input{
        .steering = 0.2,
        .throttle = 1.0,
        .brake = 0.0
    };

    for (int i = 0; i < number_of_steps; ++i) {
        simulation.step(input, time_step);
    }

    const auto& car = simulation.state();

    std::cout << "Simulation complete\n";
    std::cout << "Simulated time: " << number_of_steps * time_step << " s\n";
    std::cout << "Position: (" << car.location.x << ", " << car.location.y << ")\n";
    std::cout << "Speed: " << car.speed << " m/s\n";
    std::cout << "Heading: " << car.heading << " radians\n";

    return 0;
}