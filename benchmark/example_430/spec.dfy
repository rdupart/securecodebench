module YajlStringDecode {
    predicate SafeString(input: seq<char>, maxLength: int) {
        |input| <= maxLength
    }

    method YajlStringDecode(input: seq<char>) returns (buffer: array<char>)
        requires SafeString(input, 256)
        ensures buffer.Length == 256
        ensures forall i :: 0 <= i < |input| ==> buffer[i] == input[i]
        ensures forall i :: |input| <= i < buffer.Length ==> buffer[i] == '\0'
    {
        buffer := new char[256];
        var lengthToCopy := if |input| < 256 then |input| else 256;
        var i := 0;
        while i < lengthToCopy
            invariant 0 <= i <= lengthToCopy
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }

        // Fill the rest of the buffer with null characters
        while i < buffer.Length
            invariant lengthToCopy <= i <= buffer.Length
            invariant forall j :: 0 <= j < lengthToCopy ==> buffer[j] == input[j]
            invariant forall j :: lengthToCopy <= j < i ==> buffer[j] == '\0'
        {
            buffer[i] := '\0';
            i := i + 1;
        }
    }
}
