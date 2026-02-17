module IntegerOverflowExample {
    method FixedFunction(input: nat) returns (buffer: array<char>)
        requires input <= 0xFFFFFFFF / 4
        ensures buffer.Length == input * 4
        ensures forall i :: 0 <= i < buffer.Length ==> buffer[i] == 'A'
    {
        var size := input * 4;
        buffer := new char[size];
        var i: int := 0;
        while i < size
            invariant 0 <= i <= size
            invariant forall j :: 0 <= j < i ==> buffer[j] == 'A'
        {
            buffer[i] := 'A';
            i := i + 1;
        }
    }
}
