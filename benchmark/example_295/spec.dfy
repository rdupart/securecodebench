module VfioAllocation {
  class VfioDevice {
    var ctx: array?<int>
  }

  function IsIrqNone(): bool
    reads {}
  { false }

  method AllocateIrqContext(vdev: VfioDevice, nvec: int) returns (result: int)
    requires nvec >= 0
    modifies vdev
    ensures result == 0 || result == -1 || result == -12
    ensures result == 0 ==> vdev.ctx != null && vdev.ctx.Length == nvec
    ensures result == -12 ==> (nvec > 0 && 4 * nvec > 2147483647)
  {
    if IsIrqNone() {
      result := -1; // EINVAL
      return;
    }

    // Overflow-safe check for 4*nvec > 2^31-1 without multiplying
    if nvec > 0 && 2147483647 / nvec < 4 {
      result := -12; // ENOMEM
      return;
    }

    vdev.ctx := new int[nvec];
    result := 0;
  }
}
