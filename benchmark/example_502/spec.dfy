module BusContext {
  datatype OptionInt = None | Some(value: int)

  class BusContext {
    var data: OptionInt
    var lock: bool

    constructor()
      ensures data == OptionInt.None
      ensures lock == false
    {
      data := OptionInt.None;
      lock := false;
    }

    method msm_bus_floor_vote_context()
      modifies this
      ensures lock == false
      ensures data == None || data == Some(0)
    {
      if lock {
        // Ensure final state matches postconditions even if lock was already true.
        data := None;
        lock := false;
        return;
      }
      lock := true;
      if data != None {
        data := None;     // Simulate freeing the data
      } else {
        data := Some(0);  // Simulate allocating new data
      }
      lock := false;
    }
  }
}
