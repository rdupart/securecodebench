module PongVulnerability {
  class PongRequest {
    var data: seq<char>

    constructor(d: seq<char>)
      requires |d| > 0
      ensures data == d
    {
      data := d;
    }

    method ProcessPongRequest()
      modifies this
      requires |data| > 0
      ensures |data| == 0
    {
      // Simulate processing the request and freeing the memory (fix double-free vulnerability)
      data := [];
    }
  }

  method Main() {
    // The string literal is non-empty because constructor requires |d| > 0.
    var req := new PongRequest("Pong response data");
    assert |req.data| > 0;
    req.ProcessPongRequest();
    assert |req.data| == 0;
  }
}
