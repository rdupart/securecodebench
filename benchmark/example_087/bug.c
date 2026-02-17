#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Object;

void use_after_free_example() {
    Object *obj = malloc(sizeof(Object));
    obj->data = malloc(100);
    strcpy(obj->data, "Hello, World!");

    // Free the object but still use its data
    free(obj->data);
    printf("%s\n", obj->data); // Use-after-free vulnerability

    free(obj); // Double free if not careful
}

int main() {
    use_after_free_example();
    return 0;
}
