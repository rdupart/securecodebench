module ImageProcessing {
    predicate ValidSize(size: int) {
        0 <= size <= 1024
    }

    method ProcessImageData(data: seq<bv8>, size: int) 
        requires ValidSize(size)
        requires |data| >= size
        ensures size <= 1024
    {
        var buffer: array<bv8> := new bv8[1024];
        var i := 0;
        while i < size
            invariant 0 <= i <= size
            invariant ValidSize(size)
        {
            buffer[i] := data[i];
            i := i + 1;
        }
        if size < 1024 {
            buffer[size] := 0;
        }
        print "Processed image data";
    }
}
