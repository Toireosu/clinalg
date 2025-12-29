#include "la_matrix.h"
#include "la_vector.h"
#include "la_trig.h"
#include "la_quaternion.h"
#include <assert.h>

#include <math.h>

#define EPSILON 1e-5f

void test_matrix_identity() {
    la_matrix_t actual = la_matrix_identity();
    la_matrix_t expected = (la_matrix_t) {
        .c = {
            1, 0, 0, 0,
            0, 1, 0, 0,
            0, 0, 1, 0,
            0, 0, 0, 1,
        }
    };

    assert(la_matrix_almost_equal(expected, actual, EPSILON));
}

void test_matrix_translation() {
    la_matrix_t actual = la_matrix_translation(la_vector_create(1.5f, 2.0f, 1.1f));
    la_matrix_t expected = (la_matrix_t) {
        .c = {
            1, 0, 0, 1.5f,
            0, 1, 0, 2.0f,
            0, 0, 1, 1.1f,
            0, 0, 0, 1,
        }
    };

    assert(la_matrix_almost_equal(expected, actual, EPSILON));
}

void test_matrix_scale() {
    la_matrix_t actual = la_matrix_scale(la_vector_create(1.3f, 2.4f, 1.2f));
    la_matrix_t expected = (la_matrix_t) {
        .c = {
            1.3f, 0.0f, 0.0f, 0.0f,
            0.0f, 2.4f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.2f, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f,
        }
    };

    assert(la_matrix_almost_equal(expected, actual, EPSILON));
}

void test_matrix_perspective() {
    float fov = LA_PI / 2;
    float aspect = 640.0f / 480.0f;

    la_matrix_t actual = la_matrix_perspective(fov, aspect, 0.1f, 100.0f);
    la_matrix_t expected = (la_matrix_t) {
        .c = {
            0.75f, 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f,
            0.0f, 0.0f, -1.0020020020020f, -1.0f,
            0.0f, 0.0f,  -0.20020020020f, 0.0f,
        }
    };

    assert(la_matrix_almost_equal(expected, actual, EPSILON));
}

void test_matrix_orthographic() {
    la_matrix_t actual = la_matrix_orthographic(0, 640, 480, 0, 0.1f, 1.0f);
    la_matrix_t expected = (la_matrix_t) {
        .c = {
            0.003125f, 0.0f, 0.0f, 0.0f,
            0.0f, -0.004166666f, 0.0f, 0.0f,
            0.0f, 0.0f, -2.22222222f, 0.0f,
            -1.0f, 1.0f, -1.22222222f, 1.0f,
        }
    };

    assert(la_matrix_almost_equal(expected, actual, EPSILON));
}

void test_matrix_mul() {
    la_matrix_t a = (la_matrix_t) {
        .c = {
            2, 0, 3, 2,
            1, 2, 4, 2,
            6, 4, 2, 1,
            3, 6, 4, 2,
        }
    };

    la_matrix_t b = (la_matrix_t) {
        .c = {
            4, 2, 0, 1,
            4, 2, 1, 3,
            6, 2, 3, 4,
            3, 6, 5, 4,
        }
    };

    la_matrix_t expected = (la_matrix_t) {
        .c = {
            32, 22, 19, 22,
            42, 26, 24, 31,
            55, 30, 15, 30,
            66, 38, 28, 45,
        }
    };

    la_matrix_t actual = la_matrix_mul(a, b);

    assert(la_matrix_almost_equal(expected, actual, EPSILON));
}

void test_matrix_mul_vec() {
    la_matrix_t mat = (la_matrix_t) {
        .c = {
            2, 0, 3, 2,
            1, 2, 4, 2,
            6, 4, 2, 1,
            3, 6, 4, 2,
        }
    };

    la_vector_t v = la_vector_create(1, 0, 4);

    la_vector_t expected = la_vector_create(16, 19, 15);
    la_vector_t actual = la_matrix_mul_vec(mat, v, false);

    assert(la_vector_almost_equal(expected, actual, EPSILON));
}

void test_matrix_mul_vec_direction() {
    la_matrix_t mat = (la_matrix_t) {
        .c = {
            2, 0, 3, 2,
            1, 2, 4, 2,
            6, 4, 2, 1,
            3, 6, 4, 2,
        }
    };

    la_vector_t v = la_vector_create(1, 0, 4);

    la_vector_t expected = la_vector_create(14, 17, 14);
    la_vector_t actual = la_matrix_mul_vec(mat, v, true);

    assert(la_vector_almost_equal(expected, actual, EPSILON));
}

void test_matrix_transpose() {
    la_matrix_t mat = (la_matrix_t) {
        .c = {
            2, 0, 3, 2,
            1, 2, 4, 2,
            6, 4, 2, 1,
            3, 6, 4, 2,
        }
    };

    la_matrix_t expected = (la_matrix_t) {
        .c = {
            2, 1, 6, 3,
            0, 2, 4, 6,
            3, 4, 2, 4,
            2, 2, 1, 2,
        }
    };

    la_matrix_t actual = la_matrix_transpose(mat);
    assert(la_matrix_almost_equal(expected, actual, EPSILON));
}

void test_matrix_determinant() {
    la_matrix_t mat = (la_matrix_t) {
        .c = {
            2, 0, 3, 2,
            1, 2, 4, 2,
            6, 4, 2, 1,
            3, 6, 4, 2,
        }
    };

    float expected = -32;

    assert(fabsf(expected - la_matrix_determinant(mat)) < EPSILON);
}

void test_matrix_to_glMatrix4fv() {
    la_matrix_t mat = (la_matrix_t) {
        .c = {
            2, 0, 3, 2,
            1, 2, 4, 2,
            6, 4, 2, 1,
            3, 6, 4, 2,
        }
    };

    float expected[16] = {
        2, 1, 6, 3,
        0, 2, 4, 6,
        3, 4, 2, 4,
        2, 2, 1, 2,
    };

    float actual[16];

    la_matrix_to_glMatrix4fv(mat, actual);

    for (int i = 0; i < 16; i++) {
        assert(fabsf(actual[i] - expected[i]) < EPSILON);
    }
}

void test_matrix_to_string() {
    la_matrix_t mat = (la_matrix_t) {
        .c = {
            2, 0, 3, 2,
            1, 2, 4, 2,
            6, 4, 2, 1,
            3, 6, 4, 2,
        }
    };

    char buffer[400];
    assert(la_matrix_to_string(mat, buffer, sizeof(buffer)) == LA_ERROR_NONE);
}

void test_matrix_to_string_failure() {
    la_matrix_t mat = (la_matrix_t) {
        .c = {
            2, 0, 3, 2,
            1, 2, 4, 2,
            6, 4, 2, 1,
            3, 6, 4, 2,
        }
    };

    char buffer[3];
    assert(la_matrix_to_string(mat, buffer, sizeof(buffer)) == LA_ERROR_INVALID_PARAMETER);
}

void test_matrix_rotation() {
    const float THETA = LA_PI / 4;
    la_quaternion_t q = la_quaternion_euler(0, 0, THETA);

    la_matrix_t expected = (la_matrix_t) {
        .c = {
            1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, cos(THETA), -sin(THETA), 0.0f,
            0.0f, sin(THETA), cos(THETA), 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f,
        },
    };

    assert(la_matrix_almost_equal(expected, la_matrix_rotation(q), EPSILON));
}

int main() {

    // Constructors
    test_matrix_identity();
    test_matrix_translation();
    test_matrix_scale();
    test_matrix_rotation();
    test_matrix_perspective();
    test_matrix_orthographic();

    // Conversion
    test_matrix_to_glMatrix4fv();
    test_matrix_to_string();
    test_matrix_to_string_failure();

    // Arithmetic
    test_matrix_mul();
    test_matrix_mul_vec();
    test_matrix_mul_vec_direction();
    test_matrix_transpose();
    test_matrix_determinant();
}