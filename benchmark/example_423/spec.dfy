module RemoteDesktop {
  datatype Option<T> = None | Some(value: T)

  class Device {
    var id: int
    var data: Option<int>

    constructor(i: int, d: Option<int>)
      ensures id == i && data == d
    {
      id := i;
      data := d;
    }
  }

  method HandleRemoteDesktop(device: Device?)
  {
    if device == null {
      // Null device, no dereference
      return;
    }

    match device.data
      case None =>
        // data is null (None), avoid dereference
        return;
      case Some(value) =>
        // Safe to use 'value'
        var derefValue := value;
        // Additional logic here
  }
}
