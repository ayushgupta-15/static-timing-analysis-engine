#pragma once
#include "timing_analysis.h"

namespace sta {

class SetupAnalysis : public TimingAnalysis {
public:
    SetupAnalysis(std::unique_ptr<Circuit> circuit, std::unique_ptr<DelayModel> delay_model, double clock_period)
        : TimingAnalysis(std::move(circuit), std::move(delay_model), clock_period) {}

protected:
    void propagate_arrival_time(const std::vector<Node*>& topo_order) override;
    void propagate_required_time(const std::vector<Node*>& topo_order) override;
};

} // namespace sta
