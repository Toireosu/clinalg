#ifndef LA_QUATERNION_H
#define LA_QUATERNION_H

#include "la_vector.h"
#include "la_error.h"
#include "la_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

// Conversion
la_error_code_t la_quaternion_to_string(const la_quaternion_t q, char *out, const size_t out_capacity);

// Constructors
la_quaternion_t la_quaternion_identity();
la_quaternion_t la_quaternion_axis_angle(const la_vector_t axis, float rotation);
la_quaternion_t la_quaternion_euler(float pitch, float yaw, float roll);

// Arithmetic
la_quaternion_t la_quaternion_mul(const la_quaternion_t a, const la_quaternion_t b);
la_quaternion_t la_quaternion_negate(const la_quaternion_t q);

// Properties
float la_quaternion_dot(const la_quaternion_t a, const la_quaternion_t b);

// Operations
la_quaternion_t la_quaternion_conjugate(const la_quaternion_t q);
la_quaternion_t la_quaternion_slerp(const la_quaternion_t a, const la_quaternion_t b, float t);

bool la_quaternion_almost_equal(const la_quaternion_t a, const la_quaternion_t b, float epsilon);

#ifdef __cplusplus
}
#endif


#endif 