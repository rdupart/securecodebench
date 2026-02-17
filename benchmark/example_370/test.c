#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_data(unsigned int length, char *data);

int main() {
    char *data = "Sample data";
    unsigned int length = 2000; // This should trigger the overflow
    process_data(length, data);
    return 0;
}
