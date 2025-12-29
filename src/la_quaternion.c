#include "la_quaternion.h"
#include "la_internal.h"
#include <math.h>

static float la_quaternion_magnitude(const la_quaternion_t q) {
    return sqrtf(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
}

static la_quaternion_t la_quaternion_normalized(const la_quaternion_t q) {
    float magnitude = la_quaternion_magnitude(q);
    if (magnitude == 0.0f)
        return la_quaternion_identity();
    return (la_quaternion_t) {
        .w = q.w / magnitude,
        .x = q.x / magnitude,
        .y = q.y / magnitude,
        .z = q.z / magnitude,
    };
}


la_quaternion_t la_quaternion_identity() {
    return (la_quaternion_t) {
        .w = 1.0f,
        .x = 0.0f,
        .y = 0.0f,
        .z = 0.0f,
    };
}

la_quaternion_t la_quaternion_axis_angle(const la_vector_t axis, float angle) {
    la_vector_t naxis; 
    if (la_vector_normalized(axis, &naxis) == LA_ERROR_INVALID_PARAMETER)
        return la_quaternion_identity();
    
    return la_quaternion_normalized((la_quaternion_t) {
        .w = cosf(angle / 2),
        .x = naxis.x * sinf(angle / 2),
        .y = naxis.y * sinf(angle / 2),
        .z = naxis.z * sinf(angle / 2),
    });
}

la_quaternion_t la_quaternion_euler(float pitch, float yaw, float roll) {
    la_quaternion_t qy = la_quaternion_axis_angle((la_vector_t){0, 1, 0}, pitch);
    la_quaternion_t qz = la_quaternion_axis_angle((la_vector_t){0, 0, 1}, yaw);
    la_quaternion_t qx = la_quaternion_axis_angle((la_vector_t){1, 0, 0}, roll);

    return la_quaternion_mul(qy, la_quaternion_mul(qz, qx));
}

la_quaternion_t la_quaternion_mul(const la_quaternion_t a, const la_quaternion_t b) {
    la_quaternion_t na = la_quaternion_normalized(a);
    la_quaternion_t nb = la_quaternion_normalized(b);

    return la_quaternion_normalized((la_quaternion_t) {
        .w = na.w * nb.w - na.x * nb.x - na.y * nb.y - na.z * nb.z,
        .x = na.w * nb.x + na.x * nb.w + na.y * nb.z - na.z * nb.y,
        .y = na.w * nb.y - na.x * nb.z + na.y * nb.w + na.z * nb.x,
        .z = na.w * nb.z + na.x * nb.y - na.y * nb.x + na.z * nb.w, 
    });
}

bool la_quaternion_almost_equal(const la_quaternion_t a, const la_quaternion_t b, float epsilon) {
    return 
        almost_equal(a.x, b.x, epsilon) &&
        almost_equal(a.y, b.y, epsilon) &&
        almost_equal(a.z, b.z, epsilon) &&
        almost_equal(a.w, b.w, epsilon);
}

float la_quaternion_dot(const la_quaternion_t a, const la_quaternion_t b) {
    return a.w * b.w + a.x * b.x + a.y * b.y + a.z * b.z; 
}

la_quaternion_t la_quaternion_conjugate(const la_quaternion_t q) {
    return la_quaternion_normalized((la_quaternion_t) {
        .w = q.w,
        .x = -q.x,
        .y = -q.y,
        .z = -q.z,
    });
}

la_quaternion_t la_quaternion_negate(const la_quaternion_t q) {
    return (la_quaternion_t) {
        .w = -q.w,
        .x = -q.x,
        .y = -q.y,
        .z = -q.z,
    };
}

static la_quaternion_t la_quaternion_scale(const la_quaternion_t q, float scale) {
    return (la_quaternion_t) {
        .w = q.w * scale,
        .x = q.x * scale,
        .y = q.y * scale,
        .z = q.z * scale,
    };
}

static la_quaternion_t la_quaternion_add(const la_quaternion_t a, const la_quaternion_t b) {
    return (la_quaternion_t) {
        .w = a.w + b.w,
        .x = a.x + b.x,
        .y = a.y + b.y,
        .z = a.z + b.z,
    };
}

la_quaternion_t la_quaternion_slerp(const la_quaternion_t a, const la_quaternion_t b, float t) {
    float cosTheta = la_quaternion_dot(a, b);
    if (cosTheta > 0.9995f) {
        return la_quaternion_normalized(la_quaternion_add(la_quaternion_scale(a, 1- t), la_quaternion_scale(b, t)));    
    }
    
    la_quaternion_t _b = b;
    if (cosTheta < 0.0f) {
        _b = la_quaternion_negate(b);
        cosTheta = -cosTheta;
    } 

    float theta = acosf(cosTheta);

    return la_quaternion_add(
        la_quaternion_scale(a, sinf((1 - t) * theta) / sinf(theta)),
        la_quaternion_scale(_b, sinf(t * theta) / sinf(theta))
    );
}