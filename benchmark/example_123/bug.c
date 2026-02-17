#include <stdio.h>
#include <stdlib.h>

typedef struct {
    float a[3][3];
} Matrix;

typedef struct {
    Matrix *matrix;
} Transform;

void applyTransform(Transform *t) {
    // Simulating a callback that uses the matrix
    printf("Applying transform with matrix values: %f\n", t->matrix->a[0][0]);
}

void freeTransform(Transform *t) {
    free(t->matrix);
    t->matrix = NULL; // Simulating a use-after-free vulnerability
}

int main() {
    Transform *t = malloc(sizeof(Transform));
    t->matrix = malloc(sizeof(Matrix));
    t->matrix->a[0][0] = 1.0f;

    // Freeing the transform object
    freeTransform(t);

    // Use after free: calling applyTransform after the matrix has been freed
    applyTransform(t);

    free(t);
    return 0;
}
