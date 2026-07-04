#pragma once
#include "analysis.h"
#include "core/circuit.h"
#include "core/timing_graph.h"
#include "delay/delay_model.h"
#include <memory>
#include <vector>

namespace sta {

class TimingAnalysis : public Analysis {
public:
    TimingAnalysis(std::unique_ptr<Circuit> circuit, std::unique_ptr<DelayModel> delay_model, double clock_period);

    void run() override;

    const TimingGraph* get_timing_graph() const { return timing_graph_.get(); }
    const std::vector<Node*>& get_critical_path() const { return critical_path_; }
    double get_clock_period() const { return clock_period_; }

protected:
    virtual void propagate_arrival_time(const std::vector<Node*>& topo_order) = 0;
    virtual void propagate_required_time(const std::vector<Node*>& topo_order) = 0;
    
    std::unique_ptr<Circuit> circuit_;
    std::unique_ptr<DelayModel> delay_model_;
    std::unique_ptr<TimingGraph> timing_graph_;
    double clock_period_;
    std::vector<Node*> critical_path_;
};

} // namespace sta
