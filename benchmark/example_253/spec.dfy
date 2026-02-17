module ProfileProcessing {

  method ReadProfileLong(endian: int, q: seq<int>) returns (result: int)
    requires |q| >= 4
    requires forall i :: 0 <= i < |q| ==> 0 <= q[i] < 256
    ensures 0 <= result
  {
    var b0: bv8 := q[0] as bv8;
    var b1: bv8 := q[1] as bv8;
    var b2: bv8 := q[2] as bv8;
    var b3: bv8 := q[3] as bv8;
    var combined: bv32 := (b0 as bv32) | ((b1 as bv32) << 8) | ((b2 as bv32) << 16) | ((b3 as bv32) << 24);
    result := combined as int;
  }

  method ProcessProfile(data: seq<int>)
    requires forall i :: 0 <= i < |data| ==> 0 <= data[i] < 256
  {
    var length := |data|;
    var number_bytes := 10;
    var q := 0;
    while q < length
      invariant 0 <= q <= length
    {
      if q + 8 + 4 <= length {
        var offset := ReadProfileLong(0, data[q + 8 .. q + 12]);
        if offset < 0 || offset + number_bytes > length {
          q := q + 1;
          continue;
        }
        // Process the profile safely...
        q := q + number_bytes;
      } else {
        break;
      }
    }
  }
}
