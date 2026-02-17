#include <stdio.h>
#include <string.h>
#include <openssl/obj_mac.h>
#include <openssl/bio.h>

int vulnerable_function(BIO *bio, ASN1_OBJECT *obj) {
    char obj_txt[128];

    int len = OBJ_obj2txt(obj_txt, sizeof(obj_txt), obj, 0);
    BIO_write(bio, obj_txt, len); // Potential out-of-bounds read
    BIO_write(bio, "\n", 1);

    return 1;
}
