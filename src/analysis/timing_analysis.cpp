#include "timing_analysis.h"
#include "core/timing_graph_builder.h"
#include "analysis/topo_sort.h"
#include "analysis/required_time.h"
#include <iostream>

namespace sta {

TimingAnalysis::TimingAnalysis(std::unique_ptr<Circuit> circuit, std::unique_ptr<DelayModel> delay_model, double clock_period)
    : circuit_(std::move(circuit)), delay_model_(std::move(delay_model)), clock_period_(clock_period) {}

void TimingAnalysis::run() {
    timing_graph_ = TimingGraphBuilder::build(circuit_.get(), delay_model_.get());
    
    auto topo_order = TopoSort::sort(timing_graph_.get());
    if (topo_order.empty()) {
        std::cerr << "Error: Combinational loop detected in the timing graph." << std::endl;
        return;
    }

    propagate_arrival_time(topo_order);
    propagate_required_time(topo_order);

    critical_path_ = RequiredTimePropagation::extract_critical_path(timing_graph_.get());
}

} // namespace sta
