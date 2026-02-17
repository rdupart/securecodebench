module CJSON {
  class CJSON {
    var content: string
    var is_deleted: bool

    constructor(s: string)
      ensures !is_deleted
    {
      content := s;
      is_deleted := false;
    }

    method Delete() 
      modifies this
      ensures is_deleted
    {
      if !is_deleted {
        is_deleted := true;
      }
    }

    method Print() 
      modifies this
      ensures is_deleted
    {
      if !is_deleted {
        print content;
        Delete();
      }
    }
  }

  method Main() {
    var item := new CJSON("Hello, World!");
    item.Print();
    // Calling Print() again won't cause a double free because Delete() is only executed once.
    // item.Print(); 
  }
}
