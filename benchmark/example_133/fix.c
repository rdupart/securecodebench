#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *data;
} Resource;

void processResource(Resource *res) {
    if (res) {
        free(res->data); // First free
        res->data = NULL; // Prevent double free
        // Some processing that does not lead to a double free
    }
}

int main() {
    Resource *res = malloc(sizeof(Resource));
    res->data = malloc(100);
    processResource(res);
    free(res->data); // Freeing the resource data safely
    free(res); // Freeing the resource itself
    return 0;
}
