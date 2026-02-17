#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
} Resource;

void use_after_free_example() {
    Resource *res = (Resource *)malloc(sizeof(Resource));
    res->data = (int *)malloc(sizeof(int));
    *res->data = 42;

    // Free the resource
    free(res->data);
    
    // Use after free: accessing freed memory
    printf("Value: %d\n", *res->data); // Vulnerable line

    // Free the resource structure itself
    free(res);
}

int main() {
    use_after_free_example();
    return 0;
}
