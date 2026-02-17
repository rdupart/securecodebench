#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
} Resource;

void trigger_vulnerability() {
    Resource *res = (Resource *)malloc(sizeof(Resource));
    res->data = (int *)malloc(sizeof(int));
    *res->data = 42;

    // Free the resource
    free(res->data);
    
    // This line triggers the use-after-free vulnerability
    printf("Value: %d\n", *res->data); // Vulnerable line

    // Free the resource structure itself
    free(res);
}

int main() {
    trigger_vulnerability();
    return 0;
}
