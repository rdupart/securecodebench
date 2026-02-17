module CacheEntry {
  class CacheEntry {
    var offset: int
    var data: seq<char>

    constructor(o: int, d: seq<char>) 
      ensures offset == o && data == d
    {
      offset := o;
      data := d;
    }

    method ProcessCacheEntry() 
      requires 0 <= offset < 100
      modifies this
      ensures |data| == 0
    {
      var temp_data := data;
      // Access the data before clearing it
      print temp_data;
      // Clear the data to prevent use-after-free
      data := [];
    }
  }
}
