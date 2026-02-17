module BluetoothVulnerability {
  // This method prints the device name safely. In case the device name
  // contains any format specifier (except "%%"), it prints an error message.
  // The caller must ensure that the device name is no longer than 256 characters.
  method ProcessDeviceName(deviceName: seq<char>)
    requires |deviceName| <= 256
  {
    if ContainsFormatSpecifier(deviceName) {
      print "Error: Invalid device name format.";
    } else {
      // Using a literal format string to safely print the device name.
      print "Device name: ";
      print deviceName;
    }
  }

  // Predicate to check whether a sequence of characters contains a spurious '%'
  // that is not immediately followed by another '%'. That is, it finds any
  // instance where a format specifier might be incorrectly used.
  predicate ContainsFormatSpecifier(s: seq<char>) {
    exists i :: 0 <= i < |s| - 1 && s[i] == '%' && s[i + 1] != '%'
  }
}
