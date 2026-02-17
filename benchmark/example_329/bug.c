#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
} MyStruct;

void process_data(MyStruct *s) {
    // Vulnerable to NULL pointer dereference if s is NULL
    printf("Processing data: %d\n", *(s->data)); // Potential NULL dereference
}

int main() {
    MyStruct *s = NULL; // Simulating a NULL pointer
    process_data(s);   // This will cause a NULL pointer dereference
    return 0;
}
