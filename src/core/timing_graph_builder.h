#pragma once
#include <memory>
#include "core/circuit.h"
#include "core/timing_graph.h"
#include "delay/delay_model.h"

namespace sta {

class TimingGraphBuilder {
public:
    static std::unique_ptr<TimingGraph> build(const Circuit* circuit, const DelayModel* delay_model);
};

} // namespace sta
