#include <stdio.h>
#include <stdlib.h>

#define MAX_ARRAY_SIZE 10

void process_array(int count) {
    int array[MAX_ARRAY_SIZE];

    // Vulnerability: count is not validated, leading to out-of-bounds access
    for (int i = 0; i < count; i++) {
        array[i] = i; // Potential buffer overflow if count > MAX_ARRAY_SIZE
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <count>\n", argv[0]);
        return 1;
    }
    int count = atoi(argv[1]);
    process_array(count);
    return 0;
}
