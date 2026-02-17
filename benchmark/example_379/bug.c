#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct {
    char *data;
} SLPDKnownDA;

void SLPDKnownDAAdd(SLPDKnownDA *da, const char *new_data) {
    if (da->data) {
        free(da->data);  // Potential double free vulnerability
    }
    da->data = malloc(strlen(new_data) + 1);
    if (da->data) {
        strcpy(da->data, new_data);
    }
    // Simulating a condition where da->data might be freed again
    if (some_condition) {
        free(da->data);  // Double free if some_condition is true
        da->data = NULL;
    }
}

int main() {
    SLPDKnownDA da = { NULL };
    SLPDKnownDAAdd(&da, "example data");
    return 0;
}
