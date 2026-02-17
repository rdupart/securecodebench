#include <stdio.h>
#include <stdbool.h>

typedef struct {
    uint256_t balance;
    uint256_t allowance;
} Account;

bool transferFrom(Account *from, Account *to, uint256_t value) {
    // Logic error: should check if value exceeds allowance
    if (value <= from->allowance) {
        from->balance -= value;
        to->balance += value;
        return true;
    }
    return false; // Incorrectly returns false for valid transfers
}

int main() {
    Account alice = {1000, 500};
    Account bob = {500, 0};

    // This should succeed but will be blocked due to the logic error
    if (transferFrom(&alice, &bob, 300)) {
        printf("Transfer successful!\n");
    } else {
        printf("Transfer failed!\n");
    }

    return 0;
}
