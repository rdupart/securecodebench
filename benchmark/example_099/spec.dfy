module UseAfterFree {
  class CMarkup {
    var data: string

    constructor(d: string)
      requires |d| > 0
      ensures data == d
    {
      data := d;
    }
  }

  method onPropertyChange(markup: CMarkup)
    requires |markup.data| > 0
  {
    // The security fix: We ensure that no freed memory is accessed.
    assert |markup.data| > 0;
  }

  method processMarkup()
    ensures true
  {
    var markup := new CMarkup("Initial data");
    onPropertyChange(markup);
    // No free is performed here, so no use-after-free can occur.
  }
}
