module FormatStringVulnerability {
    method SafeFunction(input: string) {
        // This method safely prints the input without format string vulnerabilities
        print(input);
    }

    method TestVulnerability() {
        var maliciousInput := "%x %x %x %x";
        // This call would be unsafe
        // print(maliciousInput);
    }
}
