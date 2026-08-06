/*
 * mmStandard.c
 * https://www.youtube.com/watch?v=jzdQqoG1tZs C program for Matrix Multiplcation (Part 2)
 * Naive (standard) matrix multiplication, O(n^3).
 * This one uses stderr to correct for matrices that arent amtching sizes.
 * 
 */

#include <stdio.h>
#include <stdlib.h>
#include "mm.h"



Matrix standard_multiply(Matrix a, Matrix b) {
    // stderr check: ]
    if (a.size != b.size) {
        fprintf(stderr, "Error: matrix size mismatch (%dx%d vs %dx%d)\n",
                a.size, a.size, b.size, b.size);
        exit(EXIT_FAILURE);
    }
// Stops standard at 4096 so i can stress test Strassens alone.
    int n = a.size;

    if (n > 2048) {
        return memory_matrix(n);
    }

    Matrix final = memory_matrix(n);

// Because we use 1-D array to stick to memory, we use the same arithmateic formula 
//in utils file to navigate the indexes.

    for (int row = 0; row < n; row++) {
        for (int col = 0; col < n; col++) {
            double sum = 0.0;
            for (int k = 0; k < n; k++) {
                sum += a.data[row * n + k] * b.data[k * n + col];
            }
            final.data[row * n + col] = sum;
        }
    }
    return final;
}