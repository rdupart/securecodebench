#include <stdio.h>
#include <stdlib.h>

int main() {
    // Test case that triggers the vulnerability
    // This will cause an integer overflow
    char *args[] = {"program_name", "1073741824"}; // 2^30
    int argc = 2;
    
    // Simulate command line argument passing
    int data = atoi(args[1]);
    process_data(data); // Call the vulnerable function
    return 0;
}
