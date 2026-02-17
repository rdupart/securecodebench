module CryptoModule {
  class CryptoData {
    var length: int
    var data: array<bv8>

    constructor(l: int)
      requires 0 <= l <= 1024
      ensures length == l
      ensures data.Length == l
    {
      length := l;
      data := new bv8[l];
    }
  }

  method ProcessCryptoData(crypto: CryptoData) returns (result: int)
    requires 0 <= crypto.length <= 1024
    ensures result == 0
  {
    // Since crypto.length is safely bounded, no overflow can occur.
    result := 0;
  }
}
