module FormatStringVulnerability {
    method conio_writestr(input: string) 
        requires |input| <= 256
        ensures true
    {
        // Safe usage of input as a plain string
        Print(input);
    }

    method Print(buffer: string)
        ensures true
    {
        // Simulate printing the buffer safely
        // In a real scenario, this would output the buffer to a console or log
    }

    method Main() {
        var attacker_input := "%x%x%x%x%x%x%x%x";
        conio_writestr(attacker_input); // This is now safe
    }
}
