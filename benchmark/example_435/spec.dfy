module FormatStringVulnerability {
    method SafeUnpack(input: seq<char>) returns (output: seq<char>)
        requires |input| <= 256
        ensures output == input
    {
        output := input; // Directly assign input to output
    }
}
