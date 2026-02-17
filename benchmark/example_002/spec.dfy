module XtTable {

  class XtTable {
    var size: int
    var entries: array<int>

    constructor (s: int)
      requires s >= 0
      ensures size == s
      ensures entries.Length == s
      ensures forall i :: 0 <= i < s ==> entries[i] == 0
    {
      size := s;
      entries := new int[s](_ => 0);
    }

    method SetEntries(num_entries: int) returns (written: int)
      requires num_entries >= 0
      modifies entries
      ensures 0 <= written <= entries.Length
    {
      written := if num_entries <= entries.Length then num_entries else entries.Length;
    }
  }
}
