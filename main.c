#include <stdio.h>
#include <assert.h>

#include "matrix.h"

int main(void)
{
    struct Matrix a = {0};
    struct Matrix b = {0};
    struct Matrix result = {0};

    assert(matrix_init(&a, 2, 2));
    assert(matrix_init(&b, 2, 2));

    matrix_fill(&a, 2.0);
    matrix_fill(&b, 3.0);

    // Addition
    assert(matrix_add(&result, &a, &b));
    assert(result.data[0] == 5.0);

    //Subtraction
    assert(matrix_subtract(&result, &a, &b));
    assert(result.data[0] == -1.0);

    //Multiplication
    assert(matrix_multiply(&result, &a, &b));
    assert(result.data[0] == 12.0);

    //Scaling
    matrix_scale(&a, 2.0);
    assert(a.data[0] == 4.0);

    //Element access
    double value;
    assert(matrix_set(&a, 0, 1, 7.0));
    assert(matrix_get(&a, 0, 1, &value));
    assert(value == 7.0);

    //Transposition 
    assert(matrix_transpose(&result, &a));
    assert(result.data[2] == 7.0);

    //Bounds checking 
    assert(!matrix_set(&a, 5, 5, 1.0));

    matrix_destroy(&a);
    matrix_destroy(&b);
    matrix_destroy(&result);

    printf("Passed\n");

    return 0;
}
