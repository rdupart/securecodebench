#include <stdlib.h>
#include <stdio.h>

typedef struct plist_node {
    int type;
    struct plist_node *next;
    char *key;
} plist_node;

void plist_free_data(plist_node *node) {
    if (node->type == 1) { // Assuming type 1 is PLIST_KEY
        free(node->key); // Potential use-after-free if node is reused after this
    }
    free(node); // Freeing the node itself
}

int main() {
    plist_node *node = malloc(sizeof(plist_node));
    node->type = 1; // PLIST_KEY
    node->key = malloc(10);
    snprintf(node->key, 10, "testkey");

    plist_free_data(node); // Vulnerable call

    // Potentially dangerous use of node after free
    printf("Node key: %s\n", node->key); // Use-after-free vulnerability

    return 0;
}
