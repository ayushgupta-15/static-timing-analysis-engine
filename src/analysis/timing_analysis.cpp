#include "timing_analysis.h"
#include "core/timing_graph_builder.h"
#include "analysis/topo_sort.h"
#include "analysis/required_time.h"

namespace sta {

TimingAnalysis::TimingAnalysis(std::unique_ptr<Circuit> circuit, std::unique_ptr<DelayModel> delay_model, double clock_period)
    : circuit_(std::move(circuit)), delay_model_(std::move(delay_model)), clock_period_(clock_period) {}

void TimingAnalysis::run() {
    try {
        timing_graph_ = TimingGraphBuilder::build(circuit_.get(), delay_model_.get());
    } catch (const std::exception& e) {
        status_ = Status::ERROR_UNKNOWN_GATE_TYPE;
        error_message_ = e.what();
        return;
    }

    auto topo_order = TopoSort::sort(timing_graph_.get());
    if (topo_order.empty()) {
        status_ = Status::ERROR_COMBINATIONAL_LOOP;
        error_message_ = "Combinational loop detected in the timing graph.";
        return;
    }

    propagate_arrival_time(topo_order);
    propagate_required_time(topo_order);

    critical_path_ = RequiredTimePropagation::extract_critical_path(timing_graph_.get());
}

} // namespace sta
