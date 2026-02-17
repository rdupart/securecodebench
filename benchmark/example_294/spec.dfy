module VfioPciAllocation {

  class VfioDevice {
    var ctx: array?<int>

    constructor ()
      ensures ctx == null
    {
      ctx := null;
    }
  }

  method AllocateIrqContext(vdev: VfioDevice, nvec: int) returns (res: int)
    requires nvec >= 0
    modifies vdev
    ensures res == 0 ==> vdev.ctx != null && vdev.ctx.Length == nvec
    ensures res != 0 ==> vdev.ctx == null
  {
    vdev.ctx := new int[nvec];
    res := 0;
  }
}
