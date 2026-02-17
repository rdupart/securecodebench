module CVE_2016_3945 {
    predicate SafeBufferSize(width: int, height: int, bpp: int) {
        width * height * bpp <= 0xFFFFFFFF
    }

    method cvt_by_strip(width: int, height: int, bpp: int) 
        requires 0 < width <= 0xFFFFFFFF
        requires 0 < height <= 0xFFFFFFFF
        requires 0 < bpp <= 0xFFFFFFFF
        requires SafeBufferSize(width, height, bpp)
        ensures SafeBufferSize(width, height, bpp)
    {
        // The method body can be empty as we are only interested in the specification
    }
}
