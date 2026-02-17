module FormatStringVulnerability {

    predicate ContainsUnsafeFormatSpecifiers(input: seq<char>) 
    {
        exists i :: 0 <= i < |input| - 1 && input[i] == '%' && input[i + 1] != '%'
    }

    method SafePrint(input: seq<char>)
        requires !ContainsUnsafeFormatSpecifiers(input)
    {
        print input;
    }
}
