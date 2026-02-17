module VulnerableModule {
    method FixedFunction(userInput: seq<char>) returns (result: int)
        requires |userInput| <= 64
        ensures result == 0
    {
        var buffer: array<char> := new char[64];
        var length := |userInput|;
        var i: int := 0;

        // Safely copy userInput to buffer
        while i < length
            invariant 0 <= i <= length
            invariant i <= 64
            invariant |userInput| <= 64
        {
            buffer[i] := userInput[i];
            i := i + 1;
        }
        
        result := 0;
    }
}
