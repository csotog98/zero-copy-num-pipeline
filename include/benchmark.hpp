#pragma once

#include <vector>
#include "num_types.hpp"
#include "controller.hpp"
#include "replay.hpp"



namespace benchmark {
    void run_benchmark(const std::vector<float>& input, 
        float scale, 
        float bias,
        size_t kIterations
    );

    void replay_trace(std::vector<TickRecord>& recorded_ticks, SimulatedOneAxisController& controller);
}