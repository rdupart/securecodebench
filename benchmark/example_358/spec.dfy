module StringPrep {
    method Normalize(input: seq<int>) returns (output: seq<int>)
        requires |input| > 0
        ensures |output| == |input|
        ensures forall i :: 0 <= i < |input| ==> output[i] == input[i]
    {
        // Initialize the output sequence with the same length as input
        var builder := new int[|input|];

        // Iterate over each element of the input sequence
        var i := 0;
        while i < |input|
            invariant 0 <= i <= |input|
            invariant builder.Length == |input|
            invariant forall j :: 0 <= j < i ==> builder[j] == input[j]
        {
            // Copy each element to the builder sequence
            builder[i] := input[i];
            i := i + 1;
        }

        // Convert the array to a sequence and assign to output
        output := builder[..];
    }
}
