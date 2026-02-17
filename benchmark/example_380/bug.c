#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *data;
} Hunk;

void another_hunk(Hunk *hunk) {
    if (hunk->data) {
        free(hunk->data);
        // Double free vulnerability
        free(hunk->data);
    }
}

int main() {
    Hunk *hunk = malloc(sizeof(Hunk));
    hunk->data = malloc(100);
    another_hunk(hunk);
    free(hunk);
    return 0;
}
