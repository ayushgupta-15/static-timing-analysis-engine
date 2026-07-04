#pragma once
#include <vector>
#include "core/timing_graph.h"

namespace sta {

class TopoSort {
public:
    static std::vector<Node*> sort(const TimingGraph* tg);
};

} // namespace sta
