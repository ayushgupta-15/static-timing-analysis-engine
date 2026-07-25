#include <gtest/gtest.h>
#include <fstream>
#include "parser/netlist_parser.h"
#include "delay/delay_model.h"
#include "analysis/setup_analysis.h"

using namespace sta;

// A gate type not present in the tech library must fail the whole analysis
// loudly (ERROR_UNKNOWN_GATE_TYPE), not silently default that arc's delay to
// zero and produce a clean-looking report.
TEST(ErrorHandlingTest, UnknownGateTypeFailsLoudly) {
    std::string filename = "test_unknown_gate.txt";
    std::ofstream out(filename);
    out << "INPUT IN\nXOR2 U1 IN IN N1\nOUTPUT N1\n";
    out.close();

    auto circuit = NetlistParser::parse(filename);
    ASSERT_NE(circuit, nullptr);

    auto delay_model = std::make_unique<LookupDelayModel>();
    delay_model->add_gate_delay("INV", 0.05); // deliberately no XOR2 entry

    SetupAnalysis analysis(std::move(circuit), std::move(delay_model), 10.0);
    analysis.run();

    EXPECT_FALSE(analysis.is_valid());
    EXPECT_EQ(analysis.get_status(), TimingAnalysis::Status::ERROR_UNKNOWN_GATE_TYPE);
    EXPECT_NE(analysis.get_error_message().find("XOR2"), std::string::npos);

    std::remove(filename.c_str());
}

// A combinational loop must fail the whole analysis loudly
// (ERROR_COMBINATIONAL_LOOP), not fall through to computing slack from an
// empty critical path and reporting a false "MET".
TEST(ErrorHandlingTest, CombinationalLoopFailsLoudly) {
    std::string filename = "test_loop.txt";
    std::ofstream out(filename);
    out << "INPUT IN\nINV U1 IN N1\nINV U2 N1 N2\nINV U3 N2 N1\nOUTPUT N2\n";
    out.close();

    auto circuit = NetlistParser::parse(filename);
    ASSERT_NE(circuit, nullptr);

    auto delay_model = std::make_unique<LookupDelayModel>();
    delay_model->add_gate_delay("INV", 0.05);

    SetupAnalysis analysis(std::move(circuit), std::move(delay_model), 10.0);
    analysis.run();

    EXPECT_FALSE(analysis.is_valid());
    EXPECT_EQ(analysis.get_status(), TimingAnalysis::Status::ERROR_COMBINATIONAL_LOOP);
    EXPECT_TRUE(analysis.get_critical_path().empty());

    std::remove(filename.c_str());
}
