#include <assert.h>
#include "la_vector.h"
#include "la_quaternion.h"
#include <stdio.h>
#include <math.h>
#include "la_trig.h"

#define EPSILON 1e-5f

void test_vector_to_string() {
    la_vector_t u = la_vector_create(1.0f, 4.0f, 2.0f);
    char buffer[100];
    assert(la_vector_to_string(u, buffer, sizeof(buffer) / sizeof(char)) == LA_ERROR_NONE);
}

void test_vector_to_string_failure() {
    la_vector_t u = la_vector_create(1.0f, 4.0f, 2.0f);
    char buffer[3];
    la_error_code_t code = la_vector_to_string(u, buffer, sizeof(buffer) / sizeof(char));
    assert(code == LA_ERROR_INVALID_PARAMETER);
}

void test_vector_to_gl3fv() {
    la_vector_t v = la_vector_create(1.0f, 4.0f, 2.0f);
    float actual[3]; 
    la_vector_to_gl3fv(v, actual);
    assert(
        fabsf(v.x - actual[0]) < EPSILON &&
        fabsf(v.y - actual[1]) < EPSILON &&
        fabsf(v.z - actual[2]) < EPSILON
    );
}

void test_vector_add() {
    la_vector_t v = la_vector_create(1, 1, 1);
    la_vector_t u = la_vector_create(0.5, 0.2, 3.5);
    la_vector_t expected = la_vector_create(1.5, 1.2, 4.5);

    assert(la_vector_almost_equal(expected, la_vector_add(v, u), EPSILON));
}

void test_vector_sub() {
    la_vector_t v = la_vector_create(1, 1, 1);
    la_vector_t u = la_vector_create(0.5, 0.2, 3.5);
    la_vector_t expected = la_vector_create(0.5, 0.8, -2.5);

    assert(la_vector_almost_equal(expected, la_vector_sub(v, u), EPSILON));
}

void test_vector_mul() {
    la_vector_t v = la_vector_create(4.0f, 2.0f, -3.0f);
    float f = 5.0f;
    la_vector_t expected = la_vector_create(20.0f, 10.0f, -15.0f);

    assert(la_vector_almost_equal(expected, la_vector_mul(v, f), EPSILON));
}

void test_vector_mul_as_div() {
    la_vector_t v = la_vector_create(4.0f, 2.0f, 3.0f);
    float f = 1.0f / 4.0f;
    la_vector_t expected = la_vector_create(1.0f, 0.5f, 0.75f);

    assert(la_vector_almost_equal(expected, la_vector_mul(v, f), EPSILON));
}

void test_vector_div() {
    la_vector_t v = la_vector_create(4.0f, 2.0f, 3.0f);
    float f = -2.0f;
    la_vector_t expected = la_vector_create(-2.0f, -1.0f, -1.5f);

    la_vector_t actual;
    assert(la_vector_div(v, f, &actual) == LA_ERROR_NONE);

    assert(la_vector_almost_equal(expected, actual, EPSILON));
}

void test_vector_div_as_mul() {
    la_vector_t v = la_vector_create(4.0f, 2.0f, 3.0f);
    float f = 1.0f / 2.0f;
    la_vector_t expected = la_vector_create(8.0f, 4.0f, 6.0f);

    assert(la_vector_div(v, f, &v) == LA_ERROR_NONE);

    assert(la_vector_almost_equal(expected, v, EPSILON));
}

void test_vector_div_failure() {
    la_vector_t v = la_vector_create(4.0f, 2.0f, 3.0f);
    float f = 0.0f;

    la_vector_t actual;
    assert(la_vector_div(v, f, &actual) == LA_ERROR_INVALID_PARAMETER);
}

void test_vector_dot() {
    la_vector_t v = la_vector_create(1.0f, 1.0f, 0.0f);
    la_vector_t u = la_vector_create(3.0f, 4.0f, 2.0f);

    float expected = 7.0f;

    assert(fabsf(la_vector_dot(v, u) - expected) < EPSILON);
}

void test_vector_cross() {
    la_vector_t v = la_vector_create(2, 4, 8);
    la_vector_t u = la_vector_create(6, 4, 2);

    la_vector_t expected = la_vector_create(-24, 44, -16);

    assert(la_vector_almost_equal(expected, la_vector_cross(v, u), EPSILON));
}

void test_vector_almost_equal() {
    la_vector_t v = la_vector_create(1.0f, 2.0f, 3.0f);
    la_vector_t u = la_vector_create(1.001f, 2.001f, 3.001f);

    assert(la_vector_almost_equal(u, v, 0.002f));
    assert(!la_vector_almost_equal(u, v, 0.001f));
}

void test_vector_is_zero() {
    assert(la_vector_is_zero(la_vector_create(0.0f, 0.0f, 0.0f)));
}

void test_vector_squared_magnitude() {
    la_vector_t v = la_vector_create(2.0f, 3.0f, 1.5f);
    float expected = 15.25f; 
    assert(fabsf(expected - la_vector_squared_magnitude(v)) < EPSILON);
}

void test_vector_squared_magnitude_no_negative() {
    la_vector_t v = la_vector_create(-2.0f, -3.0f, -1.5f);
    float expected = 15.25f; 
    assert(fabsf(expected - la_vector_squared_magnitude(v)) < EPSILON);
}

void test_vector_magnitude() {
    la_vector_t v = la_vector_create(2.0f, 3.0f, 1.5f);
    float expected = 3.90512483f; 
    assert(fabsf(expected - la_vector_magnitude(v)) < EPSILON);
}

void test_vector_normalized() {
    la_vector_t v = la_vector_create(3.0f, 2.0f, -1.0f);
    la_vector_t expected = la_vector_create(
        0.80178372f,
        0.53452248f,
        -0.2672612f
    );

    la_vector_t actual;
    assert(la_vector_normalized(v, &actual) == LA_ERROR_NONE);

    assert(la_vector_almost_equal(expected, actual, EPSILON));
}

void test_vector_normalized_failure() {
    la_vector_t v = la_vector_create(0.0f, 0.0f, 0.0f);

    la_vector_t out;
    assert(la_vector_normalized(v, &out) == LA_ERROR_INVALID_PARAMETER);
}

void test_vector_squared_distance() {
    la_vector_t v = la_vector_create(1.0f, 1.0f, 1.0f);
    la_vector_t u = la_vector_create(2.0f, 2.0f, 2.0f);

    float expected = 3.0f;
    assert(fabsf(expected - la_vector_squared_distance(v, u)) < EPSILON);
}

void test_vector_distance() {
    la_vector_t v = la_vector_create(1.0f, 1.0f, 1.0f);
    la_vector_t u = la_vector_create(2.0f, 2.0f, 2.0f);

    float expected = 1.732050807f;
    assert(fabsf(expected - la_vector_distance(v, u)) < EPSILON);
}

void test_vector_angle() {
    la_vector_t v = la_vector_create(1.0f, 1.0f, 1.0f);
    la_vector_t u = la_vector_create(1.0f, 1.0f, -1.0f);

    float expected = 1.23095941f;
    float actual;
    assert(la_vector_angle(v, u, &actual) == LA_ERROR_NONE);

    assert(fabsf(expected - actual) < EPSILON);
}

void test_vector_angle_failure() {
    la_vector_t v = la_vector_create(1.0f, 1.0f, 1.0f);
    la_vector_t u = la_vector_create(0.0f, 0.0f, 0.0f);

    float actual;
    assert(la_vector_angle(v, u, &actual) == LA_ERROR_INVALID_PARAMETER);
}

void test_vector_cw_min() {
    la_vector_t v = la_vector_create(1.0f, -1.0f, 0.5f);
    la_vector_t u = la_vector_create(-1.2f, 3.0f, 0.6f);

    la_vector_t expected = la_vector_create(-1.2f, -1.0f, 0.5f);

    la_vector_t actual = la_vector_cw_min(v, u);
    assert(la_vector_almost_equal(expected, actual, EPSILON));
}

void test_vector_cw_max() {
    la_vector_t v = la_vector_create(1.0f, -1.0f, 0.5f);
    la_vector_t u = la_vector_create(-1.2f, 3.0f, 0.6f);

    la_vector_t expected = la_vector_create(1.0f, 3.0f, 0.6f);

    la_vector_t actual = la_vector_cw_max(v, u);
    assert(la_vector_almost_equal(expected, actual, EPSILON));
}

void test_vector_lerp() {
    la_vector_t v = la_vector_create(2, 4, 1);
    la_vector_t u = la_vector_create(3, 5, 1);

    assert(
        la_vector_almost_equal(
            v, 
            la_vector_lerp(v, u, 0.0f),
            EPSILON
        )
    );

    assert(
        la_vector_almost_equal(
            la_vector_create(2.2, 4.2, 1), 
            la_vector_lerp(v, u, 0.2f),
            EPSILON
        )
    );

    assert(
        la_vector_almost_equal(
            la_vector_create(2.5, 4.5, 1), 
            la_vector_lerp(v, u, 0.5f),
            EPSILON
        )
    );

    assert(
        la_vector_almost_equal(
            la_vector_create(2.8000002, 4.8, 1), 
            la_vector_lerp(v, u, 0.8f),
            EPSILON
        )
    );

    assert(
        la_vector_almost_equal(
            u, 
            la_vector_lerp(v, u, 1.0f),
            EPSILON
        )
    );

    assert(
        la_vector_almost_equal(
            la_vector_create(3.2, 5.2, 1), 
            la_vector_lerp(v, u, 1.2f),
            EPSILON
        )
    );
}

void test_vector_rotate() {
    la_vector_t v = la_vector_create(1.0f, 0.0f, 0.0f);
    la_quaternion_t q = la_quaternion_euler(LA_PI / 2.0f, 0.0f, 0.0f);

    la_vector_t expected = la_vector_create(0.0f, 0.0f, -1.0f);

    assert(la_vector_almost_equal(expected, la_vector_rotate(v, q), EPSILON));
}

int main() {
    
    // Conversion
    test_vector_to_string();
    test_vector_to_string_failure();
    test_vector_to_gl3fv();

    // Arithmetic
    test_vector_add();
    test_vector_sub();
    test_vector_mul();
    test_vector_mul_as_div();
    test_vector_div();
    test_vector_div_as_mul();
    test_vector_div_failure();
    test_vector_dot();
    test_vector_cross();
    test_vector_rotate();

    // Comparison
    test_vector_almost_equal();
    test_vector_is_zero();
    test_vector_cw_min();
    test_vector_cw_max();

    // Metrics
    test_vector_squared_magnitude();
    test_vector_squared_magnitude_no_negative();
    test_vector_magnitude();
    test_vector_normalized();
    test_vector_normalized_failure();
    test_vector_squared_distance();
    test_vector_distance();
    test_vector_angle();
    test_vector_angle_failure();

    // Interpolation
    test_vector_lerp();
}