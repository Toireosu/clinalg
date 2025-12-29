#ifndef LA_TRIG_H
#define LA_TRIG_H

#define LA_PI 3.14159265358979323

#ifdef __cplusplus
extern "C" {
#endif

float la_cos(float theta);
float la_sin(float theta);
float la_tan(float theta);

float la_atan(float ratio);

#ifdef __cplusplus
}
#endif

#endif 