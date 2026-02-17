module BMPProcessing {
    method ProcessBMPData(data: seq<bv8>) 
        requires |data| >= 54 // Ensure data length is sufficient for BMP header
        requires ValidDimensions(data)
        requires ValidPixelDataSize(data)
    {
        // Safe processing of pixel data (omitted for brevity)
    }

    predicate ValidDimensions(data: seq<bv8>) 
        requires |data| >= 26
    {
        var width := BitCastInt(data[18..22]);
        var height := BitCastInt(data[22..26]);
        0 < width <= 10000 && 0 < height <= 10000
    }

    predicate ValidPixelDataSize(data: seq<bv8>) 
        requires |data| >= 54
    {
        var width := BitCastInt(data[18..22]);
        var height := BitCastInt(data[22..26]);
        var pixelDataSize := width * height * 3;
        54 <= |data| && |data| >= 54 + pixelDataSize
    }

    function BitCastInt(bytes: seq<bv8>): int
        requires |bytes| == 4
    {
        var b0 := bytes[0] as int;
        var b1 := bytes[1] as int;
        var b2 := bytes[2] as int;
        var b3 := bytes[3] as int;
        b0 + b1 * 256 + b2 * 256 * 256 + b3 * 256 * 256 * 256
    }
}
