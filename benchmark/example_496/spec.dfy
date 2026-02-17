module AdspRpc {

  predicate SafeCopy(src_len: int, buf_size: int)
  {
    0 <= src_len <= buf_size
  }

  class AdspRpcMsg {
    var buffer: array<int>

    constructor(size: int)
      requires size >= 0
      ensures buffer.Length == size
    {
      buffer := new int[size];
    }
  }

  method FixedFunction(msg: AdspRpcMsg, size: int)
    requires 0 <= size <= 256
    requires SafeCopy(size, msg.buffer.Length)
    modifies {}
  {
    var kernel_buffer := new int[size];
    var i := 0;
    while i < size
      invariant 0 <= i <= size
      invariant SafeCopy(i, msg.buffer.Length)
      decreases size - i
    {
      kernel_buffer[i] := msg.buffer[i];
      i := i + 1;
    }
    // kernel_buffer is now safely filled with 'size' elements from msg.buffer
  }
}
