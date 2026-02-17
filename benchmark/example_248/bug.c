#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
} Data;

void use_after_free_example() {
    Data *data = malloc(sizeof(Data));
    data->value = 42;

    // Simulating use of data
    printf("Value before free: %d\n", data->value);

    // Freeing the memory
    free(data);

    // Use-after-free vulnerability: accessing freed memory
    printf("Value after free: %d\n", data->value); // Undefined behavior
}

int main() {
    use_after_free_example();
    return 0;
}
