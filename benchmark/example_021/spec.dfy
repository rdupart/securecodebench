module CairoFontBufferOverflow {
  method CairoTruetypeIndexToUcs4(font_data: seq<bv8>, length: int) returns (result: seq<bv8>)
    requires 0 <= length <= |font_data|
    ensures |result| == length
    ensures forall i :: 0 <= i < length ==> result[i] == font_data[i]
  {
    var ucs4 := new bv8[length];
    var i := 0;
    while i < length
      invariant 0 <= i <= length
      invariant forall j :: 0 <= j < i ==> ucs4[j] == font_data[j]
    {
      ucs4[i] := font_data[i];
      i := i + 1;
    }
    result := ucs4[..];
  }
}
