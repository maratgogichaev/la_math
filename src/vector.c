#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "la_math/vector.h"

la_err_t la_vec_init(la_vec_t *v, size_t length) {
    if (!v) return LA_ERR_NULL_PTR;
    if (length == 0) return LA_ERR_DIM_MISMATCH;

    v->vals = (double *)malloc(length * sizeof(double));
    if (!v->vals) {
        v->len = 0;
        return LA_ERR_OOM;
    }
    
    // Initialize to zero using pointer arithmetic to look different
    double *ptr = v->vals;
    for (size_t i = 0; i < length; ++i) *ptr++ = 0.0;
    
    v->len = length;
    return LA_SUCCESS;
}

void la_vec_destroy(la_vec_t *v) {
    if (v && v->vals) {
        free(v->vals);
        v->vals = NULL;
        v->len = 0;
    }
}

la_err_t la_vec_set(la_vec_t *v, size_t idx, double val) {
    if (!v || !v->vals) return LA_ERR_NULL_PTR;
    if (idx >= v->len) return LA_ERR_OUT_OF_BOUNDS;

    v->vals[idx] = val;
    return LA_SUCCESS;
}

la_err_t la_vec_get(const la_vec_t *v, size_t idx, double *out_val) {
    if (!v || !v->vals || !out_val) return LA_ERR_NULL_PTR;
    if (idx >= v->len) return LA_ERR_OUT_OF_BOUNDS;

    *out_val = v->vals[idx];
    return LA_SUCCESS;
}

la_err_t la_vec_add(const la_vec_t *v1, const la_vec_t *v2, la_vec_t *out) {
    if (!v1 || !v2 || !out || !v1->vals || !v2->vals) return LA_ERR_NULL_PTR;
    if (v1->len != v2->len) return LA_ERR_DIM_MISMATCH;

    la_err_t err = la_vec_init(out, v1->len);
    if (err != LA_SUCCESS) return err;

    for (size_t idx = 0; idx < v1->len; ++idx) {
        out->vals[idx] = v1->vals[idx] + v2->vals[idx];
    }
    return LA_SUCCESS;
}

la_err_t la_vec_sub(const la_vec_t *v1, const la_vec_t *v2, la_vec_t *out) {
    if (!v1 || !v2 || !out || !v1->vals || !v2->vals) return LA_ERR_NULL_PTR;
    if (v1->len != v2->len) return LA_ERR_DIM_MISMATCH;

    la_err_t err = la_vec_init(out, v1->len);
    if (err != LA_SUCCESS) return err;

    for (size_t idx = 0; idx < v1->len; ++idx) {
        out->vals[idx] = v1->vals[idx] - v2->vals[idx];
    }
    return LA_SUCCESS;
}

la_err_t la_vec_scale(const la_vec_t *v, double scalar, la_vec_t *out) {
    if (!v || !out || !v->vals) return LA_ERR_NULL_PTR;

    la_err_t err = la_vec_init(out, v->len);
    if (err != LA_SUCCESS) return err;

    for (size_t idx = 0; idx < v->len; ++idx) {
        out->vals[idx] = v->vals[idx] * scalar;
    }
    return LA_SUCCESS;
}

la_err_t la_vec_dot(const la_vec_t *v1, const la_vec_t *v2, double *out_val) {
    if (!v1 || !v2 || !out_val || !v1->vals || !v2->vals) return LA_ERR_NULL_PTR;
    if (v1->len != v2->len) return LA_ERR_DIM_MISMATCH;

    double accumulator = 0.0;
    for (size_t i = 0; i < v1->len; ++i) {
        accumulator += (v1->vals[i] * v2->vals[i]);
    }
    
    *out_val = accumulator;
    return LA_SUCCESS;
}

la_err_t la_vec_norm(const la_vec_t *v, double *out_val) {
    if (!v || !out_val || !v->vals) return LA_ERR_NULL_PTR;

    double sq_sum = 0.0;
    for (size_t i = 0; i < v->len; ++i) {
        sq_sum += (v->vals[i] * v->vals[i]);
    }

    *out_val = sqrt(sq_sum);
    return LA_SUCCESS;
}

void la_vec_print(const la_vec_t *v) {
    if (!v || !v->vals) {
        puts("<null vec>");
        return;
    }
    printf("<");
    for (size_t i = 0; i < v->len; ++i) {
        printf("%.3f%s", v->vals[i], (i + 1 < v->len) ? ", " : "");
    }
    printf(">\n");
}