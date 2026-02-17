module DirectShowVulnerability {

  predicate ValidSize(size: int) {
    0 < size <= 1024 * 1024
  }

  method ProcessFile(filename: string)
    requires filename != ""
    ensures true
  {
    var data_size := ReadDataSize(filename);
    if !ValidSize(data_size) {
      // Reject sizes that are zero, negative, or excessively large.
      return;
    }
    var buffer := new int[data_size];
    ReadDataIntoBuffer(filename, buffer);
  }

  method ReadDataSize(filename: string) returns (size: int)
    requires filename != ""
    ensures size >= 0
  {
    // Placeholder implementation: In practice, data_size is read from the file
    size := 0;
  }

  method ReadDataIntoBuffer(filename: string, buffer: array<int>)
    requires filename != ""
    requires buffer.Length > 0
    modifies buffer
    ensures true
  {
    // Placeholder implementation: In practice, data is read into 'buffer'
  }
}
