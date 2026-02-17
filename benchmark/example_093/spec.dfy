module UseAfterFreeExample {

  // A simple stylesheet abstraction whose data can be safely “freed”
  class StyleSheet {
    var data: string

    constructor()
      ensures data == ""
    {
      data := "";
    }

    // “Free” the data by resetting it to the empty string.
    // After this call, any attempt to read data yields "".
    method FreeData()
      modifies this
      ensures data == ""
    {
      data := "";
    }
  }

  // External helper that frees a given StyleSheet.
  // Post-condition guarantees the data field is reset,
  // preventing any use-after-free behaviour.
  method FreeSheet(sheet: StyleSheet)
    modifies sheet
    ensures sheet.data == ""
  {
    sheet.FreeData();
  }
}
