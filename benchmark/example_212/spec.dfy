module ClusterIP {
    method clusterip_proc_write(buffer: seq<char>, count: int) returns (result: int)
        requires 0 <= count <= 256
        requires |buffer| >= count
        ensures result == count || result == -1
    {
        if count >= 256 {
            return -1; // Error: input too large
        }

        var clusterip := new char[256];
        var i: int := 0;
        while i < count
            invariant 0 <= i <= count
            invariant 0 <= i < 256
        {
            clusterip[i] := buffer[i];
            i := i + 1;
        }
        clusterip[count] := '\0'; // Ensure null-termination
        return count;
    }
}
