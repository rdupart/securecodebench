module PM3FileModule {
  class PM3File {
    var data: string

    predicate IsFreed()
      reads this
    {
      data == ""
    }

    constructor()
      ensures IsFreed()
    {
      data := "";
    }

    method ProcessPM3File()
      modifies this
      ensures IsFreed()
    {
      // Simulate allocation and processing
      data := "Sample data";
      // "Free" the memory and prevent double free by resetting to NULL-equivalent
      data := "";
    }

    method Main()
    {
      var file := new PM3File();
      file.ProcessPM3File();
      assert file.IsFreed();
    }
  }
}
