module LoadVarsModule {

  datatype Option<T> = None | Some(value: T)

  class LoadVars {
    var data: Option<string>

    constructor()
      ensures data == None
    {
      data := None;
    }

    method Decode() 
      modifies this
      ensures data == None
    {
      // Simulate loading data
      data := Some("Sensitive Data");

      // Safely use data before clearing
      match data {
        case Some(d) =>
          print d;
        case None =>
          print "No data";
      }

      // Clear data to avoid use-after-free
      data := None;
    }
  }

  method Main() {
    var lv := new LoadVars();
    lv.Decode();
  }
}
