#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

bool process(uint32_t currPeriodIdx, uint32_t lastPeriodExecIdx) {
    // Check for underflow condition
    if (currPeriodIdx < lastPeriodExecIdx) {
        printf("Underflow detected, operation not allowed.\n");
        return false;
    }
    
    uint32_t periodDifference = currPeriodIdx - lastPeriodExecIdx;
    printf("Period difference: %u\n", periodDifference);
    return true;
}

int main() {
    uint32_t currPeriodIdx = 0;
    uint32_t lastPeriodExecIdx = 1;
    process(currPeriodIdx, lastPeriodExecIdx); // This will not trigger underflow now
    return 0;
}
