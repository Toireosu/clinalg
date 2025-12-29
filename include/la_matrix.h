#ifndef LA_MATRIX_H
#define LA_MATRIX_H

#include "la_error.h"
#include <stdbool.h>
#include <stddef.h>
#include "la_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

// Constructors
la_matrix_t la_matrix_identity();
la_matrix_t la_matrix_translation(const la_vector_t vec);

la_matrix_t la_matrix_rotation(const la_quaternion_t q);

la_matrix_t la_matrix_scale(const la_vector_t scale);
la_matrix_t la_matrix_perspective(
    float fov, 
    float aspect, 
    float near, 
    float far
);
la_matrix_t la_matrix_orthographic(
    float left, 
    float right, 
    float bottom, 
    float top, 
    float near, 
    float far
);

// Comparison
bool la_matrix_almost_equal(const la_matrix_t a, const la_matrix_t b, float epsilon);

// Conversion
la_error_code_t la_matrix_to_string(const la_matrix_t mat, char *out, const size_t out_capacity);
void la_matrix_to_glMatrix4fv(const la_matrix_t mat, float out[LA_MATRIX_ROW_LENGTH * LA_MATRIX_COL_LENGTH]);

// Arithmetic 
la_matrix_t la_matrix_mul(const la_matrix_t a, const la_matrix_t b);
la_vector_t la_matrix_mul_vec(const la_matrix_t mat, const la_vector_t v, bool is_direction);
la_matrix_t la_matrix_transpose(const la_matrix_t mat);
float la_matrix_determinant(const la_matrix_t mat);

#ifdef __cplusplus
}
#endif

#endif