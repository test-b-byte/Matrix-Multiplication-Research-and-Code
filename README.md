# Research Paper
* Name: Sabastian Mandell
* Semester: Summer 2026 
* Topic: Strassen's Matrix Multiplication Algorithm



## Introduction and Application
&nbsp;&nbsp;&nbsp;&nbsp;The subject of this project is Strassen's Matrix Multiplication Algorithm. Matrix multiplication is the common mathematical process where one derives a third matrix of values from two matrices that follows a series of core rules [1], to include the Compatibility Rule, which states in order to multiply A x B, the number (or type) of columns in matrix A must be equal to the rows of matrix B [2].


*Figure 1: Matrix Multiplication example.*

    Matrix A (Shows the material requirements to create products)
              wood   screws
       chair[   4       6   ]
       table[  10       8   ]

    Matrix B (Shows which items are being ordered by a couple stores)
              chair   table
      store 1[   3       5   ]
      store 2[   7       2   ]

    Matrix C = A x B (Provides a materials requirement to meet the needs of each store)
              wood   screws
      store 1[  62      58   ]
      store 2[  48      58   ]


&nbsp;&nbsp;&nbsp;&nbsp;Matrix multiplication is heavily used in modern computer science and programming, ranging from simulation engines, computer graphics and rendering, and artificial intelligence, where weights are stored and computed between layers of neural networks [3]. Because advanced or complex computer applications require millions or even billions of these operations, the efficiency of matrix multiplication represents a significant area of interest in our time and energy costs in important enterprises.

&nbsp;&nbsp;&nbsp;&nbsp;Standard matrix multiplication computes each new value by multiplying each pair of matching elements in the rows of one matrix and the corresponding columns of the other. Because each slot in the matrix needs to be computed (known as a "dot product" in mathematics), and the number of rows and columns is "n", this computation process is effectively $n^2 * n$. This is where we get the $O(n^3)$ time complexity [3].

*Figure 2: Using explicit example of the table in Figure 1 to demonstrate presumed Big O time-complexity.*

    C11 (wood needed for Store 1)   = (wood-per-chair × chairs-for-store1) + (wood-per-table × tables-for-store1)
                                 = (4 × 3) + (10 × 5) = 12 + 50 = 62. (mp/ multiplications processes = 2)
    C12 (wood needed for Store 2)   = (wood-per-chair × chairs-for-store2) + (wood-per-table × tables-for-store2)
                                 = (4 × 7) + (10 × 2) = 28 + 20 = 48. (mp/ multiplications processes = 4)
    C21 (screws needed for Store 1) = (screws-per-chair × chairs-for-store1) + (screws-per-table × tables-for-store1)
                                 = (6 × 3) + (8 × 5) = 18 + 40 = 58. (mp/ multiplications processes = 6)
    C22 (screws needed for Store 2) = (screws-per-chair × chairs-for-store2) + (screws-per-table × tables-for-store2)
                                 = (6 × 7) + (8 × 2) = 42 + 16 = 58. (mp/ multiplications processes = 8)

So we can see that where n = 2,  we will require 8 multiplcation processes, hence $O(n^3)$ . 



&nbsp;&nbsp;&nbsp;&nbsp;Volker Strassen published a new method for multiplying square matrices in 1969 while attempting to demonstrate that a common method for solving linear equations called Gaussian elimination was not an optimal process [4]. His method reduced the number of multiplication processes in populating a square matrix from 8 to 7, which is approximately $O(n^2.8)$ [4]. While this may not seem significant at first, in a computational process that requires millions or billions of operations, this 12.5% reduction theoretically represents a major reduction in compute. This is achieved through a series of extra addition and subtraction processes of sub-matrices that can then populate the resultant matrix values with 7 multiplication steps instead of 8. While we can go into more detail shortly, it's important to note we can expect this reduction in compute is earned through adding an extra layer of complexity and multiple small or "cheaper" computational steps, which may or may not be more efficient.

&nbsp;&nbsp;&nbsp;&nbsp; While matrix multiplication is ubiquitous in computer science, notably in machine learning for neural networks, computer graphics for things like geometric scaling or transforming, and scientific engineering such as weather modeling or simulations, Strassen's is more important from a historical, educational, and theoretical application. Most industries rely on highly specialized hardware and optimized standard multiplication processes that outperform Strassen's algorithm [5]. That being said, in an event or operation where these more expensive or specialized resources are not available, perhaps Strassen's algorithm could still be an accessible option.

## Time complexity via Theoretical Analysis

&nbsp;&nbsp;&nbsp;&nbsp; Fortunately, in Strassen's paper he utilizes a proof via induction in his publication. Although it is very formal, I've provided a more rudimentary proof by induction below. 11 years after Strassen's publication, the Master Theorem was published as a general method for solving divide-and-conquer recurrence problems [6].
    
*Figure 3. Proof by induction*
______________________________________________
Initial fact:
[Remember that in a naive matrix multiplcation, with matrices of 4x4. (n = 4), it will take 64 multiplication processes.]
To complete Strassen's recursive algorithm for equivalent sized square matrices, the total number of multiplications needed will be $7^k$,
where k represents the number of times we must split our square matrix: $(n/2)$.

Base Case: where $n = 1$, we have $1x1$. 0 splits are necessary, $k = 0$ and we need only 1 multiplication process. $7^0=1$.

Inductive stepping. Where $n = 2$, we have a $2x2$ matrix. 1 split is necessary, $k = 1$. 
If our theory is true, we will complete 7 multiplication proccesses. $7^1 = 7$

Another for good measure. Where $n = 4$, we have a $4x4$ matrix. If we split 1 time, we have 2x2. 2 splits and we have 1x1.
$k = 2$. We can complete the operation with 49 multiplication processes. $7^2 = 49$

Further more when we compare we needed 64 multiplciations when $n=4$, now we only need 49!

______________________________________________

11 years after Strassen's publication, the Master Theorem was published as a general method for solving divide and conquer type recurrences [6]. This allows us to double check if the extra additional computations going on between the recursive calls are or are not contributing even more time complexity that might drive us beyond $O(n^2.8)$

______________________________________________

The Masters Theorum gerneally states $T(n) = a * T(n/b) + f(n)$,
* a = the number of recursive calls made
* b = how much smaller the recusion inputs get (as divided by b)
* f(n) = extra work done outside the recusive calls at each level (combining results, addition, subtractions, etc)

Master's Theorem derives a conlcusion from 1 of 3 results:
* if f(n) increasdes faster then $n^{\log_b(a)}$; the extra work dominates runtime.
* if f(n) increasdes similar to $n^{\log_b(a)}$; the extra work and the recursive calls are similar.
* if f(n) increasdes slower then $n^{\log_b(a)}$; the recurive calls are the fastest growing metric and dominate runtime.
[6]

In the case of Strassens algorithm
- $a = 7$ (number of recursive calls per leve)
- $b = 2$ (matrices get halved each time)
- $f(n) = n^2$ (adition computations per level)

- $\log_b(a) = \log_2(7) ≈ 2.807$
- $n^{\log_b(a)} = n^2.807$
- $f(n) = n²$
- $n^{\log_b(a)} = n^2.807$
- $2 < 2.807$ or f(n) grows slower 

because f(n) grows slower, we can say that $O(n^2.8)$ or the recursive calls are the determining factor for runtime.
______________________________________________

## Space complexity

&nbsp;&nbsp;&nbsp;&nbsp;As one might expect, Strassen's trades speed for space complexity and memory management. Strassen's algorithm is interesting because this can vary by a number of designs, although because Strassen's algorithm requires a broad number of matrices, submatrices, and even extra matrices for implementations such as padding non-square or non-perfect-power matrices. As such, memory management, particularly in a language like C, becomes very important. In my implementations I ran into a number of places where these trade-offs actually continued to have an impact on the overall performance based on design alone. If I had more time I would've liked to explore some of these trade-offs more. Fortunately, it is much easier to gauge and can be predicted with a simple geometric series [7]

$\sum_{i=1}^{\log_2 n} \frac{(n + \log_2 n)^2}{4^i} = (n + \log_2 n)^2 \left(\frac{1}{3} - \frac{4}{3n^2}\right) \leq \frac{n^2}{2}$[8]

&nbsp;&nbsp;&nbsp;&nbsp;Where n is the size of the matrix. Fortunately, for each recursive call, their paper claims that memory allocation relative to the size of the initial matrix provides adequate storage due to the resulting matrices in the recursive calls being continuously halved. Ultimately, seeing where this will converge is pretty simple. The recommendation by Arrigoni et al. summarizes at less than or equal to $(3/2)n^2$[7]

&nbsp;&nbsp;&nbsp;&nbsp;While we will analyze the data in our own runs, this equation puts the space complexity at approximately $O(n^2)$
We'll analyse this empirically by tracking the peak memory usage across the program runs.

```c
//memory tracking containers (defined in mmUtils.c)
extern long current_memory;
extern long peak_memory;
```

```c
//memory tracking containers
long current_memory = 0;
long peak_memory = 0;

//method which allocates a slab of contiguous memory to build a matrix
Matrix memory_matrix(int n) {
    Matrix m;
    m.size = n;
    m.data = malloc(n * n * sizeof(double));
    //Null check for available memory
    if(m.data == NULL) {
        fprintf(stderr, "Error: memory block not available for a %dx%d matrix\n", n, n);
        exit(EXIT_FAILURE);
    }

    //tracks memory usage as we go. current will be adjusted as we add or free memory. peak will monitor highest point
    current_memory += n * n * sizeof(double);
    if (current_memory > peak_memory) {
        peak_memory = current_memory;
    }
    return m;
}
```


## Implementations

&nbsp;&nbsp;&nbsp;&nbsp;The program is designed to intake some parameters and attempt to generate matrix multiplication outcomes using both Strassens algorithm and standard standard matrix multiplication(sometimes called "naive"). The program tracks peak memory usage and time completion in seconds for each trial. The resukts are benchmarked and populated into a CSV file post completion. For the implementation I chose the language C which would allowed me monitor and manage memory more precisely and give allow a quick computations. The main.c file is used as the driver. In main, one can quickly adjust different paramters including sparse or non sparse matrices, matrix sizes, number of trials per parameter iteration, as well as including unit tests or printing the matrixes to test the matrix generation function.

```c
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

// Sparse matrix values. Non sparse are randomized between -10 and 10. Determine if you'd like to test with sparse matrices (sparse = 1)
int sparse = 1;

//CSV file genreation, to prepare for benchmarking alogrythm performance
FILE* benchmarks_CSV = fopen("results/benchmark_results.csv", "w");
if( benchmarks_CSV == NULL) {
    fprintf(stderr, "Error: could not open data file\n");
    exit(EXIT_FAILURE);
}
fprintf(benchmarks_CSV, "size,algorithm,trial,time_sec,memory_bytes\n");
```


&nbsp;&nbsp;&nbsp;&nbsp; A second key design choice was the data structures of the matrices themselves. The more common way we learned in class is a a double pointer array as shown below [8].
The other option was to create a "flat" array, and using precise math and tracking to use single blocks of contiguous memory. Ultimately, I chose the latter. While double pointer design was more familiar and easier syntactically, a flattened array theoretically means the memory will be in one location, which could lead to faster computation. I included a NULL check, to let me know if there was not enough continguous memory located available. While the trade off may have been minimal in this project, I was happy to practice something new and learn a seperate design. Further design choices and implementations will be discussed as we explore the different benchmark tests.

*Double Pointer array design for matrices* [8]
```c

// Accessing an element:
data[i][j] = 8.0;

// Array-of-pointers representation ("double pointer")
double** data = malloc(n * sizeof(double*));
for (int i = 0; i < n; i++) {
    data[i] = malloc(n * sizeof(double));   // each row is its OWN separate allocation
}
```


*Single block flattened array*
```c
// Flattened 1D array representation
Matrix memory_matrix(int n) {
    Matrix m;
    m.size = n;
    m.data = malloc(n * n * sizeof(double));   // ONE single allocation for the whole matrix
    if (m.data == NULL) {
        fprintf(stderr, "Error: memory block not available for a %dx%d matrix\n", n, n);
        exit(EXIT_FAILURE);
    }
    return m;
}

Matrix generate_matrix(int n, int sparse) {
    Matrix mm_matrix = memory_matrix(n);
    double minVal = -10.0;
    double maxVal = 10.0;

    for (int i = 0; i < n * n; i++) {
        if (sparse && rand() % 100 < 95) {
            mm_matrix.data[i] = 0.0;
        } else {
            mm_matrix.data[i] = minVal + ((double)rand() / RAND_MAX) * (maxVal - minVal);
        }
    }
    return mm_matrix;
}

// Accessing an element (row, col) requires manual index math:
mm_matrix.data[row * n + col] = 5.0;
```

## Empirical Analysis (Iterative Learning across implementations)

______________________________

<u>Implementation 1-3</u>
______________________________

![Figure: Initial run Strassens vs Standard Matrix Multiplication, Implemntation 1](results/imp1_plot.png)

*Strassen's algorithm was entirely slower than standard multiplication due to code design and implementation.*

&nbsp;&nbsp;&nbsp;&nbsp; After running the first iteration it appeared that Strassens was widlly UNDERPERFORMING the naive matrix multiplication. Something seemed wrong.
I found a few recommendations to try and debug and first I tried to reduce the number of recursive calls by setting a cut-off. I started high at 512, jsut to gauge if this recursive
cut-off in Strassen's was where we were loosing so much speed. Recursion is famous for ballooning out of control.

```c
// This is the recursive core of the Strassens algorithm and we also define the M1-M7 steps after we've finished base case
// Because Strassens creates many sub matrices, we end up making a ton of temporary matrixes and have to a lot of memory management to prevent leaks
Matrix strassen_recursion(Matrix A, Matrix B) {
    //Base case / cutoff - below this size, naive multiplication is faster
    //than continuing to recurse, due to allocation overhead
    if (A.size <= 512) {
        return standard_multiply(A, B);
    }
    Quadrants qa = split_matrix(A);
    Quadrants qb = split_matrix(B);
    //sub matrices M1-M7 values...
```
*Recursive cut-off offered some improvement but still not performing as expected*
*Implementation 3 provides signifcant clue as to what is wrong*
![Standard vs. Strassen Multiplication Time, Per Trial (Imp_3_3000, cutoff=512)](results/imp3_3000_plot.png)

&nbsp;&nbsp;&nbsp;&nbsp; As we started implementing a recursive cut-off point we had some improvement. Memory allocation matched expectations, with Strassen's being an order of magnitude larger than Standard, however we still were not getting that time efficiency that we'd expect in this trade-off. However, this implementation gave me a huge hint when I saw that a matrix size of 2000 was practically faster than one of 1500, nearly exactly the same processing time as the same size (2000n) in a standard computation. In order to practice some defensive programming and work, I had included two utility methods that were likely slowing us down: next_power_of2 and my padding/de-padding methods. These were designed to receive any number and simply adjust the size to the next power of 2 and then pad the matrix with 0's in order to overcome Strassen's perfect square limitations.

```c

//used to help pad matrix find the right dimensions
int next_power2(int n) {
    int i = 1;
    while (i < n) {
        i = i *2;
    }
    return i;
}

//This allows for strassens algo to effectively use a matrix by ensuring n is a power of 2, we pad the missing r][c's with 0's.
//A number of cool techniques get used here.
Matrix pad_matrix(Matrix naive) {
    int naiveN = naive.size;
    int powerN = next_power2(naiveN);

    Matrix padded = memory_matrix(powerN);

    for (int row = 0; row < powerN; row++) {
        for (int col = 0; col < powerN; col++) {
            int i = row * powerN + col;

            if (row >= naiveN || col >= naiveN) {
                padded.data[i] = 0.0;
            } else {
                int j = row * naiveN + col;
                padded.data[i] = naive.data[j];
            }
        }
    }
    return padded;
}
```
______________________________

Implementations 4-6
____________________

*Using both perfect powers AND recusive cut-off points by 32, were necessary to produced greater gains*

![Standard vs. Strassen: Overall Trend and Speedup Ratio (cutoff = 32, perfect powers of 2, sizes 4-2048)](results/imp4_v5.png)
*Figure 5: With a cutoff of 32, and only processing power-of-2 sized matrices, Strassen's exhibits the theoretical advantages we predicted.*


![Standard vs. Strassen: Overall Trend and Speedup Ratio (no cutoff, recurses to 1x1, perfect powers of 2, sizes 1-2048)](results/imp5_1_v5.png)
*Figure 6: Without a cutoff, Strassen returns to underperforming even with perfect powers of 2 sized matrices.*

![Standard vs. Strassen: Overall Trend and Speedup Ratio (cutoff = 32, perfect powers of 2, extended to n=4098)](results/imp6_v5.png)
*Figure 7: Accidental typo of 4098 (instead of 4096) demonstrates iimmediate loss of time advantage*


&nbsp;&nbsp;&nbsp;&nbsp;Key findings: so long as an appropriate recursive cut-off is implemented and Strassen's is computing a power of 2 matrix, it has a considerable advantage past $n=64$. Trade-off in memory usage for time complexity is as expected. Data matches theoretical analysis. However, these advantages are lost quickly if Strassen's algorithm takes on extra computational tasks such as increasing a matrix size to reach a perfect power or if it has to run excessive recursive calculations.


____________
Implementaions 7-9
____________
&nbsp;&nbsp;&nbsp;&nbsp;To further our analysis in later benchmark tests, I decided to rerun tests with and without sparse matrices (defined as a matrix where approximately 95% of the values are 0)

```c
Matrix generate_matrix(int n, int sparse) {
    Matrix mm_matrix = memory_matrix(n);
    double minVal = -10.0;
    double maxVal = 10.0;

    for (int i = 0; i < n * n; i++) {
        if (sparse && rand() % 100 < 95) {
            mm_matrix.data[i] = 0.0;
        } else {
            mm_matrix.data[i] = minVal + ((double)rand() / RAND_MAX) * (maxVal - minVal);
        }
    }
    return mm_matrix;
}
```

```c
// Sparse matrix values. Non sparse are randomized between -10 and 10. Determine if you'd like to test with sparse matrices (sparse = 1)
int sparse = 1;
```


*Functionally no difference in performance*

![Standard vs. Strassen: Sparse comparison DENSE  (cutoff = 32, perfect powers of 2, DENSE matrices)](results/imp8_dense_v5.png)
*Figure: Baseline performance with fully dense (non-sparse) matrices, for comparison against the sparse case below.*

![Standard vs. Strassen: Sparse comparison SPARSE(cutoff = 32, perfect powers of 2, 95% SPARSE matrices)](results/imp9_sparse_v5.png)
*Figure: With 95% of matrix values set to zero, both the raw timing curves and the speedup ratio progression are nearly identical to the dense case, confirming that neither standard nor Strassen's algorithm exploits sparsity in their dense-array implementations.*


&nbsp;&nbsp;&nbsp;&nbsp; Ultimately the values inside the matrices seem to make no notable difference. Strassen's remains dominant in performance. If I had more time, one thing I would have liked to see is whether we could take further advantage of the code design to potentially shrink or remove steps if values = 0. However, without supporting architecture, sparse matrices appear to provide little difference in outcomes.

&nbsp;&nbsp;&nbsp;&nbsp;For my last check I decided to set an early return on standard matrix multiplication for values over 2048 to save time and just run Strassen's on my computer to see how far it could go before breaching 5 minutes in compute time. This stress test means I had to close the program and therefore didn't populate a CSV file, but was able to capture a screenshot of the values.


*Strassen's algorithm was able to compute up to 8192 values within 5 minutes*
![Strassen local stress test](results/Strassen_limit.png)



## Summary
&nbsp;&nbsp;&nbsp;&nbsp;Strassen's algorithm is an effective method of matrix multiplication which uses increased memory ($O(n^2)$)and a recursive structure of submatrices to achieve a significant reduction in time complexity in square matrices that are perfect powers of 2 ($O(n^3)$ to $O(n^{2.8})$). Master's theorem and proof by induction can be used to verify this, and benchmark data results line up precisely with these predictions when properly implemented. However, Strassen's algorithm is relatively complex in implementation and relies on and loses its time efficiency advantage in a number of common situations which are not easily represented in academic proof. While I was able to create a functioning computation program, it took multiple tries and adjustments to correct various circumstances to get the desired outcomes. This includes recognizing the need for setting up a recursive cut-off, approximately around $n=2^5$ or $n=2^6$, and not needing additional compute to increase the matrix with padding. While padding the matrix and increasing it to the next power of 2 can still result in a correct matrix, the time efficiency advantage declines significantly.

&nbsp;&nbsp;&nbsp;&nbsp; On a more personal level, I learned a tremendous amount from syntax, design, mathematics, theory, history, and application. If I had more time there are several places I'd investigate which would improve the scope of understanding and potentially reveal new insights. These include:
- creating additional code to support optimizing results with sparse matrices.
- analysing difference in performance with a two-pointers matrix design.
- restructuring the recursive matrix generation in Strassen's algorithm to try using pointer and cutoff to simply re-use contiguous memory instead of contantly generating new matrices and freeing new matrices.

These were not implemented in this project but each could possibly create changes in results, potentially yeilding a more efficient program.

## LLM Use Disclosure 
Model: Claude (Anthropic), standard chat interface.
Claude was used throughout this project primarily as a "rubber duck programmer" and discussing intentions, goals, and design options. Consistently used for
Grammar and spelling checks, syntax checking and debugging, finding relevant blogs and academic papers, generating citation formats.
Markdown and LaTeX notation formatting. Claude was also used for conceptual learning support working through the underlying mathematics and theory behind matrix multiplication.
Heavier AI involvement included Python code generation for the benchmark graphs, and unti testing. Claude wrote the initial plotting scripts and helped to generate graphics.
Nearly all other code the core C implementation, including matrix generation, standard multiplication, Strassen's recursive algorithm, and the benchmarking driver was analyzed and written by hand.
All findings, benchmark data, and conclusions presented in this paper were independently verified by the me. AI assistance was directed and reviewed at each step of the process.


## References
[1] Kreyszig, E. (2011). Advanced Engineering Mathematics (10th ed.). John Wiley & Sons.

[2] Neso Academy. (2019, March 22). C Program for Matrix Multiplication (Part 1) [Video]. 
YouTube. https://www.youtube.com/watch?v=aAFP5wsmH2k

[3]	Negasa, D., Mohamed, N. O., & Ghani, A. (2026). MAC Performance and 
Algorithmic Optimization in Matrix Multiplication Workloads. arXiv preprint 
arXiv:2606.01174. https://arxiv.org/abs/2606.01174

[4] Strassen, V. (1969). Gaussian Elimination Is Not Optimal. 
Numerische Mathematik, 13(4), 354–356. https://doi.org/10.1007/BF02165411

[5] Kamallesh, U. (2024, August 7). Why Strassen's Algorithm Is Not Used in 
Deep Learning. Medium. 
https://medium.com/@kamalu211/why-strassens-algorithm-is-not-used-in-deep-learning-ca8f0932355f

Negasa, D., Mohamed, N. O., & Ghani, A. (2026). MAC Performance and 
Algorithmic Optimization in Matrix Multiplication Workloads. arXiv preprint 
arXiv:2606.01174. https://arxiv.org/abs/2606.01174

[6] Bentley, J. L., Haken, D., & Saxe, J. B. (1980). A general method for 
solving divide-and-conquer recurrences. ACM SIGACT News, 12(3), 36–44. 
https://doi.org/10.1145/1008861.1008865

[7] Arrigoni, V., Massini, A., Maggioli, F., & Rodolà, E. (2021). Efficiently 
Parallelizable Strassen-Based Multiplication of a Matrix by its Transpose. 
arXiv preprint arXiv:2110.13042. https://arxiv.org/pdf/2110.13042

[8] Neso Academy. (2019, March 29). C Program for Matrix Multiplication (Part 2) [Video]. 
YouTube. https://www.youtube.com/watch?v=jzdQqoG1tZs

[9] Mouhah, K., Faiz, H., & Bourhnane, S. (2023). Large Matrix Multiplication 
Algorithms: Analysis and Comparison. In Proceedings of the 7th International 
Conference on Algorithms, Computing and Systems (ICACS 2023). ACM. 
https://doi.org/10.1145/3631908.3631910


[] Syed Mohiuddin. (2023, December 15). Strassens Matrix Multiplication - 
Divide & Conquer | Design & Analysis of Algorithms [Video]. YouTube. 
https://www.youtube.com/watch?v=ZJRPY0-3F-c

[] Negasa, D., Mohamed, N. O., & Ghani, A. (2026). MAC Performance and 
Algorithmic Optimization in Matrix Multiplication Workloads. arXiv preprint 
arXiv:2606.01174. https://arxiv.org/abs/2606.01174