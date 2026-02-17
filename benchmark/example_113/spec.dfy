module UseAfterFreeExample {
  class Box {
    var value: int
    constructor(val: int)
      ensures value == val
    { value := val; }
  }

  class Resource {
    var data: Box?

    constructor()
      ensures data != null
    {
      data := new Box(0);
    }

    method Free()
      modifies this
      ensures data == null
    { data := null; }

    method SetValue(v: int)
      requires data != null
      modifies this, data
      ensures data != null
      ensures data.value == v
    { data.value := v; }

    method Use() returns (value: int)
      requires data != null
      ensures value == data.value
    { value := data.value; }
  }
}
