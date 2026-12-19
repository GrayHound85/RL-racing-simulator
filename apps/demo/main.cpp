#include "sim/sim.hpp"

#include <iostream>
#include <iomanip>

int main() {
    racing::simulation::Simulation simulation;

    constexpr double time_step = 1.0 / 120.0;
    constexpr int number_of_steps = 1200;

    const racing::simulation::ControlInput input{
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
    std::cout << "Position: (" << car.x << ", " << car.y << ")\n";
    std::cout << "Speed: " << car.speed << " m/s\n";
    std::cout << "Heading: " << car.heading << " radians\n";

    std::cout << std::setprecision(17);
    std::cout << 0.1 << '\n';           // shows what is actually stored
    std::cout << 0.1 + 0.2 << '\n';
    std::cout << 1.0 / 120.0 << '\n';

    double total = 0.0;
    for (int i = 0; i < 120; ++i) total += 1.0 / 120.0;
    std::cout << total << '\n';         // 120 steps of 1/120: is it exactly 1?

    return 0;
}