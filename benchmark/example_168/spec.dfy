module LocaleTag {
  // A locale tag is considered valid only if it is in this fixed list.
  predicate IsValidTag(tag: seq<char>)
  {
    tag == "art-lojban" ||
    tag == "i-klingon" ||
    tag == "i-lux"
  }

  // Total, side-effect–free function that returns a safe, bounded string.
  // If the input tag is recognised we return the constant "valid tag",
  // otherwise we return the empty sequence, thereby avoiding any
  // possibility of reading past the end of a string buffer.
  function getPreferredTag(tag: seq<char>): seq<char>
    requires |tag| > 0
    ensures IsValidTag(tag) ==> getPreferredTag(tag) == "valid tag"
    ensures !IsValidTag(tag) ==> getPreferredTag(tag) == []
  {
    if IsValidTag(tag) then "valid tag" else []
  }

  // Proof that getPreferredTag behaves exactly as specified.
  lemma ValidTagProperty(tag: seq<char>)
    requires |tag| > 0
  {
    if IsValidTag(tag) {
      assert getPreferredTag(tag) == "valid tag";
    } else {
      assert getPreferredTag(tag) == [];
    }
  }
}
