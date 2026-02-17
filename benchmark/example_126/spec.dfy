module CVE_2014_0502 {

  class Resource {
    var data: array?<int>  // nullable to model NULL after free

    constructor()
      ensures data == null
    {
      data := null;
    }

    method ProcessResource()
      modifies this
      ensures data == null
    {
      // allocate
      data := new int[10];

      // use the resource without needing to mutate its contents
      var n := data.Length;
      assert n == 10;

      // free and nullify to prevent double-free
      data := null;
    }
  }

  method Main()
  {
    var res := new Resource();
    res.ProcessResource();
    assert res.data == null;
  }
}
