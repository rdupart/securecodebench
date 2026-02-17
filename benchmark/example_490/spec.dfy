module CVE_2017_0439 {
  class NetworkInfo {
    var ssid: string
    constructor(s: string)
    {
      ssid := s;
    }
  }

  method hdd_ext_scan_passpoint_fill_network_list(networks: seq<NetworkInfo>, count: int)
    requires 0 <= count && count <= 100
    requires |networks| >= count
    ensures 0 <= count && count <= 100
  {
    var actualCount := if count > 100 then 100 else count;
    var buffer := new int[100 * 32 + 1];

    var i := 0;
    while i < actualCount
      invariant 0 <= i <= actualCount
      invariant |networks| >= count
    {
      // Simulate safe copying logic
      i := i + 1;
    }
  }
}
