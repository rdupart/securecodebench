module KbasepVinstr {
  method kbasep_vinstr_attach_client(client_count: int) returns (clients: array<int>)
    requires client_count >= 0
    requires client_count <= (2147483647 / 4)
    ensures clients.Length == client_count * 4
    ensures forall i :: 0 <= i < client_count ==> clients[i] == i
  {
    var size := client_count * 4;
    clients := new int[size];
    var i := 0;
    while i < client_count
      invariant 0 <= i <= client_count
      invariant forall j :: 0 <= j < i ==> clients[j] == j
    {
      clients[i] := i;
      i := i + 1;
    }
  }
}
