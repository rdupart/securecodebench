#include <stdio.h>
#include <stdlib.h>

void setrow(unsigned char *src, int width, int height, int row);

int main() {
    unsigned char *data = (unsigned char *)malloc(100); // Example data
    // This should trigger the vulnerability
    setrow(data, 10, 10, 15); // Out of bounds access
    free(data);
    return 0;
}
