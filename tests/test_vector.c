#include <stdio.h>
#include <math.h>
#include "la_math/vector.h"

#define CHECK_TEST(condition, name) \
    printf("  [%s] %s\n", (condition) ? "PASS" : "FAIL", name)

static void test_addition(void) {
    la_vec_t a, b, res;
    la_vec_init(&a, 3);
    la_vec_init(&b, 3);

    la_vec_set(&a, 0, 2); la_vec_set(&a, 1, 4); la_vec_set(&a, 2, 6);
    la_vec_set(&b, 0, 1); la_vec_set(&b, 1, 3); la_vec_set(&b, 2, 5);

    la_err_t err = la_vec_add(&a, &b, &res);
    CHECK_TEST(err == LA_SUCCESS, "Vector Addition: Status");

    double v0, v1, v2;
    la_vec_get(&res, 0, &v0);
    la_vec_get(&res, 1, &v1);
    la_vec_get(&res, 2, &v2);

    CHECK_TEST(v0 == 3 && v1 == 7 && v2 == 11, "Vector Addition: Values");

    la_vec_destroy(&a); la_vec_destroy(&b); la_vec_destroy(&res);
}

static void test_dot_product(void) {
    la_vec_t a, b;
    la_vec_init(&a, 2);
    la_vec_init(&b, 2);

    la_vec_set(&a, 0, 10); la_vec_set(&a, 1, 20);
    la_vec_set(&b, 0, 2);  la_vec_set(&b, 1, 3);

    double val = 0;
    la_err_t err = la_vec_dot(&a, &b, &val);

    CHECK_TEST(err == LA_SUCCESS, "Vector Dot Product: Status");
    CHECK_TEST(val == 80.0, "Vector Dot Product: Result");

    la_vec_destroy(&a); la_vec_destroy(&b);
}

static void test_normalization(void) {
    la_vec_t v;
    la_vec_init(&v, 2);
    la_vec_set(&v, 0, 6); la_vec_set(&v, 1, 8);

    double magnitude = 0;
    la_vec_norm(&v, &magnitude);

    CHECK_TEST(fabs(magnitude - 10.0) < 1e-7, "Vector Norm: Value check");
    la_vec_destroy(&v);
}

static void test_dim_errors(void) {
    la_vec_t a, b, c;
    la_vec_init(&a, 5);
    la_vec_init(&b, 4);

    la_err_t err = la_vec_add(&a, &b, &c);
    CHECK_TEST(err == LA_ERR_DIM_MISMATCH, "Vector Errors: Dimension mismatch handled");

    la_vec_destroy(&a); la_vec_destroy(&b);
}

void run_vector_tests(void) {
    printf("[*] Running Vector Tests:\n");
    test_addition();
    test_dot_product();
    test_normalization();
    test_dim_errors();
}