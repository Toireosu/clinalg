#ifndef LA_ENUM_H
#define LA_ENUM_H

typedef enum {
    LA_ERROR_NONE,
    LA_ERROR_INVALID_PARAMETER,
    LA_ERROR_COUNT,
} la_error_code_t;

#ifdef __cplusplus
extern "C" {
#endif

const char* la_error_as_string(la_error_code_t code);

#ifdef __cplusplus
}
#endif


#endif