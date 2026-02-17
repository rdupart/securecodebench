#include <stdio.h>
#include <stdlib.h>

void process_cab_file(const char *filename) {
    if (filename == NULL || strlen(filename) == 0) {
        printf("Processing file: %s\n", filename); // Vulnerable line
    }
}

int main() {
    // Triggering the vulnerability with a NULL pointer
    process_cab_file(NULL);
    return 0;
}
