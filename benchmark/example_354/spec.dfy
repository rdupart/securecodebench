module TSObjPrint {

  class Bio {
    var content: seq<char>

    constructor() {
      content := [];
    }

    method write_all(text: seq<char>)
      modifies this
      ensures content == old(content) + text
    {
      content := content + text;
    }
  }

  class Asn1Object {
    var text: seq<char>

    constructor(text: seq<char>) {
      this.text := text;
    }

    method to_string() returns (result: seq<char>)
      ensures result == text
    {
      result := text;
    }
  }

  method FixedFunction(bio: Bio, obj: Asn1Object) returns (result: int)
    modifies bio
    ensures result == 1
    ensures |bio.content| == old(|bio.content|) + |obj.text| + 1
  {
    var obj_txt := obj.to_string();
    bio.write_all(obj_txt);
    bio.write_all(['\n']);
    return 1;
  }
}
