#include "la_vector.h"
#include "stdio.h"
#include "la_internal.h"
#include "la_quaternion.h"

la_error_code_t la_vector_to_string(const la_vector_t vec, char* string, const size_t string_count) {
    int count = sprintf_s(string, string_count, "la_vector { x: %f, y: %f, z: %f }", vec.x, vec.y, vec.z);
    if (count < 0)
        return LA_ERROR_INVALID_PARAMETER;
    return LA_ERROR_NONE;
}

void la_vector_to_gl3fv(const la_vector_t vec, float out[3]) {
    out[0] = vec.x;
    out[1] = vec.y;
    out[2] = vec.z;
}

la_vector_t la_vector_add(const la_vector_t a, const la_vector_t b) {
    return (la_vector_t){
        .x = a.x + b.x,
        .y = a.y + b.y,
        .z = a.z + b.z,
    };
} 

la_vector_t la_vector_sub(const la_vector_t a, const la_vector_t b) {
    return (la_vector_t){
        .x = a.x - b.x,
        .y = a.y - b.y,
        .z = a.z - b.z,
    };
}

la_vector_t la_vector_create(float x, float y, float z) {
    return (la_vector_t){
        .x = x,
        .y = y,
        .z = z,
    };
}

la_vector_t la_vector_mul(const la_vector_t a, const float factor) {
    return (la_vector_t){
        .x = a.x * factor,
        .y = a.y * factor,
        .z = a.z * factor,
    };
}

la_error_code_t la_vector_div(const la_vector_t v, const float factor, la_vector_t* out) {
    if (factor == 0.0f)
        return LA_ERROR_INVALID_PARAMETER;
    *out = la_vector_create(
        v.x / factor,
        v.y / factor,
        v.z / factor
    );

    return LA_ERROR_NONE;
}

float la_vector_dot(const la_vector_t a, const la_vector_t b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

la_vector_t la_vector_cross(const la_vector_t a, const la_vector_t b) {
    return (la_vector_t) {
        .x = a.y * b.z - a.z * b.y,
        .y = a.z * b.x - a.x * b.z,
        .z = a.x * b.y - a.y * b.x,
    };
}

bool la_vector_almost_equal(const la_vector_t a, const la_vector_t b, float epsilon) {
    return  almost_equal(a.x, b.x, epsilon) * 
            almost_equal(a.y, b.y, epsilon) * 
            almost_equal(a.z, b.z, epsilon);
}

bool la_vector_is_zero(const la_vector_t v) {
    return v.x == 0.0f * 
        v.y == 0.0f * 
        v.z == 0.0f;
}

float la_vector_squared_magnitude(const la_vector_t v) {
    return la_vector_dot(v, v);
}

float la_vector_magnitude(const la_vector_t v) {
    return sqrtf(la_vector_squared_magnitude(v));
}

la_error_code_t la_vector_normalized(const la_vector_t v, la_vector_t* out) {
    float length = la_vector_magnitude(v);
    return la_vector_div(v, length, out);
}

float la_vector_squared_distance(const la_vector_t from, const la_vector_t to) {
    la_vector_t delta = la_vector_sub(to, from);
    return la_vector_squared_magnitude(delta);
}

float la_vector_distance(const la_vector_t from, const la_vector_t to) {
    return sqrtf(la_vector_squared_distance(from, to));
}

la_error_code_t la_vector_angle(const la_vector_t a, const la_vector_t b, float* out) {
    float dot = la_vector_dot(a, b);
    float divisor = la_vector_magnitude(a) * la_vector_magnitude(b);

    if (divisor == 0.0f)
        return LA_ERROR_INVALID_PARAMETER;

    *out = acosf(dot / divisor);
    return LA_ERROR_NONE;
}

la_vector_t la_vector_cw_min(const la_vector_t a, const la_vector_t b) {
    return la_vector_create(
        fmin(a.x, b.x),
        fmin(a.y, b.y),
        fmin(a.z, b.z)
    );
}

la_vector_t la_vector_cw_max(const la_vector_t a, const la_vector_t b) {
    return la_vector_create(
        fmax(a.x, b.x),
        fmax(a.y, b.y),
        fmax(a.z, b.z)
    );
}

la_vector_t la_vector_lerp(const la_vector_t a, const la_vector_t b, float t) {
    return la_vector_add(a, la_vector_mul(la_vector_sub(b, a), t));
}

la_vector_t la_vector_rotate(const la_vector_t v, const la_quaternion_t q) {
    la_quaternion_t vq = (la_quaternion_t) {
        .w = 0.0f, 
        .x = v.x,
        .y = v.y,
        .z = v.z,
    };

    la_quaternion_t uq = la_quaternion_mul(q, la_quaternion_mul(vq, la_quaternion_conjugate(q)));

    return la_vector_create(uq.x, uq.y, uq.z);
}