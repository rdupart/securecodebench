module FormatStringVulnerability {
    predicate ContainsFormatSpecifiers(message: seq<char>) {
        // Check for the presence of '%' character
        exists i :: 0 <= i < |message| && message[i] == '%'
    }

    method SafeLogMessage(message: seq<char>)
        requires !ContainsFormatSpecifiers(message)
        requires |message| <= 256
    {
        var buffer := new char[256];
        Print(buffer, message);
    }

    method Print(buffer: array<char>, message: seq<char>)
        requires buffer.Length == 256
        requires |message| <= buffer.Length
    {
        // Hypothetical print function that safely logs the message
        // Assume it safely logs the message
    }
}
