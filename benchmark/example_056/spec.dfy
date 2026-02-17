module FEBlend {
  class FEBlend {
    var inputs: seq<int>
    var count: int

    constructor (inputs: seq<int>, count: int)
      requires 0 <= count <= |inputs|
    {
      this.inputs := inputs;
      this.count := count;
    }

    method Apply() returns (output: seq<int>)
      requires 0 <= count <= |inputs|
      ensures |output| == count
      ensures output == inputs[..count]
    {
      output := [];
      var i := 0;
      while i < count
        invariant 0 <= i <= count
        invariant |output| == i
        invariant output == inputs[..i]
      {
        output := output + [inputs[i]];
        i := i + 1;
      }
    }
  }
}
