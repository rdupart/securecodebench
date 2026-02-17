module UseAfterFreeExample {

  class IntHolder {
    var value: int
    constructor(v: int)
      ensures value == v
    {
      value := v;
    }
  }

  class Object {
    var data: IntHolder?

    constructor(d: int)
      ensures data != null && data.value == d
    {
      data := new IntHolder(d);
    }

    method actionCallMethod()
      modifies this
      ensures data == null
    {
      // Prevent use-after-free by setting data to null
      data := null;
    }
  }

  method Main()
    ensures true
  {
    var obj := new Object(42);
    obj.actionCallMethod();
    assert obj.data == null; // Data is not accessible after "free"
  }
}
