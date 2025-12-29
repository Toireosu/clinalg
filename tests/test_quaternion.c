#include "la_quaternion.h"
#include <assert.h>
#include <math.h>

#define EPSILON 1e-5f

void test_quaternion_identity() {
    la_quaternion_t expected = {
        .w = 1.0f,
        .x = 0.0f,
        .y = 0.0f,
        .z = 0.0f,
    };

    assert(la_quaternion_almost_equal(expected, la_quaternion_identity(), EPSILON));
}

void test_quaternion_axis_angle() {
    la_vector_t axis = la_vector_create(0.70014f, 0.70014f, 0.140028f);
    float angle = 2.0f;

    la_quaternion_t expected = (la_quaternion_t) {
        .w = 0.5403023,
        .x = 0.5891475, 
        .y = 0.5891475, 
        .z = 0.1178295, 
    };

    assert(la_quaternion_almost_equal(expected, la_quaternion_axis_angle(axis, angle), EPSILON));
}

void test_quaternion_euler() {
    float pitch = 1.0614157f;
    float yaw = 0.9640661f;
    float roll = 1.0614157f;
    la_quaternion_t expected = (la_quaternion_t) {
        .w = 0.5403023,
        .x = 0.5891475, 
        .y = 0.5891475, 
        .z = 0.1178295, 
    };

    assert(la_quaternion_almost_equal(expected, la_quaternion_euler(pitch, yaw, roll), EPSILON));
}

void test_quaternion_mul() {
    la_quaternion_t q1 = (la_quaternion_t) {
        .w = 0.3,
        .x = 0.2,
        .y = 0.4,
        .z = 0.1,
    };

    la_quaternion_t q2 = (la_quaternion_t) {
        .w = 0.5,
        .x = 0.1,
        .y = 0.3,
        .z = 0.2,
    };

    la_quaternion_t expected = (la_quaternion_t) {
        .w = -0.029235268f,
        .x = 0.52623487f,
        .y = 0.76011693f,
        .z = 0.38005847f,
    };

    assert(la_quaternion_almost_equal(expected, la_quaternion_mul(q1, q2), EPSILON));
}

void test_quaternion_conjugate() {
    la_quaternion_t q = (la_quaternion_t) {
        .w = 0.5403023,
        .x = 0.5891475, 
        .y = 0.5891475, 
        .z = 0.1178295, 
    };

    la_quaternion_t expected = (la_quaternion_t) {
        .w = 0.5403023,
        .x = -0.5891475, 
        .y = -0.5891475, 
        .z = -0.1178295, 
    };

    assert(la_quaternion_almost_equal(expected, la_quaternion_conjugate(q), EPSILON));
}

void test_quaternion_dot() {
    la_quaternion_t q1 = (la_quaternion_t) {
        .w = 0.1,
        .x = 0.2, 
        .y = 0.4, 
        .z = 0.1, 
    };

    la_quaternion_t q2 = (la_quaternion_t) {
        .w = 0.2,
        .x = -0.1, 
        .y = -0.4, 
        .z = -0.5, 
    };

    float expected = -0.21f;
    assert(fabsf(expected - la_quaternion_dot(q1, q2)) < EPSILON);
}

void test_quaternion_negate() {
    la_quaternion_t q = (la_quaternion_t) {
        .w = 0.5403023,
        .x = 0.5891475, 
        .y = 0.5891475, 
        .z = 0.1178295, 
    };

    la_quaternion_t expected = (la_quaternion_t) {
        .w = -0.5403023,
        .x = -0.5891475, 
        .y = -0.5891475, 
        .z = -0.1178295, 
    };

    assert(la_quaternion_almost_equal(expected, la_quaternion_negate(q), EPSILON));
}

void test_quaternion_slerp() {
    la_quaternion_t q1 = (la_quaternion_t) {
        .w = 0.5403023,
        .x = 0.5891475, 
        .y = 0.5891475, 
        .z = 0.1178295, 
    };

    la_quaternion_t q2 = (la_quaternion_t) {
        .w = -0.029235268f,
        .x = 0.52623487f,
        .y = 0.76011693f,
        .z = 0.38005847f,
    };

    assert(la_quaternion_almost_equal(q1, la_quaternion_slerp(q1, q2, 0.0f), EPSILON));

    // t = 0.2
    la_quaternion_t e1 = (la_quaternion_t) {
        .w = 0.43788135f,
        .x = 0.59741133f,
        .y = 0.64767486f,
        .z = 0.17854193f,
    };

    assert(la_quaternion_almost_equal(e1, la_quaternion_slerp(q1, q2, 0.2f), EPSILON));

    // t = 0.5
    la_quaternion_t e2 = (la_quaternion_t) {
        .w = 0.27034628f,
        .x = 0.59001946f,
        .y = 0.71373934f,
        .z = 0.26337478f,
    };

    assert(la_quaternion_almost_equal(e2, la_quaternion_slerp(q1, q2, 0.5f), EPSILON));

    assert(la_quaternion_almost_equal(q2, la_quaternion_slerp(q1, q2, 1.0f), EPSILON));
}

int main() {
    // Constructors
    test_quaternion_identity();
    test_quaternion_mul();
    test_quaternion_axis_angle();
    test_quaternion_euler();
    test_quaternion_conjugate();
    test_quaternion_dot();
    test_quaternion_negate();
    test_quaternion_slerp();
}