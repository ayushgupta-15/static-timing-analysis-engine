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
    src/core/timing_graph.cpp
    src/delay/delay_model.cpp
)

# Library
add_library(sta_lib ${STA_SOURCES})

# Main executable
add_executable(sta_engine src/main.cpp)
target_link_libraries(sta_engine sta_lib)

# Testing
enable_testing()
add_subdirectory(tests)
