module FormatStringVulnerability {
    method PrintUrl(url: seq<char>)
        requires |url| > 0
        ensures |url| > 0
    {
        // Safe: using a specific format string to avoid format string vulnerabilities
        var formattedUrl := Format("URL: {0}", url);
        Print(formattedUrl);
    }

    method Main(args: seq<seq<char>>)
        requires |args| >= 2 && |args[1]| > 0
        ensures |args| >= 2
    {
        if |args| != 2 {
            Print(['U', 's', 'a', 'g', 'e', ':', ' ', '<', 'i', 'p', 'p', '-', 'u', 'r', 'l', '>']);
            return;
        }
        PrintUrl(args[1]);
    }

    method Print(message: seq<char>)
        requires |message| > 0
        ensures |message| > 0
    {
        // Simulate printing to console
        // In a real system, this would output to a console or log
    }

    method Format(format: seq<char>, arg: seq<char>) returns (result: seq<char>)
        requires |format| > 0 && |arg| > 0
        ensures |result| > 0
    {
        // Simple implementation of a format function
        result := format + arg;
    }
}
