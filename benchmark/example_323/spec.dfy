module SCSIClientModule {

  class UserClient {
    var value: int
    constructor()
      ensures value == 0
    {
      value := 0;
    }
  }

  class SCSIClient {
    var id: int
    var userClient: UserClient?

    constructor(i: int, uc: UserClient?)
      ensures id == i
      ensures userClient == uc
    {
      id := i;
      userClient := uc;
    }

    method ProcessClient()
      requires userClient != null
      ensures true
    {
      // Safe to dereference because userClient is not null.
      var temp := userClient.value;
      temp := 42;
    }

    method SafeProcessClient()
      ensures true
    {
      if userClient == null {
        print "Error: userClient is null for client ID: ", id, "\n";
        return;
      }
      ProcessClient();
    }
  }

  method Main() {
    var client := new SCSIClient(1, null);
    client.SafeProcessClient();
  }
}
