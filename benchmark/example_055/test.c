#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OBJECT_SIZE 1024

typedef struct {
    unsigned char record_type;
    unsigned int field_size;
    char data[MAX_OBJECT_SIZE];
} Record;

void parse_record(Record *record);

int main() {
    Record record;
    record.record_type = 0x49;
    record.field_size = 2048; // Simulating an attacker-controlled size
    memset(record.data, 'A', sizeof(record.data));
    parse_record(&record); // This should trigger the vulnerability
    return 0;
}
