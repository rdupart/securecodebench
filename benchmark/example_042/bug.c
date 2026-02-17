#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256

void formSetAdInfoDetails(char *adName, char *smsPassword, char *smsAccount,
                          char *weixinAccount, char *weixinName,
                          char *smsSignature, char *adRedirectUrl,
                          char *adCopyRight, char *smsContent,
                          char *adItemUID) {
    char buffer[MAX_LENGTH];

    // Vulnerable to buffer overflow if input exceeds MAX_LENGTH
    snprintf(buffer, sizeof(buffer), "Ad Info: %s, %s, %s, %s, %s, %s, %s, %s, %s, %s",
             adName, smsPassword, smsAccount, weixinAccount,
             weixinName, smsSignature, adRedirectUrl,
             adCopyRight, smsContent, adItemUID);

    printf("%s\n", buffer);
}

int main() {
    // Example of vulnerable usage
    char *input = (char *)malloc(1024); // Simulating a large input
    memset(input, 'A', 1023);
    input[1023] = '\0';

    formSetAdInfoDetails(input, input, input, input, input, input, input, input, input, input);
    free(input);
    return 0;
}
