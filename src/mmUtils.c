#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "mm.h"
#include <stddef.h>


typedef struct {
    int size;
    double* data;
} Matrix;


//method which allocated a slab of contiguous memory to build a matrix
Matrix memory_matrix(int n) {
    Matrix m;
    m.size = n;
    m.data = malloc(n * n * sizeof(double));
//Null check for available memory
    if(m.data == NULL) {
        fprintf(stderr, "Error: memory block not available for a %dx%d matrix\n", n, n);
        exit(EXIT_FAILURE);
    }
    return m;
}


//generate the matrix and populate it with various values in rang (-100, 100). Calls the memory allocation method

Matrix generate_matrix(int n) {
    Matrix m = memory_matrix(n);

    for (int i = 0; i < n * n; i++) {
        double minVal = -10.0;
        double maxVal = 10.0;
        // assinging each slot a randomized float between -10 and 10. 
        m.data[i] = minVal + ((double)rand() / RAND_MAX) * (maxVal - minVal);
    }
    return m;
}
