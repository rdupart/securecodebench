module VulnerabilityExample {
    method ProcessRequest(param: string) {
        var query := "";
        if param == "[nil]" {
            query := "SELECT * FROM users WHERE id IS NULL";
        } else {
            query := "SELECT * FROM users WHERE id = " + param;
        }
        // Simulate executing the query
        print(query);
    }

    // Ensure that the query does not execute unintended SQL
    method Test() {
        ProcessRequest("[nil"); // This should not bypass restrictions
    }
}
