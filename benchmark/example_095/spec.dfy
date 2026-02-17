module UseAfterFreeExample {
  class CDwnBindInfo {
    var data: int

    constructor(d: int)
      ensures data == d
    {
      data := d;
    }
  }

  method SafeFunction() 
    ensures true
  {
    var info := new CDwnBindInfo(42);
    // Access the object before it is deallocated by the runtime
    print info.data;
  }

  method Main() 
    ensures true
  {
    SafeFunction();
  }
}
