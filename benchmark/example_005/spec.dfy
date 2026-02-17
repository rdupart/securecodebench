module HeartbeatModule {
  method HandleHeartbeat(payload: seq<bv8>, payload_length: int) returns (processed_length: int)
    requires 0 <= payload_length <= |payload|
    requires payload_length <= 16
    ensures 0 <= processed_length <= payload_length
  {
    var buffer := new bv8[payload_length];
    var i := 0;
    while i < payload_length
      invariant 0 <= i <= payload_length
      invariant buffer.Length == payload_length
    {
      buffer[i] := payload[i];
      i := i + 1;
    }
    processed_length := i;
  }
}
