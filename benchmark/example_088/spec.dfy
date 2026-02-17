module FlashObjectModule {
  class FlashObject {
    var data: seq<char>

    constructor(d: seq<char>)
      ensures data == d
    {
      data := d;
    }

    method Unload() modifies this
      ensures data == []
    {
      data := [];
    }

    method Access() returns (result: seq<char>)
      ensures result == data
    {
      result := data;
    }
  }

  method Main() {
    var flash := new FlashObject("Flash content");
    var content := flash.Access();
    assert content == "Flash content";
    flash.Unload();
    content := flash.Access();
    assert content == [];
  }
}
