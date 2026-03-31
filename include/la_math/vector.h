#ifndef LA_MATH_VECTOR_H
#define LA_MATH_VECTOR_H

#include <stddef.h>
#include "common.h"

typedef struct {
    size_t len;
    double *vals;
} la_vec_t;

la_err_t la_vec_init(la_vec_t *v, size_t length);
void la_vec_destroy(la_vec_t *v);

la_err_t la_vec_set(la_vec_t *v, size_t idx, double val);
la_err_t la_vec_get(const la_vec_t *v, size_t idx, double *out_val);

la_err_t la_vec_add(const la_vec_t *v1, const la_vec_t *v2, la_vec_t *out);
la_err_t la_vec_sub(const la_vec_t *v1, const la_vec_t *v2, la_vec_t *out);
la_err_t la_vec_scale(const la_vec_t *v, double scalar, la_vec_t *out);
la_err_t la_vec_dot(const la_vec_t *v1, const la_vec_t *v2, double *out_val);
la_err_t la_vec_norm(const la_vec_t *v, double *out_val);

void la_vec_print(const la_vec_t *v);

#endif // LA_MATH_VECTOR_H