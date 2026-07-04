cmake_minimum_required(VERSION 3.14)
project(StaticTimingAnalysisEngine CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Compile options
add_compile_options(-Wall -Wextra -Wpedantic -Werror)

# Include directories
include_directories(src)

# Source files
set(STA_SOURCES
    src/core/node.cpp
    src/core/edge.cpp
    src/core/pin.cpp
    src/core/gate.cpp
    src/core/circuit.cpp
    src/core/timing_graph.cpp
    src/core/timing_graph_builder.cpp
    src/delay/delay_model.cpp
    src/parser/techlib_parser.cpp
    src/parser/netlist_parser.cpp
    src/analysis/topo_sort.cpp
    src/analysis/arrival_time.cpp
    src/analysis/required_time.cpp
    src/analysis/timing_analysis.cpp
    src/analysis/setup_analysis.cpp
    src/output/report_writer.cpp
)

include(FetchContent)
FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz)
FetchContent_MakeAvailable(json)

# Library
add_library(sta_lib ${STA_SOURCES})
target_link_libraries(sta_lib PUBLIC nlohmann_json::nlohmann_json)

# Main executable
add_executable(sta_engine src/main.cpp)
target_link_libraries(sta_engine sta_lib)

# Testing
enable_testing()
add_subdirectory(tests)
