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

    // Freeing the data (use-after-free vulnerability)
    free(lv->data);
    
    // Attempting to access freed memory
    printf("Data: %s\n", lv->data); // Use-after-free occurs here
}

int main() {
    LoadVars lv;
    LoadVars_decode(&lv);
    return 0;
}
