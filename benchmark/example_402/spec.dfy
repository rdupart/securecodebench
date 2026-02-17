module IntegerUnderflowExample {
    method Process(currPeriodIdx: nat, lastPeriodExecIdx: nat) returns (valid: bool)
        requires currPeriodIdx < 4294967296 // 2^32
        requires lastPeriodExecIdx < 4294967296 // 2^32
        ensures valid == (currPeriodIdx >= lastPeriodExecIdx)
    {
        if currPeriodIdx < lastPeriodExecIdx {
            return false;
        }
        return true;
    }
}
