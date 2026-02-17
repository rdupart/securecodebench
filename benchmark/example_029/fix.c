#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_USERS 10
#define USERNAME_LENGTH 32

void formSetPPTPUserList(char *userList) {
    char users[MAX_USERS][USERNAME_LENGTH];

    // Safe copy with bounds checking
    for (int i = 0; i < MAX_USERS; i++) {
        strncpy(users[i], userList, USERNAME_LENGTH - 1);
        users[i][USERNAME_LENGTH - 1] = '\0'; // Ensure null termination
    }
    printf("User list set successfully.\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <user_list>\n", argv[0]);
        return 1;
    }
    formSetPPTPUserList(argv[1]);
    return 0;
}
