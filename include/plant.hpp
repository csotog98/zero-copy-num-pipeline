#pragma once

#include <random>
#include "num_types.hpp"

namespace plant {
    //simulated plant (1D hardware)
    class SimulatedOneAxisPlant {
        public:
            explicit SimulatedOneAxisPlant(sim::int32_t seed);
            void step(double force, const double dt);
            double get_position() const;
            double get_noisy_position();

        private:
            const double damping = 0.1;
            const double mass = 1.0;
            const double max_noise_dist_ = 0.001;
            const double max_force_ = 10.0; // max force the mahine can do
            const double max_vel_ = 10.0;
            const double max_pos_ = 10.0;
            std::mt19937 rng_;
            std::uniform_real_distribution<double> noise_dist_;
            double position_ = 0.0;
            double velocity_ = 0.0;
    };
}