#include <stdio.h>
#include <stdlib.h>

void ff_dwt_decode(int levels, int *data, int data_size) {
    if (levels < 1 || levels > data_size) {
        return; // Validate levels against data_size
    }

    int *output = malloc(data_size * sizeof(int));
    if (!output) {
        return; // Memory allocation failed
    }

    for (int i = 0; i < data_size; i++) {
        output[i] = data[i];
        for (int j = 0; j < levels; j++) {
            output[i] += data[i]; // Safe access now
        }
    }

    free(output);
}

int main() {
    int data[] = {1, 2, 3, 4, 5};
    ff_dwt_decode(3, data, 5); // Valid call
    return 0;
}
