module TransferModule {
  class Account {
    var balance: int

    constructor(b: int)
      requires b >= 0
      ensures balance == b
    {
      balance := b;
    }

    method TransferFrom(to: Account, amount: int) returns (success: bool)
      requires to != this          // prevent aliasing so post-conditions hold
      requires amount >= 0
      modifies this, to
      ensures success ==> balance == old(balance) - amount
      ensures success ==> to.balance == old(to.balance) + amount
      ensures !success ==> balance == old(balance) && to.balance == old(to.balance)
    {
      if amount <= balance {
        balance := balance - amount;
        to.balance := to.balance + amount;
        success := true;
      } else {
        success := false;
      }
    }
  }
}
