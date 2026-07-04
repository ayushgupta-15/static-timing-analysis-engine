#include "setup_analysis.h"
#include "analysis/arrival_time.h"
#include "analysis/required_time.h"

namespace sta {

void SetupAnalysis::propagate_arrival_time(const std::vector<Node*>& topo_order) {
    ArrivalTimePropagation::propagate(topo_order);
}

void SetupAnalysis::propagate_required_time(const std::vector<Node*>& topo_order) {
    RequiredTimePropagation::propagate(topo_order, clock_period_);
}

} // namespace sta
