#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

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
    if (0 > row || row >= mat->rows || 0 > col || col >= mat->cols){
        fprintf(stderr, "Error: Index OOB");
        exit(1);
    }
    mat->data[IDX(mat, row, col)] = val;
}

float mat_get(matrix* mat, size_t row, size_t col){
    if (0 > row || row >= mat->rows || 0 > col || col >= mat->cols){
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
