#include <stdio.h>
#include "la_math/matrix.h"

#define CHECK_TEST(condition, name) \
    printf("  [%s] %s\n", (condition) ? "PASS" : "FAIL", name)

static void test_mat_addition(void) {
    la_mat_t m1, m2, out;
    la_mat_init(&m1, 2, 2);
    la_mat_init(&m2, 2, 2);

    la_mat_set(&m1, 0, 0, 2); la_mat_set(&m1, 0, 1, 4);
    la_mat_set(&m1, 1, 0, 6); la_mat_set(&m1, 1, 1, 8);

    la_mat_set(&m2, 0, 0, 1); la_mat_set(&m2, 0, 1, 1);
    la_mat_set(&m2, 1, 0, 1); la_mat_set(&m2, 1, 1, 1);

    la_err_t err = la_mat_add(&m1, &m2, &out);
    CHECK_TEST(err == LA_SUCCESS, "Matrix Add: Status");

    double val;
    la_mat_get(&out, 1, 1, &val);
    CHECK_TEST(val == 9.0, "Matrix Add: Computed Value");

    la_mat_destroy(&m1); la_mat_destroy(&m2); la_mat_destroy(&out);
}

static void test_mat_multiply(void) {
    la_mat_t a, b, res;
    la_mat_init(&a, 2, 2);
    la_mat_init(&b, 2, 2);

    // Matrix A
    la_mat_set(&a, 0, 0, 1); la_mat_set(&a, 0, 1, 2);
    la_mat_set(&a, 1, 0, 3); la_mat_set(&a, 1, 1, 4);

    // Matrix B
    la_mat_set(&b, 0, 0, 2); la_mat_set(&b, 0, 1, 0);
    la_mat_set(&b, 1, 0, 1); la_mat_set(&b, 1, 1, 2);

    la_err_t err = la_mat_dot(&a, &b, &res);
    CHECK_TEST(err == LA_SUCCESS, "Matrix Mult: Status");

    double val;
    la_mat_get(&res, 0, 0, &val);
    CHECK_TEST(val == 4.0, "Matrix Mult: Check [0,0]");

    la_mat_destroy(&a); la_mat_destroy(&b); la_mat_destroy(&res);
}

static void test_mat_transpose(void) {
    la_mat_t m, t;
    la_mat_init(&m, 3, 2);

    la_mat_set(&m, 0, 0, 1); la_mat_set(&m, 0, 1, 2);
    la_mat_set(&m, 1, 0, 3); la_mat_set(&m, 1, 1, 4);
    la_mat_set(&m, 2, 0, 5); la_mat_set(&m, 2, 1, 6);

    la_err_t err = la_mat_transpose(&m, &t);
    CHECK_TEST(err == LA_SUCCESS, "Matrix Transpose: Status");

    double val;
    la_mat_get(&t, 1, 2, &val); // should be m[2][1] -> 6
    CHECK_TEST(val == 6.0, "Matrix Transpose: Value Match");

    la_mat_destroy(&m); la_mat_destroy(&t);
}

static void test_mat_scaling(void) {
    la_mat_t a, b;
    la_mat_init(&a, 1, 2);
    la_mat_set(&a, 0, 0, 5); la_mat_set(&a, 0, 1, -2);

    la_mat_scale(&a, 3.0, &b);
    
    double val;
    la_mat_get(&b, 0, 1, &val);
    CHECK_TEST(val == -6.0, "Matrix Scale: Multiplied correctly");

    la_mat_destroy(&a); la_mat_destroy(&b);
}

void run_matrix_tests(void) {
    printf("[*] Running Matrix Tests:\n");
    test_mat_addition();
    test_mat_multiply();
    test_mat_transpose();
    test_mat_scaling();
}