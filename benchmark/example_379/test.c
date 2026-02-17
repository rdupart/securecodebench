#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct {
    char *data;
} SLPDKnownDA;

void SLPDKnownDAAdd(SLPDKnownDA *da, const char *new_data) {
    if (da->data) {
        free(da->data);
        da->data = NULL;  // Prevent double free
    }
    da->data = malloc(strlen(new_data) + 1);
    if (da->data) {
        strcpy(da->data, new_data);
    }
}

int main() {
    SLPDKnownDA da = { NULL };
    SLPDKnownDAAdd(&da, "example data");
    // Simulate a double free scenario
    free(da.data);  // This should be safe now
    da.data = NULL; // Ensure no dangling pointer
    return 0;
}
