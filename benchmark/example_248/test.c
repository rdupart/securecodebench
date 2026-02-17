#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
} Data;

void trigger_vulnerability() {
    Data *data = malloc(sizeof(Data));
    data->value = 42;

    // Freeing the memory
    free(data);

    // Triggering the use-after-free vulnerability
    printf("Triggering vulnerability: %d\n", data->value); // Undefined behavior
}

int main() {
    trigger_vulnerability();
    return 0;
}
