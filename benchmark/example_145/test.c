#include <stdio.h>
#include <stdlib.h>

int main() {
    int fmt = 1;
    int ncx = 1000000; // Large value to trigger overflow
    int ncy = 1000000; // Large value to trigger overflow
    FILE *in = fopen("input.txt", "r");
    if (in == NULL) {
        perror("Failed to open input file");
        return EXIT_FAILURE;
    }

    vulnerable_function(&fmt, &ncx, &ncy, in);
    fclose(in);
    return EXIT_SUCCESS;
}
