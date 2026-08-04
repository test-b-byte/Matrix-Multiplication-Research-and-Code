#ifndef MM_H
#define MM_H

#include <stdio.h>

//memory tracking containers (defined in mmUtils.c)
extern long current_memory;
extern long peak_memory;


//structs
typedef struct {
    int size;
    double* data;
} Matrix;

typedef struct {
    Matrix a, b, c, d;
} Quadrants;

// mmUtils.c 
Matrix memory_matrix(int n);
Matrix generate_matrix(int n, int sparse);
int next_power2(int n);
Matrix pad_matrix(Matrix naive);
void free_matrix(Matrix* m);
void print_matrix(Matrix m);
Matrix shrink_matrix(Matrix padded, int naiveN);

//mmStandard.c
Matrix standard_multiply(Matrix a, Matrix b);

//mmStrass.c
Matrix matrix_addition(Matrix x, Matrix y);
Matrix matrix_subtraction(Matrix x, Matrix y);
Quadrants split_matrix(Matrix incoming);
Matrix recombine_quads(Quadrants quad);
Matrix strassen_recursion(Matrix A, Matrix B);
Matrix strassens_MM(Matrix A, Matrix B);

// mmBenchmark.c
void run_matrix_system(int size, int trial, FILE* for_charts, int sparse);


//unit Test 

int matrices_equal(Matrix a, Matrix b);
void test_small_known_case(void);
void test_power_of_2_random(void);
void test_non_power_of_2_random(void);
void run_all_tests(void);

#endif