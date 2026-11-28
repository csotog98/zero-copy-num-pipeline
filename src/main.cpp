#include "num_types.hpp"
#include <cstdlib>
#include <random>
#include <algorithm>
#include <iostream>
#include <vector>

inline constexpr double epsilon = 1e-12;

struct TickRecord {
    double desired_pos;
    double measured_pos; //before applying force
    double calculated_force;
    bool saturated; //was force saturated?

    TickRecord(double d_pos) : desired_pos(d_pos) {}
};

//simulated plant (1D hardware)
class SimulatedOneAxisPlant {
    public:
        explicit SimulatedOneAxisPlant(int32_t seed) 
            : rng_(seed), noise_dist_(-max_noise_dist_, max_noise_dist_) {}

        void step(double force, const double dt) {
            force = std::clamp(force, -max_force_, max_force_);
            const double acceleration = (force - damping * velocity_) / mass;
            velocity_ += acceleration * dt;
            velocity_ = std::clamp(velocity_, -max_vel_, max_vel_);
            position_ += velocity_ * dt;
            position_ = std::clamp(position_, -max_pos_, max_pos_);
        }

        double get_position() const {
            return position_;
        }

        double get_noisy_position() {
            return std::clamp(position_ + noise_dist_(rng_), -max_pos_, max_pos_);
        }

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

// controller for simulated plant
class SimulatedOneAxisController {
    public:
        explicit SimulatedOneAxisController(double kp) : kp_(kp) {}

    double compute_force(double desired__pos, double measured_pos, bool& saturated) {
        double dif_pos = desired__pos - measured_pos;
        double raw_force = kp_ * dif_pos;
        double clamped_force = std::clamp(raw_force, -max_force_, max_force_);

        saturated = (raw_force != clamped_force);
        last_force_ = clamped_force;
        return clamped_force;

    }

    double get_last_force() const {return last_force_;}

    private:
        double kp_;
        const double max_force_ = 10.0; // max force the software allows to emit
        double last_force_ = 0.0;
};


void replay_trace(std::vector<TickRecord> recorded_ticks, SimulatedOneAxisController controller){

    std::vector<int> missmatches;

    for (size_t i = 0; i < recorded_ticks.size(); ++i) {
        TickRecord& tick = recorded_ticks[i];
        bool saturated;
        double computed_force = controller.compute_force(tick.desired_pos, tick.measured_pos, saturated);
        if (std::abs(computed_force - tick.calculated_force) > epsilon || saturated != tick.saturated){
            missmatches.push_back(i);
            std::cout << "Missmatch in [" << i << "]" << std::endl; 
        }
    }
    
}


int main(){

    const double kp = 0.005;
    SimulatedOneAxisController control(kp);

    SimulatedOneAxisPlant plant(-1);

    const size_t num_steps = 1000;
    const double dt = 0.1;
    const double desired_pos = 5.0;

    std::vector<TickRecord> recorded_ticks;

    for (size_t i = 0; i < num_steps; ++i){
        TickRecord this_tick(desired_pos);
        this_tick.measured_pos = plant.get_noisy_position();

        this_tick.calculated_force = control.compute_force(desired_pos, this_tick.measured_pos, this_tick.saturated);

        plant.step(this_tick.calculated_force, dt);
        
        recorded_ticks.push_back(this_tick);
        
        (i % 50 == 0) ? (void)(std::cout << plant.get_position() << std::endl) : void();
        
    }

    std::cout << "num of vec " << recorded_ticks.size() << std::endl;

    SimulatedOneAxisController controller_replay(kp);
    replay_trace(recorded_ticks, controller_replay);

    return 0;
}


