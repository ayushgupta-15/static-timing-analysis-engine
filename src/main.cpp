#include <iostream>
#include <string>
#include "parser/techlib_parser.h"
#include "parser/netlist_parser.h"
#include "analysis/setup_analysis.h"
#include "output/report_writer.h"

int main(int argc, char** argv) {
    if (argc < 4) {
        std::cerr << "Usage: sta_engine <netlist_file> <techlib_file> <clock_period>\n";
        return 1;
    }

    std::string netlist_file = argv[1];
    std::string techlib_file = argv[2];
    double clock_period = std::stod(argv[3]);

    std::cout << "Starting Static Timing Analysis...\n";

    auto delay_model = sta::TechLibParser::parse(techlib_file);
    if (!delay_model) {
        std::cerr << "Failed to parse techlib.\n";
        return 1;
    }

    auto circuit = sta::NetlistParser::parse(netlist_file);
    if (!circuit || circuit->get_gates().empty()) {
        std::cerr << "Failed to parse netlist or netlist is empty.\n";
        return 1;
    }

    sta::SetupAnalysis analysis(std::move(circuit), std::move(delay_model), clock_period);
    analysis.run();

    sta::ReportWriter::write_timing_report(analysis, "timing_report.txt");
    sta::ReportWriter::write_timing_csv(analysis, "timing.csv");
    sta::ReportWriter::write_critical_path_csv(analysis, "critical_path.csv");
    sta::ReportWriter::write_summary(analysis, "summary.txt");
    sta::ReportWriter::write_dot_graph(analysis, "graph.dot");

    if (!analysis.is_valid()) {
        std::cerr << "Error: " << analysis.get_error_message() << "\n";
        std::cerr << "Analysis failed. Reports reflect the error, not a valid timing result.\n";
        return 1;
    }

    std::cout << "Analysis complete. Reports generated.\n";
    return 0;
}
