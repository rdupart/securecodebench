module VirtualFileEx {
  const CMaxInt: int := 2147483647

  predicate SafeNumFiles(num_files: int) {
    0 <= num_files && num_files <= CMaxInt / 2
  }

  method virtual_file_ex(num_files: int) returns (success: bool)
    requires SafeNumFiles(num_files)
    ensures success ==> SafeNumFiles(num_files)
  {
    success := true;
  }
}
