#include <stdlib.h>
#include <stdio.h>

typedef struct plist_node {
    int type;
    struct plist_node *next;
    char *key;
} plist_node;

void plist_free_data(plist_node *node);

int main() {
    plist_node *node = malloc(sizeof(plist_node));
    node->type = 1; // PLIST_KEY
    node->key = malloc(10);
    snprintf(node->key, 10, "testkey");

    plist_free_data(node); // Call to free data

    // Attempt to access freed memory
    printf("Node key: %s\n", node->key); // This should cause a crash

    return 0;
}
