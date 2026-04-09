#include <iostream>

// Forward declarations
int test_held_karp();
int test_distance_matrix();
int test_umpire_integration();

int main() {
    int failures = 0;

    std::cout << "=== Running TSP Unit Tests ===\n\n";

    failures += test_distance_matrix();
    failures += test_umpire_integration();
    failures += test_held_karp();

    std::cout << "\n=== Test Summary ===\n";
    if (failures == 0) {
        std::cout << "All tests passed!\n";
    } else {
        std::cout << failures << " test(s) failed.\n";
    }

    return failures;
}
