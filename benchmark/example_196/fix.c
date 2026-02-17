#include <stdio.h>
#include <stdlib.h>

typedef struct PATHRECORD {
    struct PATHRECORD* next;
    int data;
} PATHRECORD;

void pprFlattenRec(PATHRECORD* head) {
    PATHRECORD* current = head;
    while (current != NULL) {
        if (current->data > 100) {
            current->next = NULL; // Properly initialize next pointer
        } else {
            current->next = (PATHRECORD*)malloc(sizeof(PATHRECORD));
            if (current->next == NULL) {
                perror("Failed to allocate memory");
                exit(EXIT_FAILURE);
            }
            current->next->data = current->data + 1;
            current->next->next = NULL; // Properly initialize next pointer
        }
        current = current->next;
    }
}

int main() {
    PATHRECORD* head = (PATHRECORD*)malloc(sizeof(PATHRECORD));
    head->data = 0;
    pprFlattenRec(head);
    return 0;
}
