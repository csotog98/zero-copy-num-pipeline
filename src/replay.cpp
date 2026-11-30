#include "replay.hpp"
#include <iostream>
#include "num_types.hpp"

void replay::replay_trace(const std::vector<TickRecord>& recorded_ticks, controller::SimulatedOneAxisController& controller){

    std::vector<int> missmatches;

    for (size_t i = 0; i < recorded_ticks.size(); ++i) {
        const TickRecord& tick = recorded_ticks[i];
        bool saturated;
        const double computed_force = controller.compute_force(tick.desired_pos, tick.measured_pos, saturated);
        if (std::abs(computed_force - tick.calculated_force) > sim::epsilon || saturated != tick.saturated){
            missmatches.push_back(i);
            std::cout << "Missmatch in [" << i << "]" << std::endl; 
        }
    }
    
}