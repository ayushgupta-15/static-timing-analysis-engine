#pragma once
#include "analysis.h"
#include "core/circuit.h"
#include "core/timing_graph.h"
#include "delay/delay_model.h"
#include <memory>
#include <string>
#include <vector>

namespace sta {

class TimingAnalysis : public Analysis {
public:
    // OK: analysis completed and every field below is meaningful.
    // Anything else: the run failed before AT/RT/slack were computed - the
    // timing graph may be partially built (or not built at all), and
    // critical_path_ is empty. Callers (main.cpp, ReportWriter) must check
    // get_status() before trusting any other getter's output.
    enum class Status {
        OK,
        ERROR_UNKNOWN_GATE_TYPE,
        ERROR_COMBINATIONAL_LOOP
    };

    TimingAnalysis(std::unique_ptr<Circuit> circuit, std::unique_ptr<DelayModel> delay_model, double clock_period);

    void run() override;

    bool is_valid() const { return status_ == Status::OK; }
    Status get_status() const { return status_; }
    const std::string& get_error_message() const { return error_message_; }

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
    Status status_ = Status::OK;
    std::string error_message_;
};

} // namespace sta
