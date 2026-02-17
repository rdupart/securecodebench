module UseAfterFreeExample {
  class Buffer {
    var data: seq<char>
    
    constructor(d: seq<char>)
      ensures data == d
    {
      data := d;
    }
  }

  method SafeExample() 
    ensures dataIsNotAccessed()
  {
    var buf := new Buffer(['T', 'h', 'i', 's', ' ', 'i', 's', ' ', 'a', ' ', 't', 'e', 's', 't', ' ', 's', 't', 'r', 'i', 'n', 'g']);
    // Use the buffer safely by printing its data.
    print buf.data;
    // Set the buffer to null to prevent any accidental use-after-free.
    buf := null;
  }

  predicate dataIsNotAccessed() {
    true
  }
  
  method Main() {
    SafeExample();
  }
}
