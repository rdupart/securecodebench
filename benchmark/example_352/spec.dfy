module FontFaceParser {
    method ParseFontFaceSrc(src: seq<char>) returns (fonts: array<string>)
        requires |src| >= 0
        ensures fonts.Length == 10
        ensures forall i :: 0 <= i < fonts.Length ==> |fonts[i]| < 256
    {
        var MAX_FONT_NAME_LENGTH := 256;
        fonts := new string[10];
        var fontCount := 0;

        // Split the input string by commas
        var tokens := Split(src, ',');

        // Iterate over tokens
        var i := 0;
        while i < |tokens| && fontCount < 10
            invariant 0 <= fontCount <= 10
            invariant forall j :: 0 <= j < fontCount ==> |fonts[j]| < MAX_FONT_NAME_LENGTH
        {
            if |tokens[i]| < MAX_FONT_NAME_LENGTH {
                fonts[fontCount] := tokens[i];
                fontCount := fontCount + 1;
            }
            i := i + 1;
        }

        // Fill remaining slots with empty strings to satisfy postcondition
        while fontCount < 10
            invariant 0 <= fontCount <= 10
            invariant forall j :: 0 <= j < fontCount ==> |fonts[j]| < MAX_FONT_NAME_LENGTH
        {
            fonts[fontCount] := "";
            fontCount := fontCount + 1;
        }
    }

    method Split(s: seq<char>, sep: char) returns (tokens: seq<seq<char>>)
        ensures forall token :: token in tokens ==> |token| >= 0
    {
        var start := 0;
        var result := [];

        for i := 0 to |s| {
            if i == |s| || (i < |s| && s[i] == sep) {
                if start < i {
                    result := result + [s[start..i]];
                }
                start := i + 1;
            }
        }
        return result;
    }
}
