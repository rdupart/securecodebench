#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void Sp_replace_regexp(const char *input, const char *pattern, const char *replacement);

int main() {
    const char *input = "abcde";
    const char *pattern = "cd";
    const char *replacement = "longer_replacement_string"; // This could trigger the vulnerability
    Sp_replace_regexp(input, pattern, replacement);
    return 0;
}
