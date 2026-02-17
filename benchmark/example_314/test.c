#include <stdio.h>

void process_data(int size);

int main() {
    // This will trigger the vulnerability
    process_data(0); 
    return 0;
}
