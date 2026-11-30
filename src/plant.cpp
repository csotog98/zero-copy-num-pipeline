#include "plant.hpp"
#include <algorithm>


namespace plant {
    SimulatedOneAxisPlant::SimulatedOneAxisPlant(int32_t seed) 
        : rng_(seed), noise_dist_(-max_noise_dist_, max_noise_dist_) {}

    void SimulatedOneAxisPlant::step(double force, const double dt) {
        force = std::clamp(force, -max_force_, max_force_);
        const double acceleration = (force - damping * velocity_) / mass;
        velocity_ += acceleration * dt;
        velocity_ = std::clamp(velocity_, -max_vel_, max_vel_);
        position_ += velocity_ * dt;
        position_ = std::clamp(position_, -max_pos_, max_pos_);
    }

    double SimulatedOneAxisPlant::get_position() const {
        return position_;
    }

    double SimulatedOneAxisPlant::get_noisy_position() {
        return std::clamp(position_ + noise_dist_(rng_), -max_pos_, max_pos_);
    }
}

