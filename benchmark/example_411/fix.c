#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_request(const char *param) {
    char query[256];

    // Properly handle NULL values in parameters
    if (param == NULL || strcmp(param, "[nil]") == 0) {
        // Prevents bypassing intended restrictions
        snprintf(query, sizeof(query), "SELECT * FROM users WHERE id IS NULL");
    } else {
        snprintf(query, sizeof(query), "SELECT * FROM users WHERE id = '%s'", param);
    }
    
    // Simulate executing the query
    printf("Executing query: %s\n", query);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <param>\n", argv[0]);
        return 1;
    }
    process_request(argv[1]);
    return 0;
}
