module GrantMap {
  class GrantMap {
    var refs: array<int>

    constructor(size: int)
      requires size >= 0
      ensures refs.Length == size
      ensures forall i :: 0 <= i < size ==> refs[i] == 0
    {
      refs := new int[size](_ => 0);
    }

    method MapGrantRef(index: int)
      requires 0 <= index < refs.Length
      modifies refs
      ensures refs[index] == 1
      ensures forall i :: 0 <= i < refs.Length && i != index ==> refs[i] == old(refs[i])
    {
      refs[index] := 1;
    }
  }
}
