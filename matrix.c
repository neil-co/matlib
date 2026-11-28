#include "matrix.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <float.h>


static int matrix_size_bytes(size_t rows, size_t cols, size_t *out_bytes){
    if (rows == 0 || cols == 0 || rows > SIZE_MAX / cols){
        return 0;
    }

    size_t count = rows * cols;

    if (count > SIZE_MAX / sizeof(double)) {
        return 0;
    }

    *out_bytes = count * sizeof(double);
    return 1;
}


static int matrix_valid(const struct Matrix *m){
    size_t bytes;

    return m != NULL &&
           m->data != NULL &&
           matrix_size_bytes(m->rows, m->cols, &bytes);
}


static void matrix_replace(struct Matrix *dst, struct Matrix result){
    free(dst->data);
    *dst = result;
}


size_t matrix_index(size_t row, size_t col, size_t cols){
    return row * cols + col;
}


int matrix_init(struct Matrix *m, size_t rows, size_t cols){
    size_t bytes;

    if (m == NULL || !matrix_size_bytes(rows, cols, &bytes)) {
        return 0;
    }

    double *data = malloc(bytes);

    if (data == NULL) {
        return 0;
    }

    for (size_t i = 0; i < rows * cols; ++i) {
        data[i] = 0.0;
    }

    struct Matrix result = {rows, cols, data};

    matrix_replace(m, result);

    return 1;
}


void matrix_destroy(struct Matrix *m){
    if (m == NULL) {
        return;
    }

    free(m->data);
    *m = (struct Matrix){0};
}


int matrix_set(struct Matrix *m, size_t row, size_t col, double value){
    if (!matrix_valid(m) || row >= m->rows || col >= m->cols) {
        return 0;
    }

    m->data[matrix_index(row, col, m->cols)] = value;

    return 1;
}


int matrix_get(const struct Matrix *m, size_t row, size_t col,
               double *out_value)
{
    if (!matrix_valid(m) || out_value == NULL ||
        row >= m->rows || col >= m->cols) {
        return 0;
    }

    *out_value = m->data[matrix_index(row, col, m->cols)];

    return 1;
}


void matrix_fill(struct Matrix *m, double value){
    if (!matrix_valid(m)) {
        return;
    }

    size_t count = m->rows * m->cols;

    for (size_t i = 0; i < count; ++i) {
        m->data[i] = value;
    }
}


void matrix_scale(struct Matrix *m, double factor){
    if (!matrix_valid(m)) {
        return;
    }

    size_t count = m->rows * m->cols;

    for (size_t i = 0; i < count; ++i) {
        m->data[i] *= factor;
    }
}


int matrix_copy(struct Matrix *dst, const struct Matrix *src){
    if (dst == NULL || !matrix_valid(src)) {
        return 0;
    }

    if (dst == src) {
        return 1;
    }

    struct Matrix result = {0};

    if (!matrix_init(&result, src->rows, src->cols)) {
        return 0;
    }

    size_t count = src->rows * src->cols;

    for (size_t i = 0; i < count; ++i) {
        result.data[i] = src->data[i];
    }

    matrix_replace(dst, result);

    return 1;
}


int matrix_transpose(struct Matrix *dst, const struct Matrix *src){
    if (dst == NULL || !matrix_valid(src)) {
        return 0;
    }

    struct Matrix result = {0};

    if (!matrix_init(&result, src->cols, src->rows)) {
        return 0;
    }

    for (size_t row = 0; row < src->rows; ++row) {
        for (size_t col = 0; col < src->cols; ++col) {

            size_t from = matrix_index(row, col, src->cols);
            size_t to = matrix_index(col, row, result.cols);

            result.data[to] = src->data[from];
        }
    }

    matrix_replace(dst, result);

    return 1;
}


int matrix_add(struct Matrix *dst,
               const struct Matrix *a,
               const struct Matrix *b)
{
    if (dst == NULL || !matrix_valid(a) || !matrix_valid(b) ||
        a->rows != b->rows || a->cols != b->cols) {
        return 0;
    }

    struct Matrix result = {0};

    if (!matrix_init(&result, a->rows, a->cols)) {
        return 0;
    }

    size_t count = a->rows * a->cols;

    for (size_t i = 0; i < count; ++i) {
        result.data[i] = a->data[i] + b->data[i];
    }

    matrix_replace(dst, result);

    return 1;
}


int matrix_subtract(struct Matrix *dst,
                    const struct Matrix *a,
                    const struct Matrix *b)
{
    if (dst == NULL || !matrix_valid(a) || !matrix_valid(b) ||
        a->rows != b->rows || a->cols != b->cols) {
        return 0;
    }

    struct Matrix result = {0};

    if (!matrix_init(&result, a->rows, a->cols)) {
        return 0;
    }

    size_t count = a->rows * a->cols;

    for (size_t i = 0; i < count; ++i) {
        result.data[i] = a->data[i] - b->data[i];
    }

    matrix_replace(dst, result);

    return 1;
}


int matrix_multiply(struct Matrix *dst,
                    const struct Matrix *a,
                    const struct Matrix *b)
{
    if (dst == NULL || !matrix_valid(a) || !matrix_valid(b) ||
        a->cols != b->rows) {
        return 0;
    }

    struct Matrix result = {0};

    if (!matrix_init(&result, a->rows, b->cols)) {
        return 0;
    }

    for (size_t row = 0; row < a->rows; ++row) {
        for (size_t col = 0; col < b->cols; ++col) {

            double total = 0.0;

            for (size_t k = 0; k < a->cols; ++k) {
                total += a->data[matrix_index(row, k, a->cols)] *
                         b->data[matrix_index(k, col, b->cols)];
            }

            result.data[matrix_index(row, col, result.cols)] = total;
        }
    }

    matrix_replace(dst, result);

    return 1;
}


int matrix_save(const struct Matrix *m, const char *path){
    if (!matrix_valid(m) || path == NULL) {
        return 0;
    }

    FILE *file = fopen(path, "w");

    if (file == NULL) {
        return 0;
    }

    int ok = fprintf(file, "%zu %zu\n", m->rows, m->cols) >= 0;

    for (size_t row = 0; ok && row < m->rows; ++row) {
        for (size_t col = 0; ok && col < m->cols; ++col) {

            double value = m->data[matrix_index(row, col, m->cols)];
            char separator = col == m->cols - 1 ? '\n' : ' ';

            ok = fprintf(file, "%.*g%c", DBL_DECIMAL_DIG,
                         value, separator) >= 0;
        }
    }

    if (fclose(file) == EOF) {
        return 0;
    }

    return ok;
}
