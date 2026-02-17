#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **subject_alternate_names;
    size_t count;
} Certificate;

void import_certificate(Certificate *cert, size_t new_count) {
    // Vulnerable realloc without checking for NULL
    cert->subject_alternate_names = realloc(cert->subject_alternate_names, new_count * sizeof(char *));
    if (cert->subject_alternate_names == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    cert->count = new_count;

    // Simulate populating the subject alternate names
    for (size_t i = 0; i < new_count; i++) {
        cert->subject_alternate_names[i] = strdup("example.com");
    }
}

void free_certificate(Certificate *cert) {
    for (size_t i = 0; i < cert->count; i++) {
        free(cert->subject_alternate_names[i]);
    }
    free(cert->subject_alternate_names);
}

int main() {
    Certificate cert = {NULL, 0};
    import_certificate(&cert, 10);
    free_certificate(&cert);
    return 0;
}
