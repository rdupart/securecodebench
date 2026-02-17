module DiameterRequest {
    predicate SafeSize(length: int) {
        0 <= length <= 1024 - 10
    }

    method ProcessDiameterRequest(request: seq<bv8>) 
        requires |request| <= 1024
        requires SafeSize(|request|)
        ensures |request| <= 1024
    {
        var length := |request|;

        // Calculate total size safely
        var total_size := length + 10;

        // Allocate buffer
        var buffer := new bv8[total_size];

        // Simulate copying request to buffer
        var copied_length := 0;
        while copied_length < length
            invariant 0 <= copied_length <= length
            invariant forall j :: 0 <= j < copied_length ==> buffer[j] == request[j]
        {
            buffer[copied_length] := request[copied_length];
            copied_length := copied_length + 1;
        }
    }
}
