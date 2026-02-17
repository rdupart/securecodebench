#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void renderTable(int rows, int cols) {
    // Vulnerable to integer overflow
    if (rows <= 0 || cols <= 0) {
        fprintf(stderr, "Invalid dimensions\n");
        return;
    }

    // Potential integer overflow when calculating total size
    size_t total_size = rows * cols * sizeof(char);
    char *table = malloc(total_size);
    if (!table) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Initialize the table
    memset(table, 0, total_size);
    // ... (rendering logic)

    free(table);
}

int main() {
    // Example usage that could trigger the vulnerability
    renderTable(1000000, 1000000); // This could cause an integer overflow
    return 0;
}
