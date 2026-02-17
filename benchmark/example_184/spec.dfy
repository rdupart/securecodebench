module CertificateModule {
  class Certificate {
    var subject_alternate_names: seq<string>
    var count: int

    predicate Valid()
      reads this
    {
      count == |subject_alternate_names| && count >= 0
    }

    constructor ()
      ensures subject_alternate_names == []
      ensures count == 0
      ensures Valid()
    {
      subject_alternate_names := [];
      count := 0;
    }

    method ImportCertificate(new_count: int) returns (ok: bool)
      requires new_count >= 0
      requires Valid()
      modifies this
      ensures Valid()
      ensures ok ==> (count == new_count)
      ensures !ok ==> (subject_alternate_names == old(subject_alternate_names) && count == old(count))
    {
      if new_count < count {
        ok := false;
      } else {
        subject_alternate_names := seq(new_count, _ => "");
        count := new_count;
        ok := true;
      }
    }

    method FreeCertificate()
      requires Valid()
      modifies this
      ensures subject_alternate_names == []
      ensures count == 0
      ensures Valid()
    {
      subject_alternate_names := [];
      count := 0;
    }
  }
}
