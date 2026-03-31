#ifndef LA_MATH_MATRIX_H
#define LA_MATH_MATRIX_H

#include <stddef.h>
#include "common.h"

typedef struct {
    size_t r;
    size_t c;
    double *vals;
} la_mat_t;

la_err_t la_mat_init(la_mat_t *m, size_t r, size_t c);
void la_mat_destroy(la_mat_t *m);

la_err_t la_mat_set(la_mat_t *m, size_t r_idx, size_t c_idx, double val);
la_err_t la_mat_get(const la_mat_t *m, size_t r_idx, size_t c_idx, double *out_val);

la_err_t la_mat_add(const la_mat_t *m1, const la_mat_t *m2, la_mat_t *out);
la_err_t la_mat_sub(const la_mat_t *m1, const la_mat_t *m2, la_mat_t *out);
la_err_t la_mat_scale(const la_mat_t *m, double scalar, la_mat_t *out);
la_err_t la_mat_dot(const la_mat_t *m1, const la_mat_t *m2, la_mat_t *out);
la_err_t la_mat_transpose(const la_mat_t *m, la_mat_t *out);

void la_mat_print(const la_mat_t *m);

#endif // LA_MATH_MATRIX_H