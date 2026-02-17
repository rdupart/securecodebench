module SGDeviceModule {
  class SGDevice {
    var detaching: bool

    constructor() {
      detaching := false;
    }
  }

  class SGRequest {
    var rq: Request?

    constructor() {
      rq := null;
    }
  }

  class Request {
    var cmd: int
    var originalCmd: int

    constructor(c: int, oc: int) {
      cmd := c;
      originalCmd := oc;
    }
  }

  method sg_common_write(sdp: SGDevice, srp: SGRequest) returns (result: int)
    requires sdp.detaching ==> srp.rq != null
    modifies srp
    ensures result == -1 ==> sdp.detaching && srp.rq == null
    ensures result == 0 ==> !sdp.detaching || (srp.rq != null && srp.rq.cmd == srp.rq.originalCmd)
  {
    if sdp.detaching {
      if srp.rq != null && srp.rq.cmd != srp.rq.originalCmd {
        srp.rq := null;
        result := -1;
      } else {
        result := 0;
      }
    } else {
      result := 0;
    }
  }
}
