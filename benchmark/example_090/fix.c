#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    struct Node* next;
    int ref_count;
} Node;

void delete_node(Node* node) {
    if (node->ref_count > 0) {
        node->ref_count--;
    }
    if (node->ref_count == 0) {
        free(node);
    }
}

void clone_attribute(Node* node) {
    if (node == NULL) return;
    
    Node* new_node = malloc(sizeof(Node));
    new_node->ref_count = 1;
    new_node->next = node->next;

    // Increase reference count before deletion
    node->ref_count++;
    
    // Safe to delete the original node
    delete_node(node); // No use-after-free here

    // Do not access node after it's been freed
    // printf("Node ref count: %d\n", node->ref_count); // Removed to prevent use-after-free
}

int main() {
    Node* node = malloc(sizeof(Node));
    node->ref_count = 1;
    node->next = NULL;

    clone_attribute(node);
    return 0;
}
