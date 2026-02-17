module InetCskCloneLock {
  class Sock {
    var sk_cookie: int
    var sk_mark: int
    var mc_list: Sock?

    constructor(cookie: int, mark: int)
      ensures mc_list == null
    {
      sk_cookie := cookie;
      sk_mark := mark;
      mc_list := null;
    }
  }

  class RequestSock {
    var sk: Sock
    var ir_mark: int
    var ir_cookie: int

    constructor(sock: Sock, mark: int, cookie: int)
      ensures sk == sock && ir_mark == mark && ir_cookie == cookie
    {
      sk := sock;
      ir_mark := mark;
      ir_cookie := cookie;
    }
  }

  method inet_csk_clone_lock(req: RequestSock?, newsk: Sock)
    requires req != null
    modifies newsk
    ensures newsk.mc_list == null
  {
    // Explicitly initialize mc_list to null to enforce memory safety.
    newsk.mc_list := null;
  }
}
