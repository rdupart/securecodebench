#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OBJECT_SIZE 1024

typedef struct {
    unsigned char record_type;
    unsigned int field_size;
    char data[MAX_OBJECT_SIZE];
} Record;

void parse_record(Record *record) {
    if (record->record_type == 0x49) { // Vulnerable record type
        // Potential buffer overflow if field_size is larger than MAX_OBJECT_SIZE
        char *buffer = (char *)malloc(record->field_size);
        if (buffer == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            return;
        }
        memcpy(buffer, record->data, record->field_size); // Vulnerable line
        // Process buffer...
        free(buffer);
    }
}

int main() {
    Record record;
    record.record_type = 0x49;
    record.field_size = 2048; // Simulating an attacker-controlled size
    memset(record.data, 'A', sizeof(record.data)); // Fill with data
    parse_record(&record);
    return 0;
}
