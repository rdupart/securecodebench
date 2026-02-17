#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void CmdKeywords(const char *keywords) {
    char buffer[256];
    // Fixed: Use a safe format string
    snprintf(buffer, sizeof(buffer), "%s", keywords);
    printf("%s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <keywords>\n", argv[0]);
        return 1;
    }
    CmdKeywords(argv[1]);
    return 0;
}
