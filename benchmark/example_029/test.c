#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_USERS 10
#define USERNAME_LENGTH 32

void formSetPPTPUserList(char *userList);

int main(int argc, char *argv[]) {
    // Create an overly long user list to trigger the vulnerability
    char longUserList[100];
    memset(longUserList, 'A', sizeof(longUserList) - 1);
    longUserList[sizeof(longUserList) - 1] = '\0';

    formSetPPTPUserList(longUserList); // This should cause a buffer overflow
    return 0;
}
