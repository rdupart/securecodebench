module JsC_DumpFunction {
  // This predicate expresses that the length of the copied output is safely bounded.
  predicate SafeCopy(copied: int) {
    copied <= 128
  }

  // This method copies at most 128 characters from 'data' and returns the safe output.
  method jsC_dumpfunction(name: string, data: string) returns (output: string)
    requires |name| > 0
    ensures |output| <= 128
  {
    if |data| < 128 {
      output := data;
    } else {
      output := data[..128];
    }
    // The prints simulate the output of the function.
    print(name);
    print(output);
  }
}
