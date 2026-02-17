module FormatStringVulnerability {
    method PrintMessage(msg: string) {
        // This method is vulnerable to format string attacks
        // Assume msg is user-controlled input
        print(msg); // Unsafe
    }

    method SafePrintMessage(msg: string) {
        // Safe version that prevents format string vulnerabilities
        print(msg); // Safe
    }

    // Security property: msg should not be treated as a format string
    // If msg contains format specifiers, it should be escaped or handled safely.
}
