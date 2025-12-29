#ifndef LA_DEFS_H
#define LA_DEFS_H

typedef struct la_vector {
    float x;
    float y;
    float z;
} la_vector_t;

#define LA_VECTOR_ZERO ((la_vector_t){0})

// ----------------------------------------------------------------

#define LA_MATRIX_ROW_LENGTH 4
#define LA_MATRIX_COL_LENGTH 4

typedef struct la_matrix {
    float c[LA_MATRIX_ROW_LENGTH * LA_MATRIX_COL_LENGTH];
} la_matrix_t;

#define LA_MATRIX_ZERO ((la_matrix_t) {0})

// ----------------------------------------------------------------

typedef struct la_quaternion {
    float w;
    float x;
    float y;
    float z;
} la_quaternion_t;

// ----------------------------------------------------------------

typedef struct la_fixed32 {
    short integral;
    unsigned short fractional;
} la_fixed32_t;

#endif