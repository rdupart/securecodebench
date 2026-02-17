module UseAfterFreeExample {
  class Object {
    var value: int
    constructor(v: int)
      ensures value == v
    {
      value := v;
    }
  }

  // Holder simulates a pointer to an Object.
  class Holder {
    var obj: Object?
    constructor(o: Object?)
      ensures obj == o
    {
      obj := o;
    }
  }

  // The safe method "frees" the object by nullifying the pointer in the holder.
  method SafeExample(holder: Holder)
    requires holder.obj != null
    modifies holder
    ensures holder.obj == null
  {
    var o := holder.obj;
    if o != null {
      print "Value: ", o.value, "\n";
    }
    holder.obj := null;
  }

  // Example usage where we instantiate and then free the Object.
  method InstanceOfExample() 
    ensures true
  {
    var obj := new Object(42);
    var holder := new Holder(obj);
    SafeExample(holder);
    assert holder.obj == null;
  }
}
