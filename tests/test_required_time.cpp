#include <gtest/gtest.h>
#include "analysis/topo_sort.h"
#include "analysis/arrival_time.h"
#include "analysis/required_time.h"

using namespace sta;

TEST(RequiredTimeTest, SlackAndCriticalPath) {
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
    RequiredTimePropagation::propagate(order, 6.0); // Clock period 6.0
    
    EXPECT_DOUBLE_EQ(out->get_required_time(), 6.0);
    EXPECT_DOUBLE_EQ(out->get_arrival_time(), 5.0);
    EXPECT_DOUBLE_EQ(out->get_slack(), 1.0);
    
    EXPECT_DOUBLE_EQ(b->get_required_time(), 3.0);
    EXPECT_DOUBLE_EQ(b->get_slack(), 1.0);
    
    EXPECT_DOUBLE_EQ(a->get_required_time(), 4.0);
    EXPECT_DOUBLE_EQ(a->get_slack(), 3.0);
    
    auto path = RequiredTimePropagation::extract_critical_path(&tg);
    ASSERT_EQ(path.size(), 3);
    EXPECT_EQ(path[0], in);
    EXPECT_EQ(path[1], b);
    EXPECT_EQ(path[2], out);
}
