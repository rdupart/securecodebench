module DnsQueryModule {

  // Optional string used to avoid null dereference
  datatype OptionString = Some(s: string) | None

  class DnsQuery {
    var name: OptionString
    var query_type: int

    constructor(n: OptionString, qt: int)
      ensures name == n
      ensures query_type == qt
    {
      name := n;
      query_type := qt;
    }

    // Model processing without ever dereferencing a null reference.
    // In Dafny, 'string' is not nullable, so we avoid "response != null".
    method ProcessDnsResponse(response: string) returns (processed: bool)
      ensures processed ==> name.Some?
    {
      match name
      case None =>
        processed := false;
      case Some(s) =>
        if response == "valid_response" {
          processed := true;
        } else {
          processed := false;
        }
    }
  }

  method Main()
    ensures true
  {
    var query := new DnsQuery(None, 0);
    var ok := query.ProcessDnsResponse("invalid_response");
    assert ok == false;
  }
}
