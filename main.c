#include <stdio.h>
#include <stdlib.h>

struct Matrix {
    int rows;
    int cols;
    int *data;
};

int matrix_index(int row, int col, int cols){
    return (row * cols) + col;
}

int matrix_set(struct Matrix *m, int row, int col, int value){
    
    if (row >= 0 && col >= 0 && row < m->rows && col < m->cols){
        int index = matrix_index(row, col, m->cols);
        m->data[index] = value;
        return 1;
    } else {
        return 0;
    }
}

void matrix_destroy(struct Matrix *m){
    m->rows = 0;
    m->cols = 0;
    free(m->data);
    m->data = NULL;
}

int main(){
    struct Matrix m = {2, 3, NULL};
    int count = m.rows * m.cols;

    m.data = malloc(count * sizeof *m.data);

    if (m.data == NULL){
        return 1;
    }

    int i = 0;
    while (i < count){
        m.data[i] = 0;
        i = i+1;
    }

    matrix_set(&m, 1, 2, 99);
    printf("%d\n", m.data[count - 1]);

    return 0;
}
