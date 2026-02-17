module PlistFreeData {
  class PlistNode {
    var node_type: int
    var key: string  // empty string represents "nullified"

    constructor(t: int, k: string)
      ensures node_type == t
      ensures key == k
    {
      node_type := t;
      key := k;
    }

    method FreeData()
      modifies this
      ensures node_type != 1 || key == ""
    {
      if node_type == 1 {
        // Nullify the key to prevent use-after-free (modeled as empty string)
        key := "";
      }
    }
  }

  method Main()
    ensures true
  {
    var node := new PlistNode(1, "testkey");
    node.FreeData();
  }
}
