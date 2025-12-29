
#include <math.h>
#include "la_trig.h"
#include <stdlib.h>
#include <assert.h>

#define RAND_SEED 528465191
#define TEST_ITERATIONS 100
#define EPSILON 1e-2f

#define qassert(expected, actual) \
    assert(fabsf(expected - actual) < EPSILON); \

void test_cos() {
    srand(RAND_SEED);

    for (int i = 0; i < TEST_ITERATIONS; i++) {
        float theta = 2 * LA_PI * (rand() / (float)RAND_MAX);
        qassert(cosf(theta), la_cos(theta));
    }
}

void test_cos_negative() {
    srand(RAND_SEED);

    for (int i = 0; i < TEST_ITERATIONS; i++) {
        float theta = -2 * LA_PI * (rand() / (float)RAND_MAX);
        qassert(cosf(theta), la_cos(theta));
    }
}

void test_sin_negative() {
        srand(RAND_SEED);

    for (int i = 0; i < TEST_ITERATIONS; i++) {
        float theta = -2 * LA_PI * (rand() / (float)RAND_MAX);
        qassert(sinf(theta), la_sin(theta));
    }
}

void test_sin() {
    srand(RAND_SEED);

    for (int i = 0; i < TEST_ITERATIONS; i++) {
        float theta = 2 * LA_PI * (rand() / (float)RAND_MAX);
        qassert(sinf(theta), la_sin(theta));
    }
}

void test_tan() {
    srand(RAND_SEED);

    for (int i = 0; i < TEST_ITERATIONS; i++) {
        float theta = 2 * LA_PI * (rand() / (float)RAND_MAX);
        qassert(tanf(theta), la_tan(theta));
    }
}

void test_atan() {
    srand(RAND_SEED);

    for (int i = 0; i < TEST_ITERATIONS; i++) {
        float x = 0.25f * rand() / (float)RAND_MAX;

        qassert(atanf(x), la_atan(x));
    }
}

int main() {
    test_cos();
    test_cos_negative();
    test_sin();
    test_sin_negative();
    test_tan();
    test_atan();
}