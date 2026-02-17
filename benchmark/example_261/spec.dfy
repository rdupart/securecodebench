module CVE_2017_8140 {

  class Box {
    var value: int
    constructor(val: int)
      ensures value == val
    { value := val; }
  }

  class Lock {
    var isLocked: bool
    constructor()
      ensures !isLocked
    { isLocked := false; }

    method acquire()
      modifies this
      ensures isLocked
    { isLocked := true; }

    method release()
      modifies this
      requires isLocked
      ensures !isLocked
    { isLocked := false; }
  }

  class SharedData {
    var data: Box?
    var mutex: Lock

    constructor(d: Box?)
      ensures data == d
      ensures !mutex.isLocked
    {
      data := d;
      mutex := new Lock();
    }

    method Free()
      modifies this, mutex
      ensures data == null
      ensures !mutex.isLocked
    {
      mutex.acquire();
      data := null;
      mutex.release();
    }
  }
}
