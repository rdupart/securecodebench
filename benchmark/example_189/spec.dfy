module CVE_2020_8174 {

  predicate SafeLength(length: int) {
    0 <= length <= 2147483646 // 2^31 - 2
  }

  method SafeFunction(input: seq<char>) returns (output: seq<char>)
    requires SafeLength(|input|)
    ensures |output| == |input| + 1
    ensures output[|input|] == '\0'
    ensures forall i :: 0 <= i < |input| ==> output[i] == input[i]
  {
    // Simply append the null terminator to the input sequence
    output := input + ['\0'];
  }
}
