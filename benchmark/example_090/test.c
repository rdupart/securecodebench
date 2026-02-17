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
    
    // Simulate deletion of the original node
    delete_node(node); // Vulnerable line

    // Accessing node after it's been freed
    printf("Node ref count: %d\n", node->ref_count); // Trigger use-after-free
}

int main() {
    Node* node = malloc(sizeof(Node));
    node->ref_count = 1;
    node->next = NULL;

    clone_attribute(node); // This will trigger the vulnerability
    return 0;
}
