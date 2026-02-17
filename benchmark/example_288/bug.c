#include <stdio.h>
#include <stdint.h>

int64_t get_time_t_max() {
    int64_t max = 0;
    // Simulating an integer overflow vulnerability
    for (int i = 0; i < 10; i++) {
        max += 2147483647; // Adding a large number
    }
    return max;
}

int64_t get_time_t_min() {
    int64_t min = 0;
    // Simulating an integer overflow vulnerability
    for (int i = 0; i < 10; i++) {
        min -= 2147483647; // Subtracting a large number
    }
    return min;
}

int main() {
    printf("Max: %lld\n", get_time_t_max());
    printf("Min: %lld\n", get_time_t_min());
    return 0;
}
