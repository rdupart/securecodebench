module IOAccelerator {

  datatype Option<T> = None | Some(value: T)

  class IOAccelerator {
    var data: Option<int>

    constructor(d: Option<int>)
      ensures data == d
    {
      data := d;
    }

    method Process()
      ensures data.None? || data.Some?  // Safety: always handles both cases
    {
      match data {
        case Some(v) =>
          // Safe access because we are inside the `Some` branch
          print "Data: ", v, "\n";
        case None =>
          print "Data is None, cannot dereference.\n";
      }
    }
  }

  method Main() {
    var accel := new IOAccelerator(None);
    accel.Process();
  }
}
