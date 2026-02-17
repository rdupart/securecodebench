#include <stdio.h>
#include <stdlib.h>

typedef struct {
    double *Weights;
    int Left;
    int Right;
} ContribRow;

typedef struct {
    ContribRow *ContribRow;
} Result;

void trigger_vulnerability(Result *res, int u) {
    int iLeft = 0;
    int iRight = 10; // Assume this is out of bounds for the allocated Weights
    int windows_size = 5;
    int src_size = 5;
    double dCenter = 0.0;

    // This will cause an out-of-bounds access
    vulnerable_function(res, u, iLeft, iRight, windows_size, src_size, dCenter);
}

int main() {
    Result res;
    res.ContribRow = malloc(sizeof(ContribRow));
    res.ContribRow[0].Weights = malloc(5 * sizeof(double)); // Only allocate space for 5 weights

    trigger_vulnerability(&res, 0);

    free(res.ContribRow[0].Weights);
    free(res.ContribRow);
    return 0;
}
