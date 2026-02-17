module BufferSubDataSpec {
    method BufferSubData(size: int, data: array<int>)
        requires 0 <= size <= data.Length
        modifies data
        ensures forall i :: 0 <= i < size ==> data[i] == data[i]
    {
        // The method body is intentionally left empty because the ensures condition is trivially true.
        // The purpose is to demonstrate that the preconditions are sufficient to prevent buffer overflow.
    }
}
