module CVE_2017_9078 {
  class TCPListener {
    var port: int
    var address: string

    constructor(p: int, a: string)
      ensures port == p && address == a
    {
      port := p;
      address := a;
    }
  }

  method CleanupListener(listener: TCPListener?)
    requires listener != null
    modifies listener
  {
    // Simulate resource cleanup; after this, the listener should not be accessed.
  }

  method StartServer(enableAuth: bool)
    ensures enableAuth ==> true
  {
    var listener: TCPListener? := new TCPListener(22, "0.0.0.0");
    if enableAuth {
      CleanupListener(listener);
      listener := null; // After cleanup, the listener is set to null.
    }
    // No further use of listener is made beyond this point.
  }
}
