#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char *data;
    struct Node *next;
} Node;

void free_node(Node *node) {
    free(node->data);
    free(node);
}

void process_nodes(Node *head) {
    Node *current = head;
    while (current != NULL) {
        if (current->data) {
            printf("%s\n", current->data);
            free_node(current); // Vulnerable line
        }
        current = current->next; // This will access freed memory
    }
}

int main() {
    Node *head = malloc(sizeof(Node));
    head->data = strdup("Hello");
    head->next = malloc(sizeof(Node));
    head->next->data = strdup("World");
    head->next->next = NULL;

    process_nodes(head); // Trigger the vulnerability

    return 0;
}
