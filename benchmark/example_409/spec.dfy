module RequestProcessing {
  class Request {
    var body: seq<int>
    var body_length: int

    constructor(b: seq<int>, bl: int)
      requires bl >= 0
      requires bl == |b|
    {
      body := b;
      body_length := bl;
    }
  }

  method ProcessRequest(req: Request)
    requires req.body_length >= 0
    requires req.body_length == |req.body|
    ensures req.body_length >= 0
  {
    if req.body_length > 0 {
      // Simulate writing the request body to a file after ensuring the body is non-empty.
      // No actual file operation is modeled.
    }
    // If req.body_length is 0, no operation is needed.
  }
}
