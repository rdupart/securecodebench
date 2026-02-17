module ArchiveEntry {
  class Entry {
    var flags: array<string>
    var flag_count: int

    constructor()
      ensures flag_count == 0
      ensures flags.Length == 10
    {
      flags := new string[10];
      flag_count := 0;
    }

    method ae_strtofflags(tokens: seq<string>)
      requires 0 <= |tokens| <= flags.Length
      modifies this, flags
      ensures flag_count == |tokens|
      ensures 0 <= flag_count <= flags.Length
    {
      var i := 0;
      while i < |tokens|
        invariant 0 <= i <= |tokens|
        invariant |tokens| <= flags.Length
        invariant flags == old(flags)
        modifies flags
      {
        flags[i] := tokens[i];
        i := i + 1;
      }
      flag_count := |tokens|;
    }
  }
}
