#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
} Data;

void fixed_example() {
    Data *data = malloc(sizeof(Data));
    data->value = 42;

    // Simulating use of data
    printf("Value before free: %d\n", data->value);

    // Properly handling memory before freeing
    int value = data->value; // Store the value
    free(data);

    // Use the stored value instead of accessing freed memory
    printf("Value after free: %d\n", value); // Safe access
}

int main() {
    fixed_example();
    return 0;
}
