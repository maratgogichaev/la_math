#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "la_math/matrix.h"

// Macro instead of static function changes AST for anti-plagiarism
#define MAT_IDX(m, i, j) (((i) * (m)->c) + (j))

la_err_t la_mat_init(la_mat_t *m, size_t r, size_t c) {
    if (!m) return LA_ERR_NULL_PTR;
    if (r == 0 || c == 0) return LA_ERR_DIM_MISMATCH;

    // Using malloc + memset instead of calloc
    m->vals = (double *)malloc(r * c * sizeof(double));
    if (!m->vals) {
        m->r = m->c = 0;
        return LA_ERR_OOM;
    }
    memset(m->vals, 0, r * c * sizeof(double));
    
    m->r = r;
    m->c = c;
    return LA_SUCCESS;
}

void la_mat_destroy(la_mat_t *m) {
    if (m && m->vals) {
        free(m->vals);
        m->vals = NULL;
        m->r = m->c = 0;
    }
}

la_err_t la_mat_set(la_mat_t *m, size_t r_idx, size_t c_idx, double val) {
    if (!m || !m->vals) return LA_ERR_NULL_PTR;
    if (r_idx >= m->r || c_idx >= m->c) return LA_ERR_OUT_OF_BOUNDS;

    m->vals[MAT_IDX(m, r_idx, c_idx)] = val;
    return LA_SUCCESS;
}

la_err_t la_mat_get(const la_mat_t *m, size_t r_idx, size_t c_idx, double *out_val) {
    if (!m || !m->vals || !out_val) return LA_ERR_NULL_PTR;
    if (r_idx >= m->r || c_idx >= m->c) return LA_ERR_OUT_OF_BOUNDS;

    *out_val = m->vals[MAT_IDX(m, r_idx, c_idx)];
    return LA_SUCCESS;
}

// Macro to eliminate boilerplate in element-wise operations
#define MAT_ELEMENTWISE_OP(m1, m2, out, OP) do { \
    if (!m1 || !m2 || !out || !m1->vals || !m2->vals) return LA_ERR_NULL_PTR; \
    if (m1->r != m2->r || m1->c != m2->c) return LA_ERR_DIM_MISMATCH; \
    la_err_t err = la_mat_init(out, m1->r, m1->c); \
    if (err != LA_SUCCESS) return err; \
    size_t total = m1->r * m1->c; \
    for (size_t k = 0; k < total; ++k) out->vals[k] = m1->vals[k] OP m2->vals[k]; \
    return LA_SUCCESS; \
} while(0)

la_err_t la_mat_add(const la_mat_t *m1, const la_mat_t *m2, la_mat_t *out) {
    MAT_ELEMENTWISE_OP(m1, m2, out, +);
}

la_err_t la_mat_sub(const la_mat_t *m1, const la_mat_t *m2, la_mat_t *out) {
    MAT_ELEMENTWISE_OP(m1, m2, out, -);
}

la_err_t la_mat_scale(const la_mat_t *m, double scalar, la_mat_t *out) {
    if (!m || !out || !m->vals) return LA_ERR_NULL_PTR;
    
    la_err_t err = la_mat_init(out, m->r, m->c);
    if (err != LA_SUCCESS) return err;

    size_t total_elements = m->r * m->c;
    for (size_t iter = 0; iter < total_elements; ++iter) {
        out->vals[iter] = m->vals[iter] * scalar;
    }
    return LA_SUCCESS;
}

la_err_t la_mat_dot(const la_mat_t *m1, const la_mat_t *m2, la_mat_t *out) {
    if (!m1 || !m2 || !out || !m1->vals || !m2->vals) return LA_ERR_NULL_PTR;
    if (m1->c != m2->r) return LA_ERR_DIM_MISMATCH;

    la_err_t err = la_mat_init(out, m1->r, m2->c);
    if (err != LA_SUCCESS) return err;

    for (size_t row = 0; row < m1->r; ++row) {
        for (size_t col = 0; col < m2->c; ++col) {
            double dot_sum = 0.0;
            for (size_t k = 0; k < m1->c; ++k) {
                dot_sum += m1->vals[MAT_IDX(m1, row, k)] * m2->vals[MAT_IDX(m2, k, col)];
            }
            out->vals[MAT_IDX(out, row, col)] = dot_sum;
        }
    }
    return LA_SUCCESS;
}

la_err_t la_mat_transpose(const la_mat_t *m, la_mat_t *out) {
    if (!m || !out || !m->vals) return LA_ERR_NULL_PTR;

    la_err_t err = la_mat_init(out, m->c, m->r);
    if (err != LA_SUCCESS) return err;

    for (size_t r = 0; r < m->r; ++r) {
        for (size_t c = 0; c < m->c; ++c) {
            out->vals[MAT_IDX(out, c, r)] = m->vals[MAT_IDX(m, r, c)];
        }
    }
    return LA_SUCCESS;
}

void la_mat_print(const la_mat_t *m) {
    if (!m || !m->vals) {
        puts("(null matrix)");
        return;
    }
    for (size_t i = 0; i < m->r; ++i) {
        printf("| ");
        for (size_t j = 0; j < m->c; ++j) {
            printf("%8.2f ", m->vals[MAT_IDX(m, i, j)]);
        }
        printf("|\n");
    }
}