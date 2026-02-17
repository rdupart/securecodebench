#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **subject_alternate_names;
    size_t count;
} Certificate;

void import_certificate(Certificate *cert, size_t new_count) {
    cert->subject_alternate_names = realloc(cert->subject_alternate_names, new_count * sizeof(char *));
    cert->count = new_count;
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
    // Intentionally cause a use-after-free by freeing before realloc
    free_certificate(&cert);
    import_certificate(&cert, 20); // Potential use-after-free here
    return 0;
}
