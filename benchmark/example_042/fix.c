#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256

void formSetAdInfoDetails(const char *adName, const char *smsPassword, const char *smsAccount,
                          const char *weixinAccount, const char *weixinName,
                          const char *smsSignature, const char *adRedirectUrl,
                          const char *adCopyRight, const char *smsContent,
                          const char *adItemUID) {
    char buffer[MAX_LENGTH];

    // Properly check the length of each input to prevent buffer overflow
    snprintf(buffer, sizeof(buffer), "Ad Info: %.*s, %.*s, %.*s, %.*s, %.*s, %.*s, %.*s, %.*s, %.*s, %.*s",
             MAX_LENGTH - 1, adName, MAX_LENGTH - 1, smsPassword, MAX_LENGTH - 1, smsAccount,
             MAX_LENGTH - 1, weixinAccount, MAX_LENGTH - 1, weixinName, MAX_LENGTH - 1, smsSignature,
             MAX_LENGTH - 1, adRedirectUrl, MAX_LENGTH - 1, adCopyRight, MAX_LENGTH - 1, smsContent,
             MAX_LENGTH - 1, adItemUID);

    printf("%s\n", buffer);
}

int main() {
    // Example of safe usage
    char *input = (char *)malloc(1024); // Simulating a large input
    memset(input, 'A', 1023);
    input[1023] = '\0';

    formSetAdInfoDetails(input, input, input, input, input, input, input, input, input, input);
    free(input);
    return 0;
}
