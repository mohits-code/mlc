#ifndef CSV_H
#define CSV_H

#include "matrix.h"

matrix* csv_load(const char* filename);
void csv_save(const char* filename, matrix* mat);
void mat_normalize(matrix* mat);

#endif
