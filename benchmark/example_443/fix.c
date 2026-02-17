#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void fixed_function(const char* fill_string, int width, int precision, int scientific, int shortest) {
    if (scientific && shortest) {
        fprintf(stderr, "Cannot select both scientific and shortest notation\n");
        return;
    }

    char format_[100] = "%";
    if (!fill_string || strlen(fill_string) == 0) {
        // No fill string provided
    } else {
        switch (fill_string[0]) {
            case ' ':
            case '+':
            case '-':
            case '0':
            case '#':
                snprintf(format_ + strlen(format_), sizeof(format_) - strlen(format_), "%s", fill_string);
                break;
            default:
                fprintf(stderr, "Fill argument not supported: \"%s\"\n", fill_string);
                return;
        }
    }
    if (width > -1) {
        snprintf(format_ + strlen(format_), sizeof(format_) - strlen(format_), "%d", width);
    }
    if (precision > -1) {
        snprintf(format_ + strlen(format_), sizeof(format_) - strlen(format_), ".%d", precision);
    }
    printf("Format: %s\n", format_);
}

int main() {
    fixed_function("0", 10, 2, 0, 0);
    return 0;
}
