#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void BufferSubData(int size, const float *data);

int main() {
    float data[10] = {0.0f};
    // This will trigger the vulnerability
    BufferSubData(20, data);
    return 0;
}
