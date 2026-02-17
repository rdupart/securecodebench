module MP4Box {
  // Upper bound on the allowed box size
  const MAX_SIZE := 65535

  class MP4_Box {
    var i_size: int
    var p_string: seq<char>

    constructor(size: int)
      requires 8 <= size <= MAX_SIZE
      ensures i_size == size
      ensures |p_string| == 0
    {
      i_size := size;
      p_string := [];
    }
  }

  method FixedFunction(box: MP4_Box)
    requires 8 <= box.i_size <= MAX_SIZE
    modifies box
    ensures |box.p_string| > 0
    ensures box.i_size == old(box.i_size)
  {
    // Allocate a non-empty sequence to model safe memory allocation
    box.p_string := ['A','l','l','o','c','a','t','e','d',' ','M','e','m','o','r','y'];
  }
}
