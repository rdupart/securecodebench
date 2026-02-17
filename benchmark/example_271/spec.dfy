module CVE_2017_15826 {
  class PerfStruct {
    var data: int
    constructor(d: int)
      ensures data == d
    {
      data := d;
    }
  }

  class SharedHolder {
    var s: PerfStruct?
    constructor(ps: PerfStruct?)
      ensures s == ps
    {
      s := ps;
    }
  }

  class Mutex {
    var locked: bool
    constructor() ensures !locked {
      locked := false;
    }
    method Lock()
      requires !locked
      modifies this
      ensures locked
    {
      locked := true;
    }
    method Unlock()
      requires locked
      modifies this
      ensures !locked
    {
      locked := false;
    }
  }

  method ThreadFunc(shared: SharedHolder, mutex: Mutex)
    requires !mutex.locked
    modifies shared, mutex
    ensures !mutex.locked
  {
    mutex.Lock();
    if shared.s != null {
      shared.s := null;
    }
    mutex.Unlock();
  }

  method Main()
  {
    var ps := new PerfStruct(42);
    var holder := new SharedHolder(ps);
    var m := new Mutex();
    ThreadFunc(holder, m);
    ThreadFunc(holder, m);
  }
}
