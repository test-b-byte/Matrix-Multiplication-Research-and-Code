/**
 * Main is funcitoning as a Driver, holding the calls to run the benchmarks, track and buils CSV file
 * Annd initiate unittests, etc.
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <time.h>
 #include "mm.h"

 int main( int argc, char *argv[]) {
    // seed time to current to ensure varied outputs.
    srand(time(NULL));

    //CSV file genreation, to prepare for benchmarking alogrythm performance
    FILE* benchmarks_CSV = fopen("results/benchmark_results.csv", "w");
    if( benchmarks_CSV == NULL) {
        fprintf(stderr, "Error: could not open data file\n");
        exit(EXIT_FAILURE);
    }
    fprintf (benchmarks_CSV, "size,algorithm,trial,time_sec,memory_bytes\n");

    int sizes[] = {2, 8, 10, 50, 100, 250, 500, 1000};
    int numSizes = sizeof(sizes) / sizeof(sizes[0]);

    for (int i = 0; i < numSizes; i ++) {
        for (int trial = 1; trial < 3; trial++) {
            printf("Running size %d, trial %d...\n", sizes[i], trial);
            run_matrix_system(sizes[i], trial, benchmarks_CSV);
            }
        }
    fclose(benchmarks_CSV);
    return 0;    
    }