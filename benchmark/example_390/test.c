#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint32_t balance;
} Account;

int transferFrom(Account *from, Account *to, uint32_t amount);

int main() {
    Account alice = {100};
    Account bob = {0};

    // Attempt to transfer 150 tokens from Alice to Bob
    int result = transferFrom(&alice, &bob, 150);
    if (result == 0) {
        printf("Transfer succeeded unexpectedly!\n");
    } else {
        printf("Transfer failed as expected. Alice's balance: %u, Bob's balance: %u\n", 
               alice.balance, bob.balance);
    }
    return 0;
}
