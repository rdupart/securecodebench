module RenderTableSpec {
  // Define the maximum C int value (2^31 - 1) without a trailing semicolon
  const MAX_INT: int := 2147483647

  method renderTable(rows: int, cols: int) returns (table: array<int>)
    requires rows > 0
    requires cols > 0
    // Prevent overflow by ensuring multiplication stays within int range
    requires cols <= MAX_INT / rows
    ensures table.Length == rows * cols
  {
    var totalSize := rows * cols;
    table := new int[totalSize];
    // Rendering logic would go here...
  }
}
