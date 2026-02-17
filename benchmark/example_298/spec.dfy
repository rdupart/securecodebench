module IntegerOverflowExample {
  const INT_MAX: int := 2147483647

  method ProcessLayout(width: int, height: int)
    requires width > 0 && height > 0
    ensures (width <= INT_MAX / height) ==> (width * height <= INT_MAX)
  {
    if width > INT_MAX / height {
      print "Error: Integer overflow detected.";
      return;
    }
    var area := width * height;
    print "Area: ", area;
  }

  method Main() {
    var width := 2000000000;
    var height := 2000000000;
    ProcessLayout(width, height);
  }
}
