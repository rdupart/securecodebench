module CertificateModule {
  class Certificate {
    var data: seq<char>

    constructor(d: seq<char>)
      ensures data == d
    {
      data := d;
    }

    method Process() 
      modifies this
      ensures data == []
    {
      // Simulate processing: print the certificate data
      print "Processing certificate data: ";
      print data;
      data := [];
    }
  }

  method Main() {
    var cert: Certificate := new Certificate("Sample Certificate Data");
    cert.Process();
  }
}
