#include "la_error.h"

static const char* LA_ERROR_STRINGS[LA_ERROR_COUNT] = {
    "None",
    "Invalid parameter",
};

const char* la_error_as_string(la_error_code_t code) {
    return LA_ERROR_STRINGS[code];
}