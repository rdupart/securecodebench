module Matrix3D {
    predicate SafeCopy(srcSize: int, arraySize: int) {
        0 <= srcSize <= arraySize
    }

    method copyRawDataTo(dest: array<int>, src: array<int>, srcSize: int)
        requires 0 <= srcSize <= dest.Length
        requires 0 <= srcSize <= src.Length
        modifies dest
        ensures forall i :: 0 <= i < srcSize ==> dest[i] == src[i]
    {
        var i := 0;
        while i < srcSize
            invariant 0 <= i <= srcSize
            invariant forall j :: 0 <= j < i ==> dest[j] == src[j]
        {
            dest[i] := src[i];
            i := i + 1;
        }
    }
}
