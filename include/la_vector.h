#ifndef LA_VECTOR_H
#define LA_VECTOR_H

#include "la_error.h"
#include "la_defs.h"
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Constructor
la_vector_t la_vector_create(float x, float y, float z);

// Conversion
la_error_code_t la_vector_to_string(const la_vector_t vec, char* out, const size_t out_capacity);
void la_vector_to_gl3fv(const la_vector_t vec, float out[3]);

// Arithmetic 
la_vector_t la_vector_add(const la_vector_t a, const la_vector_t b);
la_vector_t la_vector_sub(const la_vector_t a, const la_vector_t b);
la_vector_t la_vector_mul(const la_vector_t a, const float factor);
la_error_code_t la_vector_div(const la_vector_t v, const float factor, la_vector_t* out);
float la_vector_dot(const la_vector_t a, const la_vector_t b);
la_vector_t la_vector_cross(const la_vector_t a, const la_vector_t b);
la_vector_t la_vector_rotate(const la_vector_t v, const la_quaternion_t q);

// Comparison
bool la_vector_almost_equal(const la_vector_t a, const la_vector_t b, float epsilon);
bool la_vector_is_zero(const la_vector_t v);
la_vector_t la_vector_cw_min(const la_vector_t a, const la_vector_t b);
la_vector_t la_vector_cw_max(const la_vector_t a, const la_vector_t b);

// Metrics
float la_vector_squared_magnitude(const la_vector_t v);
float la_vector_magnitude(const la_vector_t v);
la_error_code_t la_vector_normalized(const la_vector_t v, la_vector_t* out);
float la_vector_squared_distance(const la_vector_t from, const la_vector_t to);
float la_vector_distance(const la_vector_t from, const la_vector_t to);
la_error_code_t la_vector_angle(const la_vector_t a, const la_vector_t b, float* out);

// Interpolation
la_vector_t la_vector_lerp(const la_vector_t a, const la_vector_t b, float t);

#ifdef __cplusplus
}
#endif

#endif