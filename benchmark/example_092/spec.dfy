module UseAfterFreeExample {
  class Timer {
    method Callback() {}
  }

  class Document {
    var geolocationTimer: Timer?  // Removed unnecessary semicolon

    constructor() 
      ensures geolocationTimer == null
    {
      geolocationTimer := null;
    }

    method Delete() 
      modifies this
      ensures geolocationTimer == null
    {
      if geolocationTimer != null {
        geolocationTimer := null; // Properly nullify
      }
    }

    method TriggerGeolocation() 
      requires geolocationTimer == null
    {
      // No action needed, safe as geolocationTimer is null
    }
  }

  method Main() 
    ensures true
  {
    var doc := new Document();
    doc.Delete();
    doc.TriggerGeolocation(); // Safe, will not execute callback
  }
}
