#include <stdio.h>
#include <stdlib.h>

void ff_dwt_decode(int levels, int *data, int data_size) {
    if (levels < 1) {
        return; // No decomposition levels
    }

    int *output = malloc(data_size * sizeof(int));
    if (!output) {
        return; // Memory allocation failed
    }

    // Vulnerable code: does not validate levels against data_size
    for (int i = 0; i < data_size; i++) {
        output[i] = data[i]; // Potential out-of-bounds access
        for (int j = 0; j < levels; j++) {
            output[i] += data[i]; // Unsafe access if levels too high
        }
    }

    free(output);
}

int main() {
    int data[] = {1, 2, 3, 4, 5};
    ff_dwt_decode(10, data, 5); // This could cause an out-of-bounds access
    return 0;
}
