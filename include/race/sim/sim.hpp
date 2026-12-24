#pragma once

#include "sim/car_state.hpp"

namespace race::sim
{

    struct ControlInput
    {
        double steering = 0.0;
        double throttle = 0.0;
        double brake = 0.0;
    };

    struct SimConfig
    {
        double acceleration = 5.0;
        double max_lateral_acceleration = 10.0;
        double braking_deceleration = 10.0;
        double drag = 0.1;
        double wheelbase = 2.5;
        double max_steering_angle = 0.5;
    };

    class Sim
    {
    public:
        explicit Sim(SimConfig config = {});

        void reset(const CarState &initial_state = {});
        void step(const ControlInput &input, double delta_time);

        [[nodiscard]] const CarState &state() const noexcept;

    private:
        SimConfig config_;
        CarState state_;
    };

}