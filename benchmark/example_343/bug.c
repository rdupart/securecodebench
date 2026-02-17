#include <stdio.h>
#include <string.h>

#define V_ASN1_UTCTIME 0x17

typedef struct {
    int type;
    int length;
    unsigned char *data;
} ASN1_TIME;

int X509_cmp_time(ASN1_TIME *ctm) {
    char buff1[24], *p;
    int i;

    p = buff1;
    i = ctm->length;
    char *str = (char *)ctm->data;
    
    if (ctm->type == V_ASN1_UTCTIME) {
        if ((i < 11) || (i > 17))
            return 0;
        memcpy(p, str, 10);
        p += 10;
        str += 10;
    } else {
        if (i < 13)
            return 0;
        memcpy(p, str, 12);
        p += 12;
        str += 12;
    }

    if ((*str == 'Z') || (*str == '-') || (*str == '+')) {
        *(p++) = '0';
        *(p++) = '0';
    } else {
        *(p++) = *(str++);
        *(p++) = *(str++);
    }
    *(p++) = 'Z';
    *(p++) = '\0';

    return 1;
}
