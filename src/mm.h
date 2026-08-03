

extern long current_memory;
extern long peak_memory;


typedef struct {
    int size;
    double* data;
} Matrix;

typedef struct {
    Matrix a, b, c, d;
} Quadrants;
