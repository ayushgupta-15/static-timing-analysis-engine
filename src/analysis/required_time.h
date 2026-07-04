#pragma once
#include <vector>
#include "core/timing_graph.h"

namespace sta {

class RequiredTimePropagation {
public:
    static void propagate(const std::vector<Node*>& topo_order, double clock_period);
    static std::vector<Node*> extract_critical_path(const TimingGraph* tg);
};

} // namespace sta
