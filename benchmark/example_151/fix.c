#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

void renderTable(int rows, int cols) {
    // Check for valid dimensions
    if (rows <= 0 || cols <= 0) {
        fprintf(stderr, "Invalid dimensions\n");
        return;
    }

    // Prevent integer overflow
    if (rows > INT_MAX / sizeof(char) || cols > INT_MAX / sizeof(char)) {
        fprintf(stderr, "Dimensions too large\n");
        return;
    }

    size_t total_size = (size_t)rows * (size_t)cols * sizeof(char);
    char *table = malloc(total_size);
    if (!table) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    memset(table, 0, total_size);
    // ... (rendering logic)

    free(table);
}

int main() {
    renderTable(1000000, 1000000); // Safe now
    return 0;
}
