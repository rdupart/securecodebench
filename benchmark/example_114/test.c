#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Object;

void actionCallMethod(Object *obj) {
    if (obj->data) {
        printf("Data: %s\n", obj->data);
        free(obj->data); // Vulnerability point
    }
}

void test_case() {
    Object *obj = (Object *)malloc(sizeof(Object));
    obj->data = strdup("Test Data");

    actionCallMethod(obj); // First call, data is freed

    // Attempt to access freed memory
    printf("After free: %s\n", obj->data); // This should trigger the vulnerability
    free(obj); // Freeing the object itself
}

int main() {
    test_case();
    return 0;
}
