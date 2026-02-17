#include <stdio.h>
#include <stdint.h>

int64_t get_time_t_max();
int64_t get_time_t_min();

int main() {
    // This test case will trigger the overflow in the original vulnerable code
    printf("Triggering overflow...\n");
    int64_t result_max = get_time_t_max();
    int64_t result_min = get_time_t_min();
    printf("Max: %lld\n", result_max);
    printf("Min: %lld\n", result_min);
    return 0;
}
