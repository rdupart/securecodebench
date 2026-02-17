module SetDlnaCfg {
  method SetDlnaCfg(scanList: seq<char>) returns (result: array<char>)
    requires 0 <= |scanList| <= 127
    ensures result.Length == 128
    ensures forall i :: 0 <= i < |scanList| ==> result[i] == scanList[i]
    ensures result[|scanList|] == '\0'
  {
    var buffer := new char[128];
    var i := 0;
    while i < |scanList|
      invariant 0 <= i <= |scanList|
      invariant buffer.Length == 128
      invariant forall j :: 0 <= j < i ==> buffer[j] == scanList[j]
    {
      buffer[i] := scanList[i];
      i := i + 1;
    }
    buffer[i] := '\0';
    result := buffer;
  }
}
