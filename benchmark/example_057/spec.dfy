module VulnerabilitySpec {
    predicate SafeCopy(input_len: int, buf_size: int) {
        0 <= input_len <= buf_size
    }

    method ProcessData(input: seq<char>) returns (processedLength: int)
        requires |input| >= 0
        requires SafeCopy(|input|, 256)
        ensures 0 <= processedLength <= 256
        ensures processedLength <= |input| + 1
    {
        var buffer := new char[256];
        var length := if |input| > 255 then 255 else |input|;

        // Copy input to buffer
        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        buffer[length] := '\0'; // Null-terminate
        processedLength := length + 1; // Include null terminator
    }
}
