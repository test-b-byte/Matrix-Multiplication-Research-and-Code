/**
 * Main is funcitoning as a Driver, holding the calls to run the benchmarks, track and buils CSV file
 * Annd initiate unittests, etc.
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <string.h>
 #include <time.h>
 #include "mm.h"

 int main( int argc, char *argv[]) {
    // Seed time to current to ensure varied outputs.
    srand(time(NULL));


    // If you add "print" and a int when first initiating the program, it will print the matrix in the terminal.
    if (argc == 3 && strcmp(argv[1], "print") == 0) {
        int n = atoi(argv[2]);
        Matrix m = generate_matrix(n, 0);
        print_matrix(m);
        free_matrix(&m);
        return 0;
    }
    
    // Unittests are run on initiation as well.
    run_all_tests();

    // Sparse matrix values. Non spares are randomized between -10 and 10. Determine if you'd like to test with sparse matrices (sparse = 1)
    int sparse = 1;


    //CSV file genreation, to prepare for benchmarking alogrythm performance
    FILE* benchmarks_CSV = fopen("results/benchmark_results.csv", "w");
    if( benchmarks_CSV == NULL) {
        fprintf(stderr, "Error: could not open data file\n");
        exit(EXIT_FAILURE);
    }
    fprintf (benchmarks_CSV, "size,algorithm,trial,time_sec,memory_bytes\n");

    /**int sizes[] = {2, 8, 10, 50, 100, 250, 500, 1000};  implementation 2
     * int sizes[] = {500, 1000, 1500, 2000, 2500, 3000}; implementation 3 was done before memory optimization
     * implementation 4 and 5, padding implementatino difference, recursion starrting at <=32, and <=1
     * int sizes[] = {1,2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096}; // implementation 6, perfect powers, <= 32 for recursion base
     * int sizes[] = {1,2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048}; // implementation 7, perfect powers, <= 32 recursive base, sparse 
     */
    int sizes[] = {1,2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384}; // imp 9 stress test, strassen only
    int numSizes = sizeof(sizes) / sizeof(sizes[0]);

    for (int i = 0; i < numSizes; i ++) {
        for (int trial = 1; trial < 3; trial++) {
            printf("Running size %d, trial %d...\n", sizes[i], trial);
            run_matrix_system(sizes[i], trial, benchmarks_CSV, sparse);
            }
        }
    fclose(benchmarks_CSV);
    return 0;    
    }