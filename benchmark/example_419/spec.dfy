module CredSSPModule {

  method ZeroArray(a: array<int>)
    modifies a
    ensures forall i :: 0 <= i < a.Length ==> a[i] == 0
  {
    var i := 0;
    while i < a.Length
      invariant 0 <= i <= a.Length
      invariant forall j :: 0 <= j < i ==> a[j] == 0
    {
      a[i] := 0;
      i := i + 1;
    }
  }

  class CredSSP {
    var context: object?
    var negoToken: array<int>
    var pubKeyAuth: array<int>
    var authInfo: array<int>

    constructor ()
      ensures context == null
    {
      context := null;
      negoToken := new int[256];
      pubKeyAuth := new int[256];
      authInfo := new int[256];
    }

    method FixedFunction()
      requires negoToken != pubKeyAuth
      requires negoToken != authInfo
      requires pubKeyAuth != authInfo
      modifies this, negoToken, pubKeyAuth, authInfo
      ensures context == null
      ensures forall i :: 0 <= i < negoToken.Length ==> negoToken[i] == 0
      ensures forall i :: 0 <= i < pubKeyAuth.Length ==> pubKeyAuth[i] == 0
      ensures forall i :: 0 <= i < authInfo.Length ==> authInfo[i] == 0
    {
      var nt := negoToken;
      var pa := pubKeyAuth;
      var ai := authInfo;
      context := null;
      ZeroArray(nt);
      ZeroArray(pa);
      ZeroArray(ai);
    }
  }
}
