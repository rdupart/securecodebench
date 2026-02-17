#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
} MyStruct;

void process_data(MyStruct *s) {
    if (s == NULL || s->data == NULL) {
        fprintf(stderr, "Error: NULL pointer dereference attempt.\n");
        return; // Safely handle the NULL pointer
    }
    printf("Processing data: %d\n", *(s->data));
}

int main() {
    MyStruct *s = NULL; // Simulating a NULL pointer
    process_data(s);   // This should trigger the error message
    return 0;
}
