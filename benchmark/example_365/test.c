#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void jsC_dumpfunction(const char *name, const char *data) {
    char buffer[128];
    strcpy(buffer, data); // Vulnerable line
    printf("Function Name: %s\n", name);
    printf("Data: %s\n", buffer);
}

int main() {
    const char *function_name = "exampleFunction";
    const char *malicious_data = "This is a very long string that exceeds the buffer size and will cause an out-of-bounds read.";
    
    jsC_dumpfunction(function_name, malicious_data); // Trigger the vulnerability
    return 0;
}
