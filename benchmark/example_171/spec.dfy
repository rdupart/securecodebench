module FixedFunction {
  const INT_MAX: int := 2147483647

  predicate ValidLength(len: int)
    reads {}
  {
    0 <= len && len < INT_MAX
  }

  method FixedFunction(len: int) returns (success: bool)
    requires ValidLength(len)
    ensures success ==> ValidLength(len)
  {
    var arr := new int[len];
    var bytes_read := PhpStreamRead(arr, len);
    // Process bytes_read...
    return true;
  }

  method PhpStreamRead(buf: array<int>, len: int) returns (bytes_read: int)
    requires ValidLength(len) && len <= buf.Length
    ensures bytes_read == len
  {
    return len;
  }
}
