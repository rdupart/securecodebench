module FormatStringVulnerability {
    method Authenticate(username: string) {
        var buffer := "User " + username + " authenticated";
        print buffer; // Unsafe: directly using user input
    }

    method Main() {
        var malicious_username := "%25s%25p%25x%25n";
        Authenticate(malicious_username); // This call is unsafe
    }
}
