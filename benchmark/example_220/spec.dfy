module AcpiTableSpec {
    class AcpiTable {
        var length: int
        var data: array<int>

        constructor(len: int, dat: array<int>)
            requires 0 <= len <= 256
            requires dat.Length == len
            ensures Valid()
        {
            length := len;
            data := dat;
        }

        predicate Valid() reads this {
            0 <= length <= 256 && data.Length == length
        }
    }

    method mp_override_legacy_irq(table: AcpiTable)
        requires table.Valid()
        ensures table.length <= 256
    {
        // Implementation placeholder
    }
}
