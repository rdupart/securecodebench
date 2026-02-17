module PNGGrayScale {
    method png_rgb_to_gray(rgb: array<int>, gray: array<int>, width: int, height: int)
        requires 0 <= width && 0 <= height
        requires rgb.Length == width * height * 3
        requires gray.Length == width * height
        ensures forall i :: 0 <= i < width * height ==> gray[i] == (rgb[i * 3] * 299 + rgb[i * 3 + 1] * 587 + rgb[i * 3 + 2] * 114) / 1000
        modifies gray
    {
        var i := 0;
        while i < width * height
            invariant 0 <= i <= width * height
            invariant forall j :: 0 <= j < i ==> gray[j] == (rgb[j * 3] * 299 + rgb[j * 3 + 1] * 587 + rgb[j * 3 + 2] * 114) / 1000
        {
            gray[i] := (rgb[i * 3] * 299 + rgb[i * 3 + 1] * 587 + rgb[i * 3 + 2] * 114) / 1000;
            i := i + 1;
        }
    }
}
