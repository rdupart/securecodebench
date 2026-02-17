#include <stdio.h>
#include <stdlib.h>

typedef struct PATHRECORD {
    struct PATHRECORD* next;
    int data;
} PATHRECORD;

void pprFlattenRec(PATHRECORD* head);

int main() {
    PATHRECORD* head = (PATHRECORD*)malloc(sizeof(PATHRECORD));
    head->data = 0;
    // Triggering the vulnerability by creating a long chain
    for (int i = 0; i < 200; i++) {
        pprFlattenRec(head);
    }
    free(head);
    return 0;
}
