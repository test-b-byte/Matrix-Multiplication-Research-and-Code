/**
 * Starssens MM, this one ceatures a numebr of elements including breaking things down into
 * the core recurtisve algorythm square of 2x2 matrixes, utilizing arithmemtic of repeated elements (A form of dynamic programming)
 * 
 * 
 * Strassens will divide the 2 Matrices into 8 Quadrants. we then Form 7 sub matrices using teh M1-M7 formaulas. 
 * Strassens has more arithmatiec and procedural "complexity" so we'll need multiple methods in roder to deal with these
 * different smaller calculations.
*/
#include <stdio.h>
#include <stdlib.h>
#include "mm.h"
#include "mmUtils.h"

typedef struct {
    int size;
    double* data;
} Matrix;


//Addition method
Matrix matrix_addition(Matrix x, Matrix y) {
    int n = x.size;
    Matrix sum = memory_matrix(n);
    for (int i =0; i < n * n; i++) {
        sum.data[i] = x.data[i] + y.data[i];
    }
    return sum;
}

//Subtraction method
Matrix matrix_subtraction(Matrix x, Matrix y) {
    int n = x.size;
    Matrix result = memory_matrix(n);
    for (int i =0; i < n * n; i++) {
        result.data[i] = x.data[i] - y.data[i];
    }
    return result;
}
