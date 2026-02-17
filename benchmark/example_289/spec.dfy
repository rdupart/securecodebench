module SubStreamsInfo {
  const UMAX_ENTRY: int := 1000
  const SIZE_MAX : int := 1000000 // upper bound for the accumulated sum

  // Sum the unpack-stream counts in a sequence
  function sumUnpack(s: seq<int>): int
    decreases s
  {
    if |s| == 0 then 0 else s[0] + sumUnpack(s[1..])
  }

  // Return 0 when the total fits in SIZE_MAX, 1 otherwise
  method CheckUnpackStreams(counts: seq<int>) returns (ret: int)
    requires |counts| >= 0
    requires forall i :: 0 <= i < |counts| ==> 0 < counts[i] <= UMAX_ENTRY
    ensures 0 <= ret <= 1
    ensures (ret == 0) <==> (sumUnpack(counts) <= SIZE_MAX)
  {
    if sumUnpack(counts) <= SIZE_MAX {
      ret := 0;
    } else {
      ret := 1;
    }
  }
}
