#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} LoadVars;

void LoadVars_decode(LoadVars *lv) {
    lv->data = (char *)malloc(100);
    strcpy(lv->data, "Sensitive Data");
    free(lv->data); // Vulnerable line
    printf("Data: %s\n", lv->data); // Trigger use-after-free
}

int main() {
    LoadVars lv;
    LoadVars_decode(&lv);
    return 0;
}
