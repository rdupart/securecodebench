module CifsClose {
  class CifsFile {
    var filp: File?

    constructor(f: File?)
      ensures filp == f
    {
      this.filp := f;
    }

    method Close()
      requires this.filp != null
      requires this.filp.f_op != null
    {
      this.filp.f_op.release(this.filp);
    }
  }

  class File {
    var f_op: FileOp?

    constructor(op: FileOp?)
      ensures f_op == op
    {
      this.f_op := op;
    }
  }

  class FileOp {
    method release(f: File)
    {
      // No implementation needed for this spec
    }
  }
}
