module UseAfterFreeExample {
  class SecureObject {
    var data: string

    constructor(d: string)
      ensures data == d
    {
      data := d;
    }

    method Free()
      modifies this
      ensures data == ""
    {
      // Clear the data to prevent use-after-free
      data := "";
    }
  }

  method Main() {
    var obj := new SecureObject("Hello, World!");
    obj.Free();
    assert obj.data == "";
  }
}
