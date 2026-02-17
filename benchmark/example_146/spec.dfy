module GdImageModule {
  class GdImage {
    var thick: int
    var alphaBlendingFlag: int
    var sx: int
    var sy: int

    constructor(t: int, abf: int, s: int, sy: int)
    {
      thick := t;
      alphaBlendingFlag := abf;
      sx := s;
      this.sy := sy;
    }
  }

  method FixedFunction(sx: int, sy: int)
    requires sx >= 0 && sy >= 0
    requires sx < 2147483648 && sy < 2147483648
    ensures sx < 2147483648 && sy < 2147483648
  {
    if CheckOverflow(4, sx) || CheckOverflow(4, sy) {
      return;
    }
    var im := new GdImage(0, 0, sx, sy);
    // Further processing...
  }

  function CheckOverflow(size: int, value: int): bool
    requires size > 0
  {
    value >= 2147483648 / size
  }
}
