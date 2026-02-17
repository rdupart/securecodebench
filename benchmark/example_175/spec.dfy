module FormatStringVulnerability {
    method FixedFunction(input: string) {
        var buffer := input; // Assume input is safe
        print buffer; // Safe output
    }

    method Main() {
        var userInput := "Hello, World!";
        FixedFunction(userInput);
    }
}
