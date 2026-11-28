#ifndef MATRIX_H
#define MATRIX_H

#include <stddef.h>

struct Matrix {
    size_t rows;
    size_t cols;
    double *data;
};

// Memory management
int matrix_init(struct Matrix *m, size_t rows, size_t cols);
void matrix_destroy(struct Matrix *m);

// Element access
size_t matrix_index(size_t row, size_t col, size_t cols);

int matrix_set(struct Matrix *m, size_t row, size_t col,
               double value);

int matrix_get(const struct Matrix *m, size_t row, size_t col,
               double *out_value);

// Data manipulation
void matrix_fill(struct Matrix *m, double value);
void matrix_scale(struct Matrix *m, double factor);

int matrix_copy(struct Matrix *dst, const struct Matrix *src);

// Matrix arithmetic
int matrix_transpose(struct Matrix *dst, const struct Matrix *src);

int matrix_add(struct Matrix *dst,
               const struct Matrix *a,
               const struct Matrix *b);

int matrix_subtract(struct Matrix *dst,
                    const struct Matrix *a,
                    const struct Matrix *b);

int matrix_multiply(struct Matrix *dst,
                    const struct Matrix *a,
                    const struct Matrix *b);

// File operations
int matrix_save(const struct Matrix *m, const char *path);

#endif
