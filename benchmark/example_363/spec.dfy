module TIFFModule {
    class TIFFField {
        var field_tag: int
        var field_offset: int

        constructor(tag: int, offset: int) {
            field_tag := tag;
            field_offset := offset;
        }
    }

    class TIFFDirectory {
        var fields: seq<TIFFField>

        constructor(f: seq<TIFFField>) {
            fields := f;
        }

        method tagCompare(a: TIFFField, b: TIFFField) returns (result: int)
            requires a in fields && b in fields
            ensures result == a.field_tag - b.field_tag
        {
            result := a.field_tag - b.field_tag;
        }

        method isValidFieldTag(tag: int) returns (valid: bool)
            ensures valid == (0 <= tag < |fields|)
        {
            valid := 0 <= tag < |fields|;
        }
    }
}
