module CommandInjectionExample {
    method ExecuteCommand(command: string)
        requires NoSemicolons(command)
        ensures NoSemicolons(command)
    {
        // Placeholder for command execution logic
    }

    predicate NoSemicolons(command: string)
    {
        forall i :: 0 <= i < |command| ==> command[i] != ';'
    }
}
