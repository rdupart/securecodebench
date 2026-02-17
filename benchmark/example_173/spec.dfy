module ISO9660Fix {
  class Node {
    var file: File
    var mb_len: int

    constructor(f: File, m: int)
      requires f.basename_utf16_length >= 0
      requires m >= 0
    {
      file := f;
      mb_len := m;
    }
  }

  class File {
    var basename_utf16_length: int

    constructor(length: int)
      requires length >= 0
    {
      basename_utf16_length := length;
    }
  }

  method FixedFunction(np: Node, parent_len: int)
    requires np.file.basename_utf16_length >= 0
    requires parent_len >= 0
    requires np.file.basename_utf16_length <= 128
    requires parent_len + np.mb_len <= 240
    ensures np.file.basename_utf16_length <= 128
    ensures parent_len + np.mb_len <= 240
  {
    // Use local variable l to simulate the use of size_t arithmetic.
    var l := np.file.basename_utf16_length;
    if l > 128 {
      l := 128;
    }

    // Compute the total length safely.
    var total_len := parent_len + np.mb_len;
    if total_len > 240 {
      // Error handling would go here in real code.
      // For our specification, we assume that the precondition guarantees this does not happen.
    }
  }
}
