#include <gtest/gtest.h>
#include "parser/netlist_parser.h"
#include <fstream>

using namespace sta;

TEST(NetlistParserTest, ParseValidNetlist) {
    std::string filename = "test_netlist.txt";
    std::ofstream out(filename);
    out << "INPUT A\n";
    out << "INPUT B\n";
    out << "INV U1 A N1\n";
    out << "NAND2 U2 N1 B OUT\n";
    out << "OUTPUT OUT\n";
    out.close();

    auto circuit = NetlistParser::parse(filename);
    ASSERT_NE(circuit, nullptr);

    EXPECT_EQ(circuit->get_primary_inputs().size(), 2);
    EXPECT_EQ(circuit->get_primary_outputs().size(), 1);
    EXPECT_EQ(circuit->get_gates().size(), 2);

    auto inv = circuit->get_gates()[0].get();
    EXPECT_EQ(inv->get_type(), "INV");
    EXPECT_EQ(inv->get_pins().size(), 2);

    auto nand = circuit->get_gates()[1].get();
    EXPECT_EQ(nand->get_type(), "NAND2");
    EXPECT_EQ(nand->get_pins().size(), 3);
    
    std::remove(filename.c_str());
}
