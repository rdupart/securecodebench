module TimeT {
    method get_time_t_max() returns (max: int)
        ensures max <= 9223372036854775807 // LLONG_MAX
    {
        max := 9223372036854775807 - 2147483647 * 10;
    }

    method get_time_t_min() returns (min: int)
        ensures min >= -9223372036854775808 // LLONG_MIN
    {
        min := -9223372036854775808 + 2147483647 * 10;
    }
}
