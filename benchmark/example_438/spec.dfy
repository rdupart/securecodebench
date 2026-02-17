module IPCOMShell {
  predicate IsSafeString(s: seq<char>) {
    forall i :: 0 <= i < |s| ==> s[i] != '%'
  }

  method HandleTelnetLogin(greeting: seq<char>)
    requires IsSafeString(greeting)
    ensures true
  {
    print greeting;
  }
    
  method Main() {
    var greeting: seq<char> := "Welcome to IPCOMShell!";
    HandleTelnetLogin(greeting);
  }
}
