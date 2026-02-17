#include <stdio.h>
#include <limits.h>

int main() {
    // This test case simulates an integer overflow scenario
    int log_length = INT_MAX; // This should trigger the overflow
    const char *log_data = "Debug log data";
    process_debug_log_event(log_length, log_data); // Call the vulnerable function
    return 0;
}
