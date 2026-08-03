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

    int sizes[] = {2, 3, 4, 6, 8, 12, 16, 24, 32, 48, 64, 96, 128, 192, 256, 384, 512, 768, 1024};
    int numSizes = sizeof(sizes) / sizeof(sizes[0]);

    for (int i = 0; i < numSizes; i ++) {
        for (int trial = 1; trial < 4; trial++) {
            run_matrix_system(sizes[i], trial, benchmarks_CSV);
            }
        }
    fclose(benchmarks_CSV);
    return 0;    
    }