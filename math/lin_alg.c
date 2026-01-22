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

matrix* mat_mult(matrix* A, matrix* B){
    if (A->cols != B->rows) return NULL;
    matrix* C = mat_make(A->rows, B->cols);
    if (C == NULL) return NULL;

    for (size_t i = 0; i < A->rows; i++){
        for (size_t k = 0; k < A->cols; k++){
            float x = A->data[IDX(A, i, k)];
            for (size_t j = 0; j < B->cols; j++){
                C->data[IDX(C, i, j)] += x * B->data[IDX(B, k, j)];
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

    for (size_t i = 0; i < c; i++){
        for (size_t j = 0; j < r; j++){
            mat_set(tp, i, j, mat->data[IDX(mat, j, i)]);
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

matrix* mat_add(matrix* A, matrix* B){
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

matrix* mat_sub(matrix* A, matrix* B){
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

