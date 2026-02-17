module X509TimeVerification {
  class ASN1_TIME {
    var timeType: int
    var length: int
    var data: array<int>

    constructor(t: int, l: int, d: array<int>)
      requires l >= 0
      requires d.Length == l
    {
      timeType := t;
      length := l;
      data := d;
    }
  }

  method X509_cmp_time(ctm: ASN1_TIME) returns (result: bool)
    requires ctm.length >= 0
    requires ctm.data.Length == ctm.length
    ensures result == (ctm.length >= 11 && ctm.length <= 17)
  {
    result := ctm.length >= 11 && ctm.length <= 17;
  }
}
