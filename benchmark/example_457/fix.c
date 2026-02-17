#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcre.h>

void execute_regex(const char *pattern) {
    const char *error;
    int erroffset;
    pcre *re;
    int ovector[30];

    // Check for subroutine calls and prevent integer overflow
    if (strstr(pattern, "(?") != NULL) {
        fprintf(stderr, "Invalid pattern: subroutine calls are not allowed.\n");
        return;
    }

    // Compile the regular expression
    re = pcre_compile(pattern, 0, &error, &erroffset, NULL);
    if (re == NULL) {
        fprintf(stderr, "PCRE compilation failed at offset %d: %s\n", erroffset, error);
        return;
    }

    // Execute the regular expression
    int rc = pcre_exec(re, NULL, "test string", strlen("test string"), 0, 0, ovector, 30);
    if (rc < 0) {
        fprintf(stderr, "PCRE execution failed: %d\n", rc);
    }

    pcre_free(re);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <regex>\n", argv[0]);
        return 1;
    }
    execute_regex(argv[1]);
    return 0;
}
