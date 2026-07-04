#include <gtest/gtest.h>
#include "analysis/topo_sort.h"
#include "analysis/arrival_time.h"

using namespace sta;

TEST(ArrivalTimeTest, ReconvergentPaths) {
    TimingGraph tg;
    Node* in = tg.create_node("IN", Node::Type::PORT);
    Node* a = tg.create_node("A", Node::Type::PIN);
    Node* b = tg.create_node("B", Node::Type::PIN);
    Node* out = tg.create_node("OUT", Node::Type::PORT);
    
    in->set_arrival_time(0.0);
    
    tg.create_edge(in, a, 1.0);
    tg.create_edge(a, out, 2.0);
    
    tg.create_edge(in, b, 2.0);
    tg.create_edge(b, out, 3.0);
    
    auto order = TopoSort::sort(&tg);
    ArrivalTimePropagation::propagate(order);
    
    EXPECT_DOUBLE_EQ(out->get_arrival_time(), 5.0);
}
