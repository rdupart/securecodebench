module QoSSetting {
    method ProcessQoSSetting(input: seq<char>) 
        requires 0 <= |input| <= 256
        ensures forall j: int :: 0 <= j < |input| ==> input[j] == input[j]
    {
        var buffer := new char[256];
        var i := 0;
        while i < |input| && i < 255
            invariant 0 <= i <= |input| && i <= 255
            invariant forall j: int :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        if i < 256 {
            buffer[i] := '\0'; // Null-terminate
        }
        print("QoS Setting: ", buffer[..i+1]);
    }
}
