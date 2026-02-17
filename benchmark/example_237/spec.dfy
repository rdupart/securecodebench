module KvmIoapic {
  const KVM_MAX_VCPU_ID: int := 256

  class KvmIoapic {
    var pending_eoi: int
    var destArr: array<int>

    predicate Valid()
      reads this
    {
      destArr.Length >= KVM_MAX_VCPU_ID
    }

    constructor ()
      ensures Valid()
      ensures pending_eoi == 0
    {
      pending_eoi := 0;
      destArr := new int[KVM_MAX_VCPU_ID];
    }

    method rtc_irq_eoi_tracking_reset()
      requires Valid()
      modifies this, destArr
      ensures pending_eoi == 0
      ensures Valid()
      ensures destArr == old(destArr)
      ensures forall i :: 0 <= i < KVM_MAX_VCPU_ID ==> destArr[i] == 0
    {
      pending_eoi := 0;
      var i := 0;
      while i < KVM_MAX_VCPU_ID
        invariant 0 <= i <= KVM_MAX_VCPU_ID
        invariant pending_eoi == 0
        invariant Valid()
        invariant destArr == old(destArr)
        invariant forall j :: 0 <= j < i ==> destArr[j] == 0
      {
        destArr[i] := 0;
        i := i + 1;
      }
    }
  }
}
