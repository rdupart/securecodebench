module UseAfterFreeExample {
  class Data {
    var value: int
    constructor(v: int)
      ensures value == v
    {
      value := v;
    }
  }

  method SafeAccess() returns (v: int)
    ensures v == 42
  {
    var data := new Data(42);
    // Copy the value before "freeing" the object.
    var temp := data.value;
    // "Free" the object by nullifying the reference.
    data := null;
    v := temp;
  }
}
