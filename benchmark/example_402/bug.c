#include <stdio.h>
#include <stdint.h>

void process(uint32_t currPeriodIdx, uint32_t lastPeriodExecIdx) {
    // Vulnerable to integer underflow
    if (currPeriodIdx < lastPeriodExecIdx) {
        uint32_t periodDifference = currPeriodIdx - lastPeriodExecIdx;
        printf("Period difference: %u\n", periodDifference);
    } else {
        printf("No underflow, current period is valid.\n");
    }
}

int main() {
    uint32_t currPeriodIdx = 0;
    uint32_t lastPeriodExecIdx = 1;
    process(currPeriodIdx, lastPeriodExecIdx); // This will trigger the underflow
    return 0;
}
