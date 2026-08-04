#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "mm.h"
#include <stddef.h>


//memory tracking containers
long current_memory = 0;
long peak_memory = 0;


//method which allocates a slab of contiguous memory to build a matrix
Matrix memory_matrix(int n) {
    Matrix m;
    m.size = n;
    m.data = malloc(n * n * sizeof(double));
//Null check for available memory
    if(m.data == NULL) {
        fprintf(stderr, "Error: memory block not available for a %dx%d matrix\n", n, n);
        exit(EXIT_FAILURE);
    }

    //tracks memory usage as we go. current will be adjusted as we add or free memory. peak will monitor highest point
    current_memory += n * n * sizeof(double);
    if (current_memory > peak_memory) {
        peak_memory = current_memory;
    }
    return m;
}


//generate the matrix and populate it with various values in rang (-100, 100). Calls the memory allocation method
// We've added the option via a second parameter to create a sparse matrix, where 95% (approximately) of the values within a matrix will be 0

Matrix generate_matrix(int n, int sparse) {
    Matrix mm_matrix = memory_matrix(n);
    double minVal = -10.0;
    double maxVal = 10.0;

    for (int i = 0; i < n * n; i++) {
        if (sparse && rand() % 100 < 95) {
            mm_matrix.data[i] = 0.0;
        } else {
            mm_matrix.data[i] = minVal + ((double)rand() / RAND_MAX) * (maxVal - minVal);
        }
    }
    return mm_matrix;
}

//used to help pad matrix find the right dimensions
int next_power2(int n) {
    int i = 1;
    while (i < n) {
        i = i *2;
    }
    return i;
}

//This allows for strassens algo to effectively use a matrix by ensuring n is a power of 2, we pad the missing r][c's with 0's.
//A number of cool techniques get used here.
Matrix pad_matrix(Matrix naive) {
    int naiveN = naive.size;
    int powerN = next_power2(naiveN);

    Matrix padded = memory_matrix(powerN);

    for (int row = 0; row < powerN; row++) {
        for (int col = 0; col < powerN; col++) {
            int i = row * powerN + col;

            if (row >= naiveN || col >= naiveN) {
                padded.data[i] = 0.0;
            } else {
                int j = row * naiveN + col;
                padded.data[i] = naive.data[j];
            }
        }
    }
    return padded;
}

//Free matrix method. Quick call to prevent leaks and manage/ track mem usage
void free_matrix(Matrix* m) {
    current_memory -= m->size * m->size * sizeof(double);
    free(m->data);
    m->data = NULL;
}

//can call this to view matrices in terminal
void print_matrix(Matrix m) {
    for (int row = 0; row < m.size; row++) {
        for (int col = 0; col < m.size; col++) {
            printf("%.3f ", m.data[row * m.size + col]);
        }
        printf("\n");
    }
}


//shirnk matrix (undo padding)
Matrix shrink_matrix(Matrix padded, int naiveN) {

    Matrix de_padded = memory_matrix(naiveN);

    for (int row = 0; row < naiveN; row++) {
        for (int col = 0; col < naiveN; col++) {
            int paddedVal = row * padded.size + col;
            int naiveVal = row * naiveN + col;
            de_padded.data[naiveVal] = padded.data[paddedVal];
            }
        }
    return de_padded;
}

