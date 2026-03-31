#ifndef LA_MATH_COMMON_H
#define LA_MATH_COMMON_H

typedef enum {
    LA_SUCCESS = 0,
    LA_ERR_NULL_PTR = -1,
    LA_ERR_DIM_MISMATCH = -2,
    LA_ERR_OOM = -3,
    LA_ERR_OUT_OF_BOUNDS = -4
} la_err_t;

#endif // LA_MATH_COMMON_H