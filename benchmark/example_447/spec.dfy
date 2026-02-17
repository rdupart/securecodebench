module IWorkFileProcessing {
  method ProcessIWorkFile(content: seq<char>) returns (result: seq<char>)
    requires |content| >= 0
    ensures result == (if |content| <= 255 then content + ['\0'] else content[..255] + ['\0'])
  {
    // Allocate a buffer of fixed size 256.
    var buffer := new char[256];
    // Copy at most 255 characters.
    var len := if |content| > 255 then 255 else |content|;
    var i := 0;
    while i < len
      invariant 0 <= i <= len
      invariant forall j :: 0 <= j < i ==> buffer[j] == content[j]
    {
      buffer[i] := content[i];
      i := i + 1;
    }
    // Null-terminate the result.
    buffer[len] := '\0';
    // Build the resulting sequence from the buffer.
    result := buffer[..len + 1];
  }
}
