module FormatStringVulnerability {
    method ExecuteCommand(cmd: string) {
        var buffer := new string[256];
        // Assume cmd is user input
        // Vulnerable if cmd is not sanitized
        print(cmd); // Vulnerable output
    }

    method Main() {
        var userInput := "malicious_input"; // Simulated user input
        ExecuteCommand(userInput);
    }
}
