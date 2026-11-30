#include <cstdlib>
#include <iostream>
#include <vector>

#include "controller.hpp"
#include "plant.hpp"
#include "replay.hpp"



int main(){

    const double kp = 0.005;
    controller::SimulatedOneAxisController control(kp);

    plant::SimulatedOneAxisPlant plant(-1);

    const size_t num_steps = 1000;
    const double dt = 0.1;
    const double desired_pos = 5.0;

    std::vector<replay::TickRecord> recorded_ticks;

    for (size_t i = 0; i < num_steps; ++i){
        replay::TickRecord this_tick(desired_pos);
        this_tick.measured_pos = plant.get_noisy_position();

        this_tick.calculated_force = control.compute_force(desired_pos, this_tick.measured_pos, this_tick.saturated);

        plant.step(this_tick.calculated_force, dt);
        
        recorded_ticks.push_back(this_tick);
        
        (i % 50 == 0) ? (void)(std::cout << plant.get_position() << std::endl) : void();
        
    }

    std::cout << "num of vec " << recorded_ticks.size() << std::endl;

    controller::SimulatedOneAxisController controller_replay(kp);
    replay_trace(recorded_ticks, controller_replay);

    return 0;
}


