module FormatStringVulnerability {
    method DisplayMessage(message: string)
        requires |message| > 0
    {
        // Simulate safe output by using a format specifier
        print("Message: {0}", message);
    }

    method Main() {
        var input := "User input: %s"; // Simulated user input
        DisplayMessage(input);
    }
}
