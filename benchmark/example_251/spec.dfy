module JasStream {

  class JasStream {
    var buf: array?<int>              // buffer may be null

    constructor(b: array?<int>)
      ensures buf == b
    {
      buf := b;
    }

    // Prevents double-free: only (re)allocates when size > 0,
    // otherwise releases the buffer.
    method mem_close(bufsize: int) returns (rc: int)
      requires bufsize >= 0
      modifies this
      ensures bufsize == 0 ==> buf == null
      ensures bufsize > 0 ==> buf != null && buf.Length == bufsize
      ensures rc == 0
    {
      if bufsize == 0 {
        buf := null;                  // free
      } else {
        buf := new int[bufsize];      // (re)allocate
      }
      rc := 0;
    }
  }
}
