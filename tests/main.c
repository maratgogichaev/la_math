#include <stdio.h>

// Forward declarations of test suites
extern void run_vector_tests(void);
extern void run_matrix_tests(void);

int main(void) {
    printf("--- Starting Linear Algebra Test Suite ---\n\n");
    
    run_vector_tests();
    run_matrix_tests();
    
    printf("\n--- All tests completed! ---\n");
    return 0;
}