#include <stdio.h>
#include <string.h>
#include <openssl/obj_mac.h>
#include <openssl/bio.h>

int vulnerable_function(BIO *bio, ASN1_OBJECT *obj);

int main() {
    BIO *bio = BIO_new_fp(stdout, BIO_NOCLOSE);
    ASN1_OBJECT *obj = OBJ_nid2obj(0); // Using a known NID for demonstration

    // Triggering the vulnerability
    vulnerable_function(bio, obj);

    BIO_free(bio);
    return 0;
}
