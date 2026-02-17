#include <stdio.h>
#include <stdlib.h>

typedef struct {
    float a[3][3];
} Matrix;

typedef struct {
    Matrix *matrix;
} Transform;

void applyTransform(Transform *t) {
    if (t->matrix) {
        printf("Applying transform with matrix values: %f\n", t->matrix->a[0][0]);
    } else {
        printf("Transform matrix is not valid!\n");
    }
}

void freeTransform(Transform *t) {
    free(t->matrix);
    t->matrix = NULL; // Prevents use-after-free
}

int main() {
    Transform *t = malloc(sizeof(Transform));
    t->matrix = malloc(sizeof(Matrix));
    t->matrix->a[0][0] = 1.0f;

    // Freeing the transform object
    freeTransform(t);

    // Safe: applyTransform checks if the matrix is valid
    applyTransform(t);

    free(t);
    return 0;
}
