#include "la_trig.h"
#include "la_trig_internal.h"

static inline float la_inf () {
    union { unsigned int u; float f; } v;
    v.u = 0x7F800000u;
    return v.f;
}

static inline float la_abs(float x) {
    return x < 0.0f ? -x : x;
}

static inline float la_floor(float x) {
    return x < 0.0f ? (int)(x - 1) : (int)(x); 
}

static inline float linear_interpolation(float table[LA_TRIG_PRECISION], float x /* [0, 1) */) {
    int i0 = x * LA_TRIG_PRECISION;
    int i1 = (i0 + 1) % LA_TRIG_PRECISION;

    float t = x * LA_TRIG_PRECISION - i0;

    return table[i0] * (1.0f - t) + table[i1] * t;
}

float la_cos(float theta) {
    float x = theta / (2 * LA_PI);
    x -= la_floor(x);

    return linear_interpolation(cos_table, x);
}

float la_sin(float theta) {
    float x = theta / (2 * LA_PI);
    x -= la_floor(x);

    return linear_interpolation(sin_table, x);
}

float la_tan(float theta) {

    float s = la_sin(theta);
    float c = la_cos(theta);

    if (la_abs(c) < 1e-4f)
        return s < 0.0f ? -la_inf() : la_inf();

    return s / c;
}

float la_atan(float x) {
    return x / (1.0f + 0.28f * x * x);
}