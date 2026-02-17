module VlanPolicy {
    method SetVlanPolicy(qvlan_truck_port: seq<char>) {
        var buffer := new char[32];
        // Ensure the input length does not exceed buffer size
        if |qvlan_truck_port| > 32 {
            print "Input too long!";
            return;
        }
        // Copy input to buffer
        var i := 0;
        while i < |qvlan_truck_port| {
            buffer[i] := qvlan_truck_port[i];
            i := i + 1;
        }
        print "VLAN Policy set: ", buffer;
    }
}
