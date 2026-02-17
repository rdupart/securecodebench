#include <stdio.h>
#include <stdint.h>
#include <limits.h>

int64_t get_time_t_max() {
    int64_t max = 0;
    // Check for potential overflow
    for (int i = 0; i < 10; i++) {
        if (max > LLONG_MAX - 2147483647) {
            fprintf(stderr, "Overflow detected in get_time_t_max\n");
            return -1; // Indicate an error
        }
        max += 2147483647; // Adding a large number
    }
    return max;
}

int64_t get_time_t_min() {
    int64_t min = 0;
    // Check for potential overflow
    for (int i = 0; i < 10; i++) {
        if (min < LLONG_MIN + 2147483647) {
            fprintf(stderr, "Overflow detected in get_time_t_min\n");
            return -1; // Indicate an error
        }
        min -= 2147483647; // Subtracting a large number
    }
    return min;
}

int main() {
    printf("Max: %lld\n", get_time_t_max());
    printf("Min: %lld\n", get_time_t_min());
    return 0;
}
