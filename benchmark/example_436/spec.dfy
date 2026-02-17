module FormatStringVulnerability {
    method SetPrompt(input: string) {
        // Ensures that input is treated as a string and not as a format string
        var prompt := input;
        print prompt; // Safe output
    }

    method Main() {
        var userInput := "malicious input"; // Simulated user input
        SetPrompt(userInput);
    }
}
