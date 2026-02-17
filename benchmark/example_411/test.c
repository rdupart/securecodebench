#include <stdio.h>
#include <stdlib.h>

void process_request(const char *param) {
    char query[256];
    if (strcmp(param, "[nil]") == 0) {
        snprintf(query, sizeof(query), "SELECT * FROM users WHERE id IS NULL");
    } else {
        snprintf(query, sizeof(query), "SELECT * FROM users WHERE id = '%s'", param);
    }
    printf("Executing query: %s\n", query);
}

int main() {
    // Test case that triggers the vulnerability
    process_request("[nil]"); // This should trigger the vulnerable behavior
    return 0;
}
