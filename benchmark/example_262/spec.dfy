module TouchPanelModule {

  // A touch-panel object that can be freed exactly once.
  class TouchPanel {
    var data: array?<int>
    var isFreed: bool

    constructor(d: array<int>)
      ensures data == d
      ensures !isFreed
    {
      data := d;
      isFreed := false;
    }

    // Free the underlying memory; may be called at most once.
    method FreeTouchPanel()
      requires !isFreed
      modifies this
      ensures isFreed
      ensures data == null
    {
      // (conceptual) mutex protects this critical section
      data := null;
      isFreed := true;
    }
  }

  method Main()
    ensures true
  {
    var arr := new int[10];
    var tp := new TouchPanel(arr);
    tp.FreeTouchPanel();
  }
}
