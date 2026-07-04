#pragma once
#include <vector>
#include "core/timing_graph.h"

namespace sta {

class ArrivalTimePropagation {
public:
    static void propagate(const std::vector<Node*>& topo_order);
};

} // namespace sta
