#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *data;
} Resource;

void processResource(Resource *res) {
    if (res) {
        free(res->data); // First free
        free(res->data); // Second free, triggers vulnerability
    }
}

int main() {
    Resource *res = malloc(sizeof(Resource));
    res->data = malloc(100);
    processResource(res);
    free(res); // Freeing the resource itself
    return 0; // This should be tested for crashes or unexpected behavior
}
