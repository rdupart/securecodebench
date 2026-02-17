module LZWEncodeSpec {

  // Security property: all reads from input are bounds-checked, and all writes
  // stay within the allocated output buffer of size buf_size.
  method LZWEncode(input: seq<bv8>, buf_size: int) returns (output: array<bv8>)
    requires buf_size > 0
    ensures output.Length == buf_size
    ensures forall i :: 0 <= i < buf_size ==>
              output[i] == (if i < |input| then input[i] else 0)
  {
    output := new bv8[buf_size];
    var i := 0;
    while i < buf_size
      invariant 0 <= i <= buf_size
      invariant forall j :: 0 <= j < i ==>
                output[j] == (if j < |input| then input[j] else 0)
      decreases buf_size - i
    {
      if i < |input| {
        output[i] := input[i];
      } else {
        output[i] := 0;
      }
      i := i + 1;
    }
  }
}
