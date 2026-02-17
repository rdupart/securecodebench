module UseAfterFreeExample {
  class Document {
    var data: string

    constructor(d: string)
      requires |d| > 0
      ensures data == d
      ensures |data| > 0
    {
      data := d;
    }

    method Process()
      modifies this
      ensures data == ""
    {
      // Simulate processing, then safely "free" the data
      print "Processing document: " + data + "\n";
      data := "";                       // nullify the pointer
    }
  }

  method CreateDocument()
  {
    var doc := new Document("This is a test document.");
    doc.Process();

    if |doc.data| > 0 {
      print "Document data after processing: " + doc.data + "\n";
    } else {
      print "Document data has been freed.\n";
    }
  }
}
