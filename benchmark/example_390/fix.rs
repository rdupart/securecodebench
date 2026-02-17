struct Account {
    balance: u32,
}

fn transfer_from(from: &mut Account, to: &mut Account, amount: u32) -> Result<(), &'static str> {
    if from.balance < amount {
        return Err("Not enough balance");
    }
    if from.balance.checked_sub(amount).is_none() {
        return Err("Underflow detected");
    }
    from.balance -= amount;
    to.balance += amount;
    Ok(())
}

fn main() {
    let mut alice = Account { balance: 100 };
    let mut bob = Account { balance: 0 };

    // Attempt to transfer 150 tokens from Alice to Bob
    match transfer_from(&mut alice, &mut bob, 150) {
        Ok(_) => println!("Transfer successful!"),
        Err(e) => println!("Transfer failed: {}", e),
    }
    println!("Alice's balance: {}, Bob's balance: {}", alice.balance, bob.balance);
}
