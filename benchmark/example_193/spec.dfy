module FormatStringVulnerability {
    method ExecuteCommand(command: string) {
        // Ensures that command is treated safely
        var buffer := command;
        print buffer; // Unsafe if command is not sanitized
    }

    method Main(args: seq<string>) {
        if |args| != 2 {
            print "Usage: <program> <command>";
            return;
        }
        ExecuteCommand(args[1]);
    }
}
