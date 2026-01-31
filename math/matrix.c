#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IDX(m, r, c) ((r) * (m)->cols + (c))

typedef struct {
    size_t rows;
    size_t cols;
    float data[];
} matrix;

matrix* mat_make(size_t rows, size_t cols){
    matrix* mat = (matrix*) calloc(1, sizeof(matrix) + (rows * cols * sizeof(float)));
    if (mat == NULL) return NULL;

    mat->rows = rows;
    mat->cols = cols;

    return mat;
}

void mat_free(matrix* mat){
    free(mat);
}

void mat_set(matrix* mat, size_t row, size_t col, float val){
    if (row >= mat->rows || col >= mat->cols){
        fprintf(stderr, "Error: Index OOB");
        exit(1);
    }
    mat->data[IDX(mat, row, col)] = val;
}

float mat_get(matrix* mat, size_t row, size_t col){
    if (row >= mat->rows || col >= mat->cols){
        fprintf(stderr, "Error: Index OOB");
        exit(1);
    }
    return mat->data[IDX(mat, row, col)];
}

matrix* mat_mult(matrix* restrict A, matrix* restrict B){
    if (A->cols != B->rows) return NULL;
    matrix* C = mat_make(A->rows, B->cols);
    if (C == NULL) return NULL;

    for (size_t i = 0; i < A->rows; i++){
        for (size_t k = 0; k < A->cols; k++){
            float x = A->data[IDX(A, i, k)];

            float* c_row = &C->data[i * C->cols];
            float* b_row = &B->data[k * B->cols];

            for (size_t j = 0; j < B->cols; j++){
                c_row[j] += x * b_row[j];
            }
        }
    }
    return C;
}

matrix* mat_tp(matrix* mat){
    size_t c = mat->cols;
    size_t r = mat->rows;
    matrix* tp = mat_make(c, r);
    if (tp == NULL) return NULL;

    for (size_t i = 0; i < r; i++){
        for (size_t j = 0; j < c; j++){
            tp->data[j * r + i] = mat->data[i * c + j];
        }
    }

    return tp;
}

matrix* mat_copy(matrix* mat){
    size_t c = mat->cols;
    size_t r = mat->rows;
    matrix* cp = mat_make(r, c);
    if (cp == NULL) return NULL;

    memcpy(cp->data, mat->data, sizeof(float) * c * r);

    return cp;
}

matrix* mat_add(matrix* restrict A, matrix* restrict B){
    if (A->cols != B->cols || A->rows != B->rows) return NULL;

    size_t c = A->cols;
    size_t r = A->rows;
    matrix* C = mat_make(A->rows, A->cols);
    if (C == NULL) return NULL;

    for (size_t i = 0; i < r * c; i++){
        C->data[i] = A->data[i] + B->data[i];
    }

    return C;
}

matrix* mat_sub(matrix* restrict A, matrix* restrict B){
    if (A->cols != B->cols || A->rows != B->rows) return NULL;

    size_t c = A->cols;
    size_t r = A->rows;
    matrix* C = mat_make(A->rows, A->cols);
    if (C == NULL) return NULL;

    for (size_t i = 0; i < r * c; i++){
        C->data[i] = A->data[i] - B->data[i];
    }

    return C;
}

matrix* mat_elem_mult(matrix* restrict A, matrix* restrict B){
    if (A->cols != B->cols || A->rows != B->rows) return NULL;

    size_t c = A->cols;
    size_t r = A->rows;
    matrix* C = mat_make(A->rows, A->cols);
    if (C == NULL) return NULL;

    for (size_t i = 0; i < r * c; i++){
        C->data[i] = A->data[i] * B->data[i];
    }

    return C;
}

float mat_sum(matrix* mat){
    float sum = 0.0f;
    for (size_t i = 0; i < mat->cols * mat->rows; i++){
        sum += mat->data[i];
    }
    return sum;
}

void mat_scale_mult(matrix* mat, float scalar){
    for (size_t i = 0; i < mat->rows * mat->cols; i++){
        mat->data[i] *= scalar;
    }
}

void mat_add_bias(matrix* mat, matrix* vec){
    if (vec->rows != 1 || mat->cols != vec->cols) {
        fprintf(stderr, "shape mismatch for add bias");
        exit(1);
    }

    for (size_t i = 0; i < mat->rows; i++){
        float* row_ptr = &mat->data[i * mat->cols];
        float* v_ptr = vec->data;

        for (size_t j = 0; j < mat->cols; j++){
            row_ptr[j] += v_ptr[j];
        }
    }
}

void mat_app_fnc(matrix* mat, float (*fnc)(float)){
    for (size_t i = 0; i< mat->cols * mat->rows; i++){
        mat->data[i] = fnc(mat->data[i]);
    }
}

void mat_print(matrix* m) {
    printf("Matrix (%zu x %zu):\n", m->rows, m->cols);
    for (size_t i = 0; i < m->rows; i++) {
        for (size_t j = 0; j < m->cols; j++) {
            printf("%8.3f ", m->data[IDX(m, i, j)]);
        }
        printf("\n");
    }
    printf("\n");
}

void mat_randomize(matrix* mat){
    for (size_t i = 0; i < mat->cols * mat->rows; i++){
        mat->data[i] = ((float)rand() / RAND_MAX) - .5f;
    }
}
