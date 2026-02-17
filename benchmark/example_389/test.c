#include <stdio.h>
#include <stdbool.h>

typedef struct {
    uint256_t balance;
    uint256_t allowance;
} Account;

bool transferFrom(Account *from, Account *to, uint256_t value);

int main() {
    Account alice = {1000, 500};
    Account bob = {500, 0};

    // Attempt to transfer more than allowed
    if (transferFrom(&alice, &bob, 600)) {
        printf("Transfer successful!\n");
    } else {
        printf("Transfer failed!\n"); // Expected to fail
    }

    return 0;
}
