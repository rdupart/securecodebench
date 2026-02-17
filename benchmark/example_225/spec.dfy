module CVE_2017_11013 {
  class ArrayStruct {
    var data: array<int>
    var arraybound: int

    constructor(d: array<int>, ab: int)
      requires ab == d.Length
    {
      data := d;
      arraybound := ab;
    }
  }

  method UnpackCore(pIe: ArrayStruct)
    requires pIe.arraybound == pIe.data.Length
    modifies pIe.data
    ensures forall j :: 0 <= j < 10 && j < pIe.arraybound ==> pIe.data[j] == j
  {
    var countOffset := 0;

    while countOffset < 10 && countOffset < pIe.arraybound
      invariant 0 <= countOffset <= pIe.arraybound
      invariant forall j :: 0 <= j < countOffset ==> pIe.data[j] == j
    {
      pIe.data[countOffset] := countOffset;
      countOffset := countOffset + 1;
    }
  }
}
