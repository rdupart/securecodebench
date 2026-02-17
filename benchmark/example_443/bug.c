#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void vulnerable_function(const char* fill_string, int width, int precision, int scientific, int shortest) {
    if (scientific && shortest) {
        fprintf(stderr, "Cannot select both scientific and shortest notation\n");
        return;
    }

    char format_[100] = "%";
    if (width > -1) {
        // Vulnerability: uncontrolled format string
        snprintf(format_ + strlen(format_), sizeof(format_) - strlen(format_), "%s%d", fill_string, width);
    }
    if (precision > -1) {
        snprintf(format_ + strlen(format_), sizeof(format_) - strlen(format_), ".%d", precision);
    }
    printf("Format: %s\n", format_);
}

int main() {
    vulnerable_function("%s", 10, 2, 0, 0);
    return 0;
}
