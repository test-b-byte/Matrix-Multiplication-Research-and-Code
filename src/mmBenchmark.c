/**
 * This file just holds the calls, generating the matrixes, trackign time and then organizing a CSV file
 * so I can graph them for visuals laters. NOTE: mmTest file are the unit tests. 
 * Benchmarks calcualte time for each multiplication process and track memory based on the generation of Matrices.  
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "mm.h"

void run_matrix_system(int size, int trial, FILE* for_charts, int sparse) {
    Matrix A = generate_matrix(size, sparse);
    Matrix B = generate_matrix(size, sparse);

    //Run and test Standard Matrix Multiplication.
    // I utilized the same clock method introduced in the Midsemester projects.
    peak_memory = 0;
    clock_t start = clock();
    Matrix C_naive = standard_multiply(A, B);
    clock_t end = clock();
    double standard_time = (double)(end-start) / CLOCKS_PER_SEC;
    long standard_memory = peak_memory;
    free_matrix(&C_naive);

    //Test Strassens 
    peak_memory = 0;
    clock_t start2 = clock();
    Matrix C_smm = strassens_MM(A, B);
    clock_t end2 = clock();
    double strassens_time = (double)(end2 - start2) / CLOCKS_PER_SEC;
    long strassens_memory = peak_memory;
    free_matrix(&C_smm);

    //Build CSV files.
    fprintf(for_charts, "%d,standard,%d,%f,%ld\n", size, trial, standard_time, standard_memory);
    fprintf(for_charts, "%d,strassen,%d,%f,%ld\n", size, trial, strassens_time, strassens_memory);
    printf("  size=%d  naive=%fs  strassen=%fs\n", size, standard_time, strassens_time);

    free_matrix(&A);
    free_matrix(&B);
}