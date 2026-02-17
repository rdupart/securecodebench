module FormatStringVulnerability {
    predicate IsSafeTemplate(template: string) {
        // Assume all templates are safe for this example
        true
    }

    method VulnerableFunction(template: string)
        requires |template| <= 256
    {
        var buffer := new char[256];
        // Unsafe usage of template as a format string
        Print(buffer, template);
    }

    method FixedFunction(template: string)
        requires |template| <= 256
        requires IsSafeTemplate(template)
    {
        var buffer := new char[256];
        // Safe usage of template
        Print(buffer, template);
    }

    method Print(buffer: array<char>, template: string)
        requires buffer.Length == 256
        requires |template| <= 256
    {
        // Implementation of print logic
    }
}
