#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int type;
} dns_query;

void process_dns_response(dns_query *query, char *response) {
    if (query == NULL || query->name == NULL) {
        printf("Query or query name is NULL, aborting processing.\n");
        return;
    }

    if (strcmp(response, "valid_response") == 0) {
        printf("Processing valid response for %s\n", query->name);
    } else {
        printf("Invalid response, cannot dereference query->name.\n");
    }
}

int main() {
    dns_query *query = NULL; // Simulating a case where query is not initialized
    process_dns_response(query, "invalid_response"); // This should trigger the vulnerability
    return 0;
}
