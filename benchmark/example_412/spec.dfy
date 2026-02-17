module WDDXFix {
  class Zval {
    var str: string
    var len: int

    constructor (s: string, l: int)
      requires l >= 0
      ensures str == s && len == l
    {
      str := s;
      len := l;
    }
  }

  method php_base64_decode(input: string, length: int) returns (result: string, new_len: int)
    requires length >= 0
    ensures (result == "" && new_len == 0) || (result == input && new_len == length)
    ensures new_len >= 0
  {
    if length == 0 {
      result := ""; new_len := 0;
    } else {
      result := input; new_len := length;
    }
  }

  method fixed_function(ent1: Zval)
    requires ent1.len >= 0
    modifies ent1
    ensures ent1.len >= 0
    ensures ent1.str == "" ==> ent1.len == 0
  {
    var dec, dec_len := php_base64_decode(ent1.str, ent1.len);
    if dec != "" {
      ent1.str := dec;
      ent1.len := dec_len;
    } else {
      ent1.str := "";
      ent1.len := 0;
    }
  }
}
