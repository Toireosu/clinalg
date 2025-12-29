#ifndef HELPERS_H
#define HELPERS_H

#include <stdbool.h>
#include <math.h>
#include <assert.h>

static inline bool almost_equal(float x, float y, float epsilon) {
    assert(epsilon >= 0.0f);
    return fabsf(x - y) < epsilon;
}

#endif