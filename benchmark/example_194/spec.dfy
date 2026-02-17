module LLDPFormatString {
    method ProcessLLDPMessage(message: string)
        requires |message| > 0
    {
        // Print the message directly without format specifiers
        print("{0}", message);
    }

    method Main() {
        var user_input := "User provided message: %s\n";
        ProcessLLDPMessage(user_input);
    }
}
