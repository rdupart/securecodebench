module FormatStringVulnerability {
    method ExecuteCommand(command: string) {
        var buffer := new string[256];
        // Assume command is user input
        // Vulnerable code: buffer := command; // Unsafe assignment
        // Safe code: buffer := command; // Proper handling needed
    }

    method Main() {
        var command := "malicious_input"; // Simulate user input
        ExecuteCommand(command);
    }
}
