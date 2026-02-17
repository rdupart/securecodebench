module SetRowSpec {
  // The row is valid if:
  // - width and height are positive,
  // - row is in [0, height),
  // - and |src| == width * height.
  predicate ValidRow(src: seq<int>, width: int, height: int, row: int) {
    width > 0 && height > 0 &&
    0 <= row < height &&
    |src| == width * height
  }

  // Shows r*w < h*w when 0 <= r < h and w > 0.
  lemma MulLt(r: int, h: int, w: int)
    requires 0 <= r < h
    requires w > 0
    ensures r*w < h*w
  {
    ghost var d := h - r;
    assert d > 0;
    assert r*w + d*w == h*w;
    assert r*w < r*w + d*w;
  }

  method SetRow(src: seq<int>, width: int, height: int, row: int)
    requires ValidRow(src, width, height, row)
    ensures true
  {
    var startIndex := row * width;
    assert startIndex >= 0;
    MulLt(row, height, width);
    assert startIndex < |src|;

    // Ensure we can safely add width
    assert row + 1 <= height;
    calc {
      startIndex + width;
      == row*width + width;
      == (row + 1)*width;
      <= height*width;
      == |src|;
    }

    // Slice out the row safely
    var rowElements := src[startIndex .. startIndex + width];
    // (Row processing would happen here)
  }
}
