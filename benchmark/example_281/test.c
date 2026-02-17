#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct kiocb {
    void *ki_buf;
    size_t ki_left;
    size_t ki_nbytes;
};

void example_function(struct kiocb *kiocb) {
    // Simulating a vulnerable scenario
    kiocb->ki_nbytes = SIZE_MAX; // Large value to trigger overflow
    kiocb->ki_left = 1;
    // Vulnerable code that could lead to an overflow
    kiocb->ki_nbytes += kiocb->ki_left; // Potential overflow here
}

int main() {
    struct kiocb kiocb;
    kiocb.ki_buf = malloc(1024);
    kiocb.ki_left = 1024;
    example_function(&kiocb);
    printf("ki_nbytes: %zu\n", kiocb.ki_nbytes);
    free(kiocb.ki_buf);
    return 0;
}
