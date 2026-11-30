#pragma once



namespace controller {
    // controller for simulated plant
    class SimulatedOneAxisController {
        public:
            explicit SimulatedOneAxisController(double kp);
            double compute_force(double desired__pos, double measured_pos, bool& saturated);
            double get_last_force() const;

        private:
            double kp_;
            const double max_force_ = 10.0; // max force the software allows to emit
            double last_force_ = 0.0;
    };
}

