module KeyringModule {
    class Keyring {
        var dead: bool
        var mutex: bool

        constructor() {
            dead := false;
            mutex := false;
        }

        method AcquireLock() 
            requires !mutex
            modifies this
            ensures mutex
        {
            mutex := true;
        }

        method ReleaseLock() 
            requires mutex
            modifies this
            ensures !mutex
        {
            mutex := false;
        }

        method FindKeyringByName(name: string) returns (result: bool)
            requires !dead && mutex
            ensures result == !dead
        {
            return !dead;
        }

        method KeyCleanup() 
            requires mutex
            modifies this
            ensures dead
        {
            dead := true;
        }
    }
}
