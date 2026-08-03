/**
 * mmTests.c
 *
 * Unit tests.
 * 
 * Some basic correctness tests, to verify we're getting the sizes and the math is mathing
 *
 * Tests cover: a small hand-verifiable case, power-of-2 sizes (no padding),
 * and non-power-of-2 sizes (exercises padding/shrinking logic).
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "mm.h"


//Compares two matrices for equality within a small floating-point tolerance.
//Returns 1 if equal, 0 if not.
int matrices_equal(Matrix a, Matrix b) {
    if (a.size != b.size) {
        return 0;
    }
    int n = a.size;
    for (int i = 0; i < n * n; i++) {
        if (fabs(a.data[i] - b.data[i]) > 1e-6) {
            return 0;
        }
    }
    return 1;
}
void test_small_known_case(void) {
    Matrix A = memory_matrix(2);
    Matrix B = memory_matrix(2);

    A.data[0] = 1; A.data[1] = 2;
    A.data[2] = 3; A.data[3] = 4;

    B.data[0] = 5; B.data[1] = 6;
    B.data[2] = 7; B.data[3] = 8;

    Matrix expected = standard_multiply(A, B);
    Matrix actual = strassens_MM(A, B);

    if (matrices_equal(expected, actual)) {
        printf("[PASS] test_small_known_case\n");
    } else {
        printf("[FAIL] test_small_known_case\n");
        printf("  Expected:\n");
        print_matrix(expected);
        printf("  Actual:\n");
        print_matrix(actual);
    }

    free_matrix(&A);
    free_matrix(&B);
    free_matrix(&expected);
    free_matrix(&actual);
}

void test_power_of_2_random(void) {
    int n = 64;  // already a power of 2, so no padding logic gets exercised
    Matrix A = generate_matrix(n);
    Matrix B = generate_matrix(n);

    Matrix expected = standard_multiply(A, B);
    Matrix actual = strassens_MM(A, B);

    if (matrices_equal(expected, actual)) {
        printf("[PASS] test_power_of_2_random (n=%d)\n", n);
    } else {
        printf("[FAIL] test_power_of_2_random (n=%d)\n", n);
    }

    free_matrix(&A);
    free_matrix(&B);
    free_matrix(&expected);
    free_matrix(&actual);
}

void test_non_power_of_2_random(void) {
    int n = 100;  // not a power of 2, so pad_matrix/shrink_matrix get exercised
    Matrix A = generate_matrix(n);
    Matrix B = generate_matrix(n);

    Matrix expected = standard_multiply(A, B);
    Matrix actual = strassens_MM(A, B);

    if (matrices_equal(expected, actual)) {
        printf("[PASS] test_non_power_of_2_random (n=%d)\n", n);
    } else {
        printf("[FAIL] test_non_power_of_2_random (n=%d)\n", n);
    }

    free_matrix(&A);
    free_matrix(&B);
    free_matrix(&expected);
    free_matrix(&actual);
}

void run_all_tests(void) {
    printf("--- Running correctness tests ---\n");
    test_small_known_case();
    test_power_of_2_random();
    test_non_power_of_2_random();
    printf("--- Tests complete ---\n");
}

/**
 * mmTests.c
 *
 * Unit tests.
 * 
 * Some basic correctness tests, to verify we're getting the sizes and the math is mathing
 *
 * Tests cover: a small hand-verifiable case, power-of-2 sizes (no padding),
 * and non-power-of-2 sizes (exercises padding/shrinking logic).
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "mm.h"


//Compares two matrices for equality within a small floating-point tolerance.
//Returns 1 if equal, 0 if not.
int matrices_equal(Matrix a, Matrix b) {
    if (a.size != b.size) {
        return 0;
    }
    int n = a.size;
    for (int i = 0; i < n * n; i++) {
        if (fabs(a.data[i] - b.data[i]) > 1e-6) {
            return 0;
        }
    }
    return 1;
}

//Small hand-typed 2x2 case. Values are known/fixed, so this is verifiable by hand
//if we ever doubt the results.
void test_small_known_case(void) {
    Matrix A = memory_matrix(2);
    Matrix B = memory_matrix(2);

    A.data[0] = 1; A.data[1] = 2;
    A.data[2] = 3; A.data[3] = 4;

    B.data[0] = 5; B.data[1] = 6;
    B.data[2] = 7; B.data[3] = 8;

    Matrix expected = standard_multiply(A, B);
    Matrix actual = strassens_MM(A, B);

    if (matrices_equal(expected, actual)) {
        printf("[PASS] test_small_known_case\n");
    } else {
        printf("[FAIL] test_small_known_case\n");
        printf("  Expected:\n");
        print_matrix(expected);
        printf("  Actual:\n");
        print_matrix(actual);
    }

    free_matrix(&A);
    free_matrix(&B);
    free_matrix(&expected);
    free_matrix(&actual);
}

//Random matrix at a size that's already a power of 2, so pad_matrix/shrink_matrix
//never get triggered. Just checks the core recursive algorithm itself.
void test_power_of_2_random(void) {
    int n = 64;  // already a power of 2, so no padding logic gets exercised
    Matrix A = generate_matrix(n);
    Matrix B = generate_matrix(n);

    Matrix expected = standard_multiply(A, B);
    Matrix actual = strassens_MM(A, B);

    if (matrices_equal(expected, actual)) {
        printf("[PASS] test_power_of_2_random (n=%d)\n", n);
    } else {
        printf("[FAIL] test_power_of_2_random (n=%d)\n", n);
    }

    free_matrix(&A);
    free_matrix(&B);
    free_matrix(&expected);
    free_matrix(&actual);
}

//Random matrix at a size that's NOT a power of 2, so this forces pad_matrix and
//shrink_matrix to actually run. Catches bugs the power-of-2 test can't see.
void test_non_power_of_2_random(void) {
    int n = 100;  // not a power of 2, so pad_matrix/shrink_matrix get exercised
    Matrix A = generate_matrix(n);
    Matrix B = generate_matrix(n);

    Matrix expected = standard_multiply(A, B);
    Matrix actual = strassens_MM(A, B);

    if (matrices_equal(expected, actual)) {
        printf("[PASS] test_non_power_of_2_random (n=%d)\n", n);
    } else {
        printf("[FAIL] test_non_power_of_2_random (n=%d)\n", n);
    }

    free_matrix(&A);
    free_matrix(&B);
    free_matrix(&expected);
    free_matrix(&actual);
}

//Runs every test above in sequence. Called once from main, before benchmarking,
//so we're not trusting timing data from an algorithm we haven't verified.
void run_all_tests(void) {
    printf("--- Running correctness tests ---\n");
    test_small_known_case();
    test_power_of_2_random();
    test_non_power_of_2_random();
    printf("--- Tests complete ---\n");
}