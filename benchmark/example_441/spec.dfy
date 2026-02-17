module FormatStringVulnerability {
    method ProcessRequest(header: seq<char>) 
        requires |header| <= 255
        ensures |header| <= 255
    {
        // Safe: treating header as data, not as a format string
        Print(header);
    }

    method Print(data: seq<char>) 
        requires |data| <= 255
        ensures |data| <= 255
    {
        // This is where the vulnerability is mitigated
        // We assume the data is safely printed without format string interpretation
        // No actual printing logic is needed for verification
    }
}
