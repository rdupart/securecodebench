#include <stdio.h>
#include <stdint.h>

void process(uint32_t currPeriodIdx, uint32_t lastPeriodExecIdx);

int main() {
    uint32_t currPeriodIdx = 0;
    uint32_t lastPeriodExecIdx = 1;
    
    // This test case will trigger the vulnerability
    process(currPeriodIdx, lastPeriodExecIdx);
    
    return 0;
}
