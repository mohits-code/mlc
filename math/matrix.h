#ifndef MATRIX_H
#define MATRIX_H

#include <stddef.h>

typedef struct {
    size_t rows;
    size_t cols;
    float data[];
} matrix;

matrix* mat_make(size_t rows, size_t cols);
void mat_free(matrix* mat);

void mat_print(matrix* m);
void mat_randomize(matrix* mat);
matrix* mat_copy(matrix* mat);

void mat_set(matrix* mat, size_t row, size_t col, float val);
float mat_get(matrix* mat, size_t row, size_t col);

matrix* mat_add(matrix* restrict A, matrix* restrict B);
matrix* mat_sub(matrix* restrict A, matrix* restrict B);
matrix* mat_mult(matrix* restrict A, matrix* restrict B);
matrix* mat_elem_mult(matrix* restrict A, matrix* restrict B);

matrix* mat_tp(matrix* mat);
void mat_scale_mult(matrix* mat, float scalar);
void mat_add_bias(matrix* mat, matrix* vec);

void mat_app_fnc(matrix* mat, float (*fnc)(float));

float mat_sum(matrix* mat);

#endif
