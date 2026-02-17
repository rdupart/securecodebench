module UseAfterFree {
  class CDisplayPointer {
    var data: string

    constructor(d: string)
      ensures data == d
    {
      data := d;
    }

    method Nullify()
      modifies this
      ensures data == ""
    {
      data := "";
    }

    method TriggerEvent()
      modifies this
      ensures data == ""
    {
      Nullify();
    }
  }

  method Main() {
    var ptr := new CDisplayPointer("Hello, World!");
    ptr.TriggerEvent();
  }
}
