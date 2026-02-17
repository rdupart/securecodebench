#include <stdio.h>
#include <string.h>
#include <openssl/obj_mac.h>
#include <openssl/bio.h>

int fixed_function(BIO *bio, ASN1_OBJECT *obj) {
    char obj_txt[128];

    OBJ_obj2txt(obj_txt, sizeof(obj_txt), obj, 0);
    BIO_printf(bio, "%s\n", obj_txt); // Safe output handling

    return 1;
}
