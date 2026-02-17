#include <stdio.h>
#include <stdlib.h>

int main() {
    struct qce_request req;
    req.input_length = INT_MAX; // Set to maximum integer value to trigger overflow

    int result = qce_process_request(&req);
    if (result < 0) {
        printf("Error: %d\n", result);
    } else {
        printf("Request processed successfully.\n");
    }

    return 0;
}
