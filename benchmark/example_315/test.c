#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_data(unsigned int length, char *data);

int main() {
    char *input_data = "Example data";
    unsigned int length = 1000000000; // Simulating a large length to trigger overflow
    process_data(length, input_data);
    return 0;
}
