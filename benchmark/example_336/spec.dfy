module UDisksLog {
    predicate NoFormatSpecifiers(format: string) {
        forall i :: 0 <= i < |format| - 1 ==> format[i] != '%' || format[i + 1] == '%'
    }

    method Log(format: string, args: seq<string>)
        requires NoFormatSpecifiers(format)
    {
        // Log the message safely
    }
}
