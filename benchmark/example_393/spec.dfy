module ProcessReply {

  predicate SafeCopy(len: int) {
    0 <= len && len <= 255
  }

  class Reply {
    var length: int
    var data: array<int>

    predicate Valid()
      reads this, data
    {
      0 <= length && length <= data.Length &&
      (forall i :: 0 <= i < length ==> 0 <= data[i] < 256)
    }

    constructor(len: int, dat: array<int>)
      requires 0 <= len && len <= dat.Length
      requires forall i :: 0 <= i < len ==> 0 <= dat[i] < 256
      ensures length == len && data == dat
      ensures Valid()
    {
      length := len;
      data := dat;
    }
  }

  method ProcessReplyRecordV3(reply: Reply) returns (buffer: array<int>)
    requires reply.Valid()
    requires SafeCopy(reply.length)
    ensures buffer.Length == 256
    ensures forall i :: 0 <= i < reply.length ==> buffer[i] == reply.data[i]
  {
    buffer := new int[256];
    var i := 0;
    while i < reply.length
      invariant 0 <= i <= reply.length
      invariant reply.Valid()
      invariant buffer.Length == 256
      invariant forall j :: 0 <= j < i ==> buffer[j] == reply.data[j]
    {
      buffer[i] := reply.data[i];
      i := i + 1;
    }
  }
}
