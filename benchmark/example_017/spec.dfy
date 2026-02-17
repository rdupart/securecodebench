module CVE_2016_0939 {
    method FixedFunction(input: seq<char>) 
        requires 0 <= |input| <= 256
        ensures |input| <= 256
    {
        var buffer := new char[256];
        var ptr := "Initialized pointer"; // Initialize pointer

        // Ensure input length is within bounds
        var truncatedInput := if |input| > 255 then input[..255] else input;

        // Copy input to buffer safely
        var i := 0;
        while i < |truncatedInput| 
            invariant 0 <= i <= |truncatedInput|
            invariant i < 256
        {
            buffer[i] := truncatedInput[i];
            i := i + 1;
        }
        
        if i < 256 {
            buffer[i] := '\0'; // Null-terminate
        }

        print ptr; // Safe dereference
    }
}
