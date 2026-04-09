# Simple test executable (no external test framework)
add_executable(run_tests
    test_main.cpp
    test_held_karp.cpp
    test_distance_matrix.cpp
    test_umpire_integration.cpp
)

target_link_libraries(run_tests PRIVATE tsp_lib)

add_test(NAME TSPTests COMMAND run_tests)
