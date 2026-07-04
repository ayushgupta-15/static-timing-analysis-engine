#include <gtest/gtest.h>
#include "core/timing_graph_builder.h"
#include "parser/netlist_parser.h"
#include <fstream>

using namespace sta;

TEST(TimingGraphBuilderTest, BuildSimpleChain) {
    std::string filename = "test_build_netlist.txt";
    std::ofstream out(filename);
    out << "INPUT A\nINV U1 A N1\nINV U2 N1 OUT\nOUTPUT OUT\n";
    out.close();

    auto circuit = NetlistParser::parse(filename);
    FixedDelayModel delay_model(0.1);
    
    auto tg = TimingGraphBuilder::build(circuit.get(), &delay_model);
    ASSERT_NE(tg, nullptr);
    
    // Nodes: A(port), U1:A, U1:Y, U2:A, U2:Y, OUT(port) = 6 nodes
    EXPECT_EQ(tg->get_nodes().size(), 6);
    
    // Edges: A->U1:A, U1:A->U1:Y, U1:Y->U2:A, U2:A->U2:Y, U2:Y->OUT = 5 edges
    EXPECT_EQ(tg->get_edges().size(), 5);

    std::remove(filename.c_str());
}
