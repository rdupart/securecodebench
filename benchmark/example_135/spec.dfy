module CVE_2010_0129 {
  method ProcessDirFile(numEntries: int) returns (entries: array<int>)
    requires numEntries >= 0
    requires numEntries <= 2147483647 / 4 // prevents overflow when computing allocation size
    ensures entries.Length == numEntries
  {
    entries := new int[numEntries];
    var i := 0;
    while i < numEntries
      invariant 0 <= i <= numEntries
      invariant forall j {:trigger entries[j]} :: 0 <= j < i ==> entries[j] == j
    {
      entries[i] := i;
      i := i + 1;
    }
  }
}
