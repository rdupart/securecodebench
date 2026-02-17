module BlkcgInitQueue {
  datatype IntOpt = Nil | Val(i: int)

  class RootRL {
    var blkg: IntOpt

    constructor ()
      ensures blkg == Nil
    {
      blkg := Nil;
    }
  }

  class Queue {
    var root_blkg: IntOpt
    var root_rl: RootRL

    constructor ()
      ensures root_blkg == Nil
      ensures root_rl.blkg == Nil
    {
      root_blkg := Nil;
      root_rl := new RootRL();
    }
  }

  method blkcg_init_queue(q: Queue, preloaded: bool)
    modifies q, q.root_rl
    ensures q.root_blkg == (if preloaded then Val(0) else Nil)
    ensures q.root_rl.blkg == (if preloaded then Val(0) else Nil)
  {
    if preloaded {
      var new_blkg: IntOpt := Val(0);
      q.root_blkg := new_blkg;
      q.root_rl.blkg := new_blkg;
    } else {
      // Error case: avoid double free by leaving everything Nil
      q.root_blkg := Nil;
      q.root_rl.blkg := Nil;
    }
  }
}
