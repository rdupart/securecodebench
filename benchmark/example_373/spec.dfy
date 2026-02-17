module BitFieldModule {
  class BitField {
    var data: array<int>
    var length: int

    predicate Valid()
      reads this
    {
      0 <= length <= data.Length
    }

    constructor(d: array<int>, l: int)
      requires 0 <= l <= d.Length
      ensures data == d
      ensures length == l
      ensures Valid()
    {
      data := d;
      length := l;
    }

    method ProcessBitField() returns (value: int)
      requires Valid()
      requires length > 0
      ensures value == data[length - 1]
    {
      value := data[length - 1];
    }
  }
}
