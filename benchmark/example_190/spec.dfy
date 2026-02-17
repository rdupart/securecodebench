module FormatStringVulnerability {
    method appGet(hook: string) {
        var buffer := hook; // Unsafe handling of input
        print buffer; // Vulnerable to format string attack
    }

    method Main() {
        var maliciousInput := "%x %x %x %x"; // Example input
        appGet(maliciousInput);
    }
}
