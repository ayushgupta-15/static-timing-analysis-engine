#include <gtest/gtest.h>
#include "analysis/topo_sort.h"

using namespace sta;

TEST(TopoSortTest, SimpleDAG) {
    TimingGraph tg;
    Node* a = tg.create_node("A", Node::Type::PORT);
    Node* b = tg.create_node("B", Node::Type::PIN);
    Node* c = tg.create_node("C", Node::Type::PORT);
    
    tg.create_edge(a, b);
    tg.create_edge(b, c);
    
    auto order = TopoSort::sort(&tg);
    ASSERT_EQ(order.size(), 3);
    EXPECT_EQ(order[0], a);
    EXPECT_EQ(order[1], b);
    EXPECT_EQ(order[2], c);
}

TEST(TopoSortTest, CycleDetected) {
    TimingGraph tg;
    Node* a = tg.create_node("A", Node::Type::PIN);
    Node* b = tg.create_node("B", Node::Type::PIN);
    
    tg.create_edge(a, b);
    tg.create_edge(b, a); // cycle
    
    auto order = TopoSort::sort(&tg);
    EXPECT_TRUE(order.empty());
}
