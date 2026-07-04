#pragma once
#include "analysis/timing_analysis.h"
#include <string>

namespace sta {

class ReportWriter {
public:
    static void write_timing_report(const TimingAnalysis& analysis, const std::string& filepath);
    static void write_timing_csv(const TimingAnalysis& analysis, const std::string& filepath);
    static void write_critical_path_csv(const TimingAnalysis& analysis, const std::string& filepath);
    static void write_summary(const TimingAnalysis& analysis, const std::string& filepath);
    static void write_dot_graph(const TimingAnalysis& analysis, const std::string& filepath);
};

} // namespace sta
