#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} LoadVars;

void LoadVars_decode(LoadVars *lv) {
    // Simulate loading data
    lv->data = (char *)malloc(100);
    strcpy(lv->data, "Sensitive Data");

    // Properly handle the data without freeing it prematurely
    printf("Data: %s\n", lv->data);

    // Free the data after usage
    free(lv->data);
    lv->data = NULL; // Avoid dangling pointer
}

int main() {
    LoadVars lv;
    LoadVars_decode(&lv);
    return 0;
}
