#include "report_writer.h"
#include <fstream>
#include <iomanip>
#include <iostream>

namespace sta {

void ReportWriter::write_timing_report(const TimingAnalysis& analysis, const std::string& filepath) {
    std::ofstream out(filepath);
    if (!out.is_open()) return;

    out << "====================================\n";
    out << "Timing Report\n";
    out << "====================================\n\n";

    if (!analysis.is_valid()) {
        out << "ANALYSIS FAILED - no valid timing result.\n";
        out << "Reason: " << analysis.get_error_message() << "\n";
        out.close();
        return;
    }

    const auto& path = analysis.get_critical_path();
    double worst_slack = path.empty() ? 0.0 : path.back()->get_slack();
    double crit_delay = path.empty() ? 0.0 : path.back()->get_arrival_time();

    out << "Clock Period          : " << std::fixed << std::setprecision(3) << analysis.get_clock_period() << " ns\n";
    out << "Worst Slack           : " << std::fixed << std::setprecision(3) << worst_slack << " ns\n";
    out << "Critical Path Delay   : " << std::fixed << std::setprecision(3) << crit_delay << " ns\n\n";

    out << "------------------------------------\n";
    out << "Critical Path\n";
    out << "------------------------------------\n";
    
    for (size_t i = 0; i < path.size(); ++i) {
        out << path[i]->get_name();
        if (i < path.size() - 1) {
            out << "\n  |\n  V\n";
        }
    }
    out << "\n\n";

    out << "------------------------------------\n";
    out << "Slack Summary\n";
    out << "------------------------------------\n";
    out << std::left << std::setw(20) << "Node" 
        << std::setw(10) << "AT" 
        << std::setw(10) << "RT" 
        << std::setw(10) << "Slack" << "\n";
    out << "--------------------------------------------------\n";

    for (const auto& node_ptr : analysis.get_timing_graph()->get_nodes()) {
        Node* node = node_ptr.get();
        out << std::left << std::setw(20) << node->get_name()
            << std::fixed << std::setprecision(3)
            << std::setw(10) << node->get_arrival_time()
            << std::setw(10) << node->get_required_time()
            << std::setw(10) << node->get_slack() << "\n";
    }

    out.close();
}

void ReportWriter::write_timing_csv(const TimingAnalysis& analysis, const std::string& filepath) {
    std::ofstream out(filepath);
    if (!out.is_open()) return;

    out << "Node,AT,RT,Slack\n";
    if (!analysis.is_valid()) {
        out << "# ANALYSIS FAILED: " << analysis.get_error_message() << "\n";
        out.close();
        return;
    }
    for (const auto& node_ptr : analysis.get_timing_graph()->get_nodes()) {
        Node* node = node_ptr.get();
        out << node->get_name() << ","
            << std::fixed << std::setprecision(3)
            << node->get_arrival_time() << ","
            << node->get_required_time() << ","
            << node->get_slack() << "\n";
    }
    out.close();
}

void ReportWriter::write_critical_path_csv(const TimingAnalysis& analysis, const std::string& filepath) {
    std::ofstream out(filepath);
    if (!out.is_open()) return;

    out << "Node,AT,RT,Slack\n";
    if (!analysis.is_valid()) {
        out << "# ANALYSIS FAILED: " << analysis.get_error_message() << "\n";
        out.close();
        return;
    }
    for (Node* node : analysis.get_critical_path()) {
        out << node->get_name() << ","
            << std::fixed << std::setprecision(3)
            << node->get_arrival_time() << ","
            << node->get_required_time() << ","
            << node->get_slack() << "\n";
    }
    out.close();
}

void ReportWriter::write_summary(const TimingAnalysis& analysis, const std::string& filepath) {
    std::ofstream out(filepath);
    if (!out.is_open()) return;

    out << "STA Summary\n";

    if (!analysis.is_valid()) {
        out << "Status: ERROR\n";
        out << "Reason: " << analysis.get_error_message() << "\n";
        out.close();
        return;
    }

    const auto& path = analysis.get_critical_path();
    double worst_slack = path.empty() ? 0.0 : path.back()->get_slack();

    out << "Worst Slack: " << std::fixed << std::setprecision(3) << worst_slack << " ns\n";
    if (worst_slack >= 0) {
        out << "Status: MET\n";
    } else {
        out << "Status: VIOLATED\n";
    }
    out.close();
}

void ReportWriter::write_dot_graph(const TimingAnalysis& analysis, const std::string& filepath) {
    std::ofstream out(filepath);
    if (!out.is_open()) return;

    out << "digraph TimingGraph {\n";
    out << "  rankdir=LR;\n";

    if (!analysis.is_valid()) {
        // No AT/RT to annotate with - analysis didn't get that far. Still
        // emit the raw graph structure (if one was built) since that's
        // genuinely useful for visually spotting e.g. a combinational loop.
        out << "  label=\"ANALYSIS FAILED: " << analysis.get_error_message() << "\";\n";
        const TimingGraph* tg = analysis.get_timing_graph();
        if (tg) {
            for (const auto& node_ptr : tg->get_nodes()) {
                out << "  \"" << node_ptr->get_name() << "\";\n";
            }
            for (const auto& edge_ptr : tg->get_edges()) {
                out << "  \"" << edge_ptr->get_from()->get_name() << "\" -> \"" << edge_ptr->get_to()->get_name() << "\";\n";
            }
        }
        out << "}\n";
        out.close();
        return;
    }

    for (const auto& node_ptr : analysis.get_timing_graph()->get_nodes()) {
        Node* node = node_ptr.get();
        std::string name = node->get_name();
        out << "  \"" << name << "\" [label=\"" << name << "\\nAT: " << std::fixed << std::setprecision(2) << node->get_arrival_time() << "\\nRT: " << node->get_required_time() << "\"];\n";
    }
    
    for (const auto& edge_ptr : analysis.get_timing_graph()->get_edges()) {
        Edge* edge = edge_ptr.get();
        std::string from = edge->get_from()->get_name();
        std::string to = edge->get_to()->get_name();
        
        bool is_critical = false;
        const auto& path = analysis.get_critical_path();
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            if (path[i] == edge->get_from() && path[i+1] == edge->get_to()) {
                is_critical = true;
                break;
            }
        }
        
        if (is_critical) {
            out << "  \"" << from << "\" -> \"" << to << "\" [color=\"red\", penwidth=2.0];\n";
        } else {
            out << "  \"" << from << "\" -> \"" << to << "\";\n";
        }
    }
    
    out << "}\n";
    out.close();
}

} // namespace sta
