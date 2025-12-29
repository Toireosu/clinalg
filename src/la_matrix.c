#include "la_matrix.h"
#include "la_internal.h"
#include <stdio.h>
#include "la_vector.h"

la_matrix_t la_matrix_identity() {
    return (la_matrix_t) {
        .c = {
            1, 0, 0, 0,
            0, 1, 0, 0,
            0, 0, 1, 0,
            0, 0, 0, 1,
        }
    };
}

bool la_matrix_almost_equal(const la_matrix_t a, const la_matrix_t b, float epsilon) {
    for (int i = 0; i < LA_MATRIX_ROW_LENGTH * LA_MATRIX_COL_LENGTH; i++) {
        if (!almost_equal(a.c[i], b.c[i], epsilon)) {
            return false;
        }
    }

    return true;
}

la_matrix_t la_matrix_translation(const la_vector_t vec) {
    la_matrix_t mat = la_matrix_identity();
    mat.c[3] = vec.x;
    mat.c[7] = vec.y;
    mat.c[11] = vec.z;
    return mat;
}

la_matrix_t la_matrix_scale(const la_vector_t scale) {
    la_matrix_t mat = la_matrix_identity();
    mat.c[0] = scale.x;
    mat.c[5] = scale.y;
    mat.c[10] = scale.z;
    return mat;
}

la_matrix_t la_matrix_perspective(
    float fov, 
    float aspect, 
    float near, 
    float far
) {
    float f = 1.0f / tanf(fov / 2.0f);

    return (la_matrix_t) {
        .c = {
            f / aspect, 0.0f, 0.0f, 0.0f,
            0.0f, f, 0.0f, 0.0f,
            0.0f, 0.0f, -(far + near) / (far - near), -1.0f,
            0.0f, 0.0f, -(2 * far * near) / (far - near), 0.0f,
        }
    };
}

la_matrix_t la_matrix_orthographic(
    float left, 
    float right, 
    float bottom, 
    float top, 
    float near, 
    float far
) {
    return (la_matrix_t) {
        .c = {
            2 / (right - left), 0.0f, 0.0f, 0.0f,
            0.0f, 2 / (top - bottom), 0.0f, 0.0f,
            0.0f, 0.0f, -2 / (far - near), 0.0f,
            -(right + left) / (right - left), -(top + bottom) / (top - bottom), -(far + near) / (far - near), 1.0f,
        }
    };
}

la_matrix_t la_matrix_mul(const la_matrix_t a, const la_matrix_t b) {
    la_matrix_t out = LA_MATRIX_ZERO;
    
    for (int r = 0; r < LA_MATRIX_ROW_LENGTH; r++) {
        for (int c = 0; c < LA_MATRIX_COL_LENGTH; c++) {
            
            for (int i = 0; i < LA_MATRIX_COL_LENGTH; i++) {
                out.c[r * LA_MATRIX_COL_LENGTH + c] += a.c[r * LA_MATRIX_COL_LENGTH + i] * b.c[c + i * LA_MATRIX_COL_LENGTH];
            }
        }
    }

    return out;
}

la_vector_t la_matrix_mul_vec(const la_matrix_t mat, const la_vector_t v, bool is_direction) {
    float i_vec[4] = { v.x, v.y, v.z, is_direction ? 0.0f : 1.0f };
    float o_vec[4] = {0.0f, 0.0f, 0.0f, 0.0f };
    
    for (int r = 0; r < LA_MATRIX_ROW_LENGTH; r++) {
        for (int i = 0; i < LA_MATRIX_COL_LENGTH; i++) {
            o_vec[r] += mat.c[r * LA_MATRIX_COL_LENGTH + i] * i_vec[i];
        }
    }

    return la_vector_create(o_vec[0], o_vec[1], o_vec[2]);
}

la_matrix_t la_matrix_transpose(const la_matrix_t mat) {
    la_matrix_t out;
    
    for (int r = 0; r < LA_MATRIX_ROW_LENGTH; r++) {
        for (int c = 0; c < LA_MATRIX_COL_LENGTH; c++) {
            out.c[c * LA_MATRIX_COL_LENGTH + r] = mat.c[r * LA_MATRIX_COL_LENGTH + c]; 
        }
    }

    return out;
}

static float matrix_det(const float* mat, int dim) {

    if (dim == 2) {
        return (mat[0] * mat[3] - mat[1] * mat[2]);
    } else {
        float det = 0.0f;
        for (int i = 0; i < dim; i++) {
            float X = mat[i];
    
            int inner_mat_i = 0;
            float inner_mat[16];
            for (int c = 0; c < dim; c++) {
                if (c == i) continue;
    
                for (int r = 1; r < dim; r++) {
                    inner_mat[inner_mat_i] = mat[r * dim + c];
                    inner_mat_i++;
                }
            }
    
            det += (i % 2 ? 1.0 : -1.0) * X * matrix_det(inner_mat, dim - 1); 
        }

        return det;
    }
}

float la_matrix_determinant(const la_matrix_t mat) {
    return matrix_det(mat.c, LA_MATRIX_ROW_LENGTH);
}

void la_matrix_to_glMatrix4fv(const la_matrix_t mat, float out[LA_MATRIX_ROW_LENGTH * LA_MATRIX_COL_LENGTH]) {
    la_matrix_t transpose = la_matrix_transpose(mat);

    for (int i = 0; i < 16; i++)
        out[i] = transpose.c[i]; 
}

la_error_code_t la_matrix_to_string(const la_matrix_t mat, char* out, const size_t out_capacity) {
    int count = sprintf_s(
        out, 
        out_capacity, 
        "Matrix {\n"
        "\tm11: %f, m12: %f, m13: %f, m14: %f, \n"
        "\tm21: %f, m22: %f, m23: %f, m24: %f, \n"
        "\tm31: %f, m32: %f, m33: %f, m34: %f, \n"
        "\tm41: %f, m42: %f, m43: %f, m44: %f \n}",
        mat.c[0], mat.c[1], mat.c[2], mat.c[3],
        mat.c[4], mat.c[5], mat.c[6], mat.c[7],
        mat.c[8], mat.c[9], mat.c[10], mat.c[11],
        mat.c[12], mat.c[13], mat.c[14], mat.c[15]
    );

    if (count < 0)
        return LA_ERROR_INVALID_PARAMETER;
    return LA_ERROR_NONE;
}

la_matrix_t la_matrix_rotation(const la_quaternion_t q) {
    la_matrix_t mat = la_matrix_identity();
    mat.c[0] = 1 - 2 * q.y * q.y - 2 * q.z * q.z;
    mat.c[1] = 2 * q.x * q.y - 2 * q.w * q.z;
    mat.c[2] = 2 * q.x * q.z + 2 * q.w * q.y;

    mat.c[4] = 2 * q.x * q.y + 2 * q.w * q.z;
    mat.c[5] = 1 - 2 * q.x * q.x - 2 * q.z * q.z;
    mat.c[6] = 2 * q.y * q.z - 2 * q.w * q.x;

    mat.c[8] = 2 * q.x * q.z - 2 * q.w * q.y;
    mat.c[9] = 2 * q.y * q.z + 2 * q.w * q.x;
    mat.c[10] = 1 - 2 * q.x * q.x + 2 * q.y * q.y;

    return mat;
}