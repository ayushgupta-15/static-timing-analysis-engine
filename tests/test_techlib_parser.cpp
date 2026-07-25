#include <gtest/gtest.h>
#include "parser/techlib_parser.h"
#include <fstream>

using namespace sta;

TEST(TechLibParserTest, ParseValidJSON) {
    // Create a temporary JSON file
    std::string filename = "test_techlib.json";
    std::ofstream out(filename);
    out << R"({
        "INV": { "delay": 0.05 },
        "NAND2": { "delay": 0.12 }
    })";
    out.close();

    auto model = TechLibParser::parse(filename);
    ASSERT_NE(model, nullptr);

    EXPECT_DOUBLE_EQ(model->get_delay("INV", "", ""), 0.05);
    EXPECT_DOUBLE_EQ(model->get_delay("NAND2", "", ""), 0.12);
    EXPECT_THROW(model->get_delay("NOR2", "", ""), std::runtime_error); // Not found - must fail loudly, not silently return 0

    // Cleanup
    std::remove(filename.c_str());
}
