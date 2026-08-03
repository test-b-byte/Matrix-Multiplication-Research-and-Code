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



//Addition method
Matrix matrix_addition(Matrix x, Matrix y) {
    int n = x.size;
    Matrix sum = memory_matrix(n);
    for (int i = 0; i < n * n; i++) {
        sum.data[i] = x.data[i] + y.data[i];
    }
    return sum;
}

//Subtraction method
Matrix matrix_subtraction(Matrix x, Matrix y) {
    int n = x.size;
    Matrix result = memory_matrix(n);
    for (int i = 0; i < n * n; i++) {
        result.data[i] = x.data[i] - y.data[i];
    }
    return result;
}


//Once we have equal matrices that is a power of 2, we need to split them into Quadrants

Quadrants split_matrix(Matrix incoming) {
    Quadrants quad;
    int half = incoming.size / 2;
    int n = incoming.size;

    quad.a = memory_matrix(half);
    quad.b = memory_matrix(half);
    quad.c = memory_matrix(half);
    quad.d = memory_matrix(half);

// because we're using a flattened array type design, we'll create the index key for each
// and assign the values in the Quad struct. C only lets me return 1 type, so Quad lets me hold 4 Matrices as a single obj
    for (int row = 0; row < half; row++) {
        for (int col = 0; col < half; col++) {

            int split_index = row * half + col;

            int a_index = row * n + col;
            quad.a.data[split_index] = incoming.data[a_index];

            int b_index = row * n + (col + half);
            quad.b.data[split_index] = incoming.data[b_index];

            int c_index = (row + half) * n + col;
            quad.c.data[split_index] = incoming.data[c_index];

            int d_index = (row + half) * n + (col + half);
            quad.d.data[split_index] = incoming.data[d_index];
        }
    }
    return quad;
}

// Once the product of our multiplcation has worked through the split matrices, we need to reassmeble it back into our final martrix
// combine matrix re-constitutes these back into a orignially sized matrix built out of the products

Matrix recombine_quads(Quadrants quad) {
    int half = quad.a.size;
    int n = half * 2;

    Matrix recombined = memory_matrix(n);

    for (int row= 0; row < half; row++) {
        for (int col = 0; col < half; col++) {
            int fillIndex = row * half +col;
//match relative indexes to completed index
            recombined.data[row * n + col] = quad.a.data[fillIndex];
            
        }
    }
}
