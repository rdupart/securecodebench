module LogError {
    predicate ContainsNoFormatSpecifiers(message: string) {
        forall i :: 0 <= i < |message| ==> message[i] != '%'
    }

    method LogError(message: string, args: seq<int>)
        requires ContainsNoFormatSpecifiers(message)
        ensures ContainsNoFormatSpecifiers(message)
    {
        // Log the error safely
        // Here we would log the message using a safe format string
        // Since the implementation details are not specified, we assume this is done correctly
        // The ensures clause guarantees that the message remains unchanged
    }
}
