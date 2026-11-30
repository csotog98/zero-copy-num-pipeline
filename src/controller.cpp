#include "controller.hpp"
#include <algorithm>




namespace controller{
    // controller for simulated plant
    SimulatedOneAxisController::SimulatedOneAxisController(double kp) : kp_(kp) {}

    double SimulatedOneAxisController::compute_force(double desired__pos, double measured_pos, bool& saturated) {
        double dif_pos = desired__pos - measured_pos;
        double raw_force = kp_ * dif_pos;
        double clamped_force = std::clamp(raw_force, -max_force_, max_force_);

        saturated = (raw_force != clamped_force);
        last_force_ = clamped_force;
        return clamped_force;

    }

    double SimulatedOneAxisController::get_last_force() const {return last_force_;}
}
