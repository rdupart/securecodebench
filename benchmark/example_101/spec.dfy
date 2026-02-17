module URLRequestModule {
  class URLRequest {
    var url: string
    var isFreed: bool

    constructor (u: string)
      requires |u| > 0
      ensures !isFreed
      ensures url == u
    {
      url := u;
      isFreed := false;
    }

    method LoadURL()
      requires !isFreed
      requires |url| > 0
    {
      assert |url| > 0;
    }

    method Free()
      requires !isFreed
      modifies this
      ensures isFreed
    {
      isFreed := true;
    }
  }

  method ProcessRequest()
  {
    var request := new URLRequest("http://example.com");
    request.LoadURL();
    request.Free();
  }
}
