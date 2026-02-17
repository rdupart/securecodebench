#include <stdio.h>
#include <stdint.h>
#include <limits.h>

typedef struct {
    uint32_t balance;
} Account;

int transferFrom(Account *from, Account *to, uint32_t amount) {
    if (from->balance < amount) {
        return -1; // Not enough balance
    }
    if (from->balance - amount > from->balance) {
        return -1; // Prevent underflow
    }
    from->balance -= amount;
    to->balance += amount;
    return 0; // Success
}

int main() {
    Account alice = {100};
    Account bob = {0};
    
    // Attempt to transfer 150 tokens from Alice to Bob
    int result = transferFrom(&alice, &bob, 150);
    printf("Transfer result: %d, Alice's balance: %u, Bob's balance: %u\n", 
           result, alice.balance, bob.balance);
    return 0;
}
