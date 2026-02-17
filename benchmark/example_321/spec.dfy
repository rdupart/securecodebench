module RegisterSetModule {
  // A register set may or may not provide a safe `get` handler
  datatype GetOp = Absent | Present(f: () -> int)

  class UserRegset {
    var core_note_type: int
    var n: int
    var size: int
    var getOp: GetOp

    constructor(c: int, n: int, size: int, g: GetOp)
      decreases *
    {
      core_note_type := c;
      this.n := n;
      this.size := size;
      getOp := g;
    }

    predicate IsActive(task: int) reads this {
      core_note_type > 0 && task >= 0
    }

    // The register set is safe to process iff a `get` function is present
    predicate HasGet() reads this {
      getOp.Present?
    }
  }

  // Only operate on a register set if it is active **and** provides `get`
  method FixedFunction(view: seq<UserRegset>, task: int)
    requires |view| > 1
    requires view[1].IsActive(task)
    requires view[1].HasGet()
    ensures true
  {
    var regset := view[1];

    match regset.getOp
      case Present(f) => {
        var result := f();           // safe: `get` is guaranteed to exist
      }
      case Absent => {
        assert false;                // unreachable by the pre-conditions
      }
  }
}
