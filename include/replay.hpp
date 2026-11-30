#pragma once

#include "controller.hpp" 
#include <vector>

namespace replay {
    struct TickRecord {
        double desired_pos;
        double measured_pos; //before applying force
        double calculated_force;
        bool saturated = false; //was force saturated?

        explicit TickRecord(double d_pos) : desired_pos(d_pos) {}
    };



    void replay_trace(const std::vector<TickRecord>& recorded_ticks, controller::SimulatedOneAxisController& controller);
}