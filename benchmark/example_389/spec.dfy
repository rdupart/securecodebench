module TransferModule {
  class Account {
    var balance: int
    var allowance: int

    constructor(b: int, a: int)
      ensures balance == b
      ensures allowance == a
    {
      balance := b;
      allowance := a;
    }
  }

  method TransferFrom(from: Account?, to: Account?, value: int) returns (success: bool)
    requires from != null && to != null
    requires from != to
    requires value > 0
    modifies from, to
    ensures success ==> (
      from.balance == old(from.balance) - value &&
      from.allowance == old(from.allowance) - value &&
      to.balance == old(to.balance) + value
    )
    ensures !success ==> (
      from.balance == old(from.balance) &&
      from.allowance == old(from.allowance) &&
      to.balance == old(to.balance)
    )
  {
    if value > from.allowance || value > from.balance {
      success := false;
    } else {
      from.balance := from.balance - value;
      from.allowance := from.allowance - value;
      to.balance := to.balance + value;
      success := true;
    }
  }
}
