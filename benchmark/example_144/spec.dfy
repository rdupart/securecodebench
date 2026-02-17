module WebSocketChannel {
  class Channel {
    var buffer: array<int>
    var size: int

    predicate Valid()
      reads this
    {
      size >= 0 && buffer.Length == size
    }

    constructor ()
      ensures Valid()
      ensures size == 1024
    {
      buffer := new int[1024];
      size := 1024;
    }

    method ResizeBuffer(newSize: int)
      requires Valid()
      requires 0 <= newSize <= 1073741823
      modifies this
      ensures Valid()
      ensures size >= old(size)
      ensures size >= newSize
    {
      if newSize > size {
        buffer := new int[newSize];
        size := newSize;
      }
    }

    method ReceiveData(dataSize: int)
      requires Valid()
      requires 0 <= dataSize <= 1073741823
      modifies this
      ensures Valid()
      ensures size >= dataSize
    {
      ResizeBuffer(dataSize);
    }
  }
}
