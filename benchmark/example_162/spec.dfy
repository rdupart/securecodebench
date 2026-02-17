module FormatStringVulnerability {
    method Authenticate(username: string) {
        var buffer := "User " + username + " logged in";
        print buffer; // This line is safe in Dafny
    }

    method Main() {
        Authenticate("user123"); // Safe call
        Authenticate("%08x.AAAA.%08x.%08x"); // Unsafe call, but for demonstration
    }
}
