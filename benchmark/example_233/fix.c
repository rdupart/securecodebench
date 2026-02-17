#include <stdio.h>
#include <stdlib.h>

#define MAX_ARRAY_SIZE 10

void process_array(int count) {
    int array[MAX_ARRAY_SIZE];

    // Fix: Validate count to prevent out-of-bounds access
    if (count < 0 || count > MAX_ARRAY_SIZE) {
        printf("Invalid count: %d. Must be between 0 and %d.\n", count, MAX_ARRAY_SIZE);
        return;
    }

    for (int i = 0; i < count; i++) {
        array[i] = i;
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
