module ShiftfsFile {
  class File {
    var refCount: int

    constructor()
      ensures refCount == 1
    {
      refCount := 1;
    }

    method GetRef()
      modifies this
      ensures refCount == old(refCount) + 1
    {
      refCount := refCount + 1;
    }

    method Release()
      modifies this
      requires refCount > 0
      ensures refCount == old(refCount) - 1
    {
      refCount := refCount - 1;
    }
  }

  method btrfs_ioctl_fd_replace(file: File, new_fd: int) returns (result: int)
    requires file.refCount > 0
    modifies file
    ensures result >= 0
    ensures file.refCount == old(file.refCount)
  {
    // Simulated operation that does not affect file.refCount.
    return 0;
  }

  method shiftfs_btrfs_ioctl_fd_replace(sfile: File, new_fd: int) returns (result: int)
    requires sfile.refCount > 0
    modifies sfile
    ensures result >= 0
    ensures sfile.refCount == old(sfile.refCount)
  {
    sfile.GetRef();
    result := btrfs_ioctl_fd_replace(sfile, new_fd);
    sfile.Release();
  }
}
