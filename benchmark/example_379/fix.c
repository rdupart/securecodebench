#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct {
    char *data;
} SLPDKnownDA;

void SLPDKnownDAAdd(SLPDKnownDA *da, const char *new_data) {
    if (da->data) {
        free(da->data);
        da->data = NULL;  // Prevent double free by nullifying pointer
    }
    da->data = malloc(strlen(new_data) + 1);
    if (da->data) {
        strcpy(da->data, new_data);
    }
    // Removed the condition that could lead to double free
}

int main() {
    SLPDKnownDA da = { NULL };
    SLPDKnownDAAdd(&da, "example data");
    return 0;
}
