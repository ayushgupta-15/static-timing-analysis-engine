include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(
  sta_engine_tests
  test_placeholder.cpp
  test_techlib_parser.cpp
  test_netlist_parser.cpp
  test_timing_graph_builder.cpp
  test_topo_sort.cpp
  test_arrival_time.cpp
  test_required_time.cpp
  test_error_handling.cpp
)

target_link_libraries(
  sta_engine_tests
  sta_lib
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(sta_engine_tests)
