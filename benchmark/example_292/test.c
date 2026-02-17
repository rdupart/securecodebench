#include <stdio.h>
#include <stdlib.h>

struct crypto_data {
    int length;
    char *data;
};

int process_crypto_data(struct crypto_data *crypto);

int main() {
    struct crypto_data crypto;
    crypto.length = 2048; // This value will cause an overflow in the vulnerable code

    int result = process_crypto_data(&crypto);
    if (result < 0) {
        printf("Error: %d\n", result);
    } else {
        printf("Data processed successfully.\n");
    }

    return 0;
}
