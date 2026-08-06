/**
 * Strassens MM, this one ceatures a numebr of elements including breaking things down into
 * the core recurtisve algorythm square of 2x2 matrixes, utilizing arithmemtic of repeated elements (A form of dynamic programming)
 * 
 * 
 * Strassens will divide the 2 Matrices into 8 Quadrants. we then Form 7 sub matrices using teh M1-M7 formaulas. 
 * Strassens has more arithmatiec and procedural "complexity" so we'll need multiple methods in roder to deal with these
 * different smaller calculations.
 * 
 * NOTE: After implementation 1, I decided to add a cut off for recusive call. Later is became clear that the majority of efficiency was lost 
 * during the padding/depadding process.
*/
#include <stdio.h>
#include <stdlib.h>
#include "mm.h"


//The primary function. All teh parts are below

Matrix strassens_MM(Matrix A, Matrix B) {
    //Strassens requires sqaure matrixes that are power of 2
    //First we do specs checks and call our padding formula if we need it.
    int naiveN = A.size;
    int powerN = next_power2(naiveN);
    int needsPadding = (naiveN < powerN);
    
    // Line if/esle : "conditon ? true correlate : false correlate"
    Matrix workingA = needsPadding ? pad_matrix(A) : A;
    Matrix workingB = needsPadding ? pad_matrix(B) : B;

    Matrix proccessingM = strassen_recursion(workingA, workingB);

    if (needsPadding) {
        free_matrix(&workingA);
        free_matrix(&workingB);
    }

    if (!needsPadding) {
        return proccessingM;
    }
    //shrink and free padded if need be
    Matrix deprocessed = shrink_matrix(proccessingM, naiveN);
    free_matrix(&proccessingM);
    return deprocessed;

} 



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

// Because we're using a flattened array type design, we'll create the index key for each
// and assign the values in the Quad struct. C only lets me return 1 type, so Quad lets me hold 4 Matrices as a single returnable object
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
// match relative indexes to completed index
            recombined.data[row * n + col] = quad.a.data[fillIndex];
            recombined.data[row * n + (col + half)] = quad.b.data[fillIndex];
            recombined.data[(row + half) * n + col] = quad.c.data[fillIndex];
            recombined.data[(row + half) * n + (col + half)] = quad.d.data[fillIndex];
        }
    }
    return recombined;
}

// This is the recusive core of the Strassens algorithm and we also define the M1-M7 steps after we've finished base case
// Because Strassens creates many sub matrices, we end up making a ton of temporary matrixes and have to alot of memory mangemnet to prevent leaks
Matrix strassen_recursion(Matrix A, Matrix B) {
    //Base case / cutoff - below this size, naive multiplication is faster
    //than continuing to recurse, due to allocation overhead
    if (A.size <= 32) {
        return standard_multiply(A, B);
    }
    Quadrants qa = split_matrix(A);
    Quadrants qb = split_matrix(B);
    
  /**sub matrices M1-M7 values
   * M1 = (a + d) * (e + h)
   * M2 = (c + d) * e
   * M3 = a * (f - h)
   * M4 = d * (g - e)
   * M5 = (a + b) * h
   * M6 = (c - a) * (e + f)
   * M7 = (b - d) * (g + h)
  */
    Matrix t1 = matrix_addition(qa.a, qa.d);
    Matrix t2 = matrix_addition(qb.a, qb.d);
    Matrix M1 = strassen_recursion(t1, t2);
    free_matrix(&t1);
    free_matrix(&t2);

    Matrix t3 = matrix_addition(qa.c, qa.d);
    Matrix M2 = strassen_recursion(t3, qb.a);
    free_matrix(&t3);

    Matrix t4 = matrix_subtraction(qb.b, qb.d);
    Matrix M3 = strassen_recursion(qa.a, t4);
    free_matrix(&t4);

    Matrix t5 = matrix_subtraction(qb.c, qb.a);
    Matrix M4 = strassen_recursion(qa.d, t5);
    free_matrix(&t5);

    Matrix t6 = matrix_addition(qa.a, qa.b);
    Matrix M5 = strassen_recursion(t6, qb.d);
    free_matrix(&t6);

    Matrix t7 = matrix_subtraction(qa.c, qa.a);
    Matrix t8 = matrix_addition(qb.a, qb.b);
    Matrix M6 = strassen_recursion(t7, t8);
    free_matrix(&t7);
    free_matrix(&t8);

    Matrix t9 = matrix_subtraction(qa.b, qa.d);
    Matrix t10 = matrix_addition(qb.c, qb.d);
    Matrix M7 = strassen_recursion(t9, t10);
    free_matrix(&t9);
    free_matrix(&t10);

    //quadrants of A and B no longer needed
    free_matrix(&qa.a); free_matrix(&qa.b); free_matrix(&qa.c); free_matrix(&qa.d);
    free_matrix(&qb.a); free_matrix(&qb.b); free_matrix(&qb.c); free_matrix(&qb.d);

    // Use Strassens submatrixes to generate the C (resultant matrix and values)
    /**
     * C11 = M1 + M4 - M5 + M7
     * C12 = M3 + M5
     * C21 = M2 + M4
     * C22 = M1 - M2 + M3 + M6
     */
    Matrix t11 = matrix_addition(M1, M4);
    Matrix t12 = matrix_subtraction(M7, M5);
    Matrix C11 = matrix_addition(t11, t12);
    free_matrix(&t11);
    free_matrix(&t12);

    Matrix C12 = matrix_addition(M3, M5);
    Matrix C21 = matrix_addition(M2, M4);

    Matrix t13 = matrix_subtraction(M1, M2);
    Matrix t14 = matrix_addition(M3, M6);
    Matrix C22 = matrix_addition(t13, t14);
    free_matrix(&t13);
    free_matrix(&t14);

    //M1-M7 no longer needed
    free_matrix(&M1); free_matrix(&M2); free_matrix(&M3); free_matrix(&M4);
    free_matrix(&M5); free_matrix(&M6); free_matrix(&M7);

    //Bundle them into a quadrant and recombine them for a final result
    Quadrants C_results;
    C_results.a = C11;
    C_results.b = C12;
    C_results.c = C21;
    C_results.d = C22;

    Matrix final = recombine_quads(C_results);

    //C11-C22 no longer needed once recombine_quads copies their data
    free_matrix(&C11);
    free_matrix(&C12);
    free_matrix(&C21);
    free_matrix(&C22);

    return final;
}
