module H264SliceHeader {
  class H264Context {
    var num_slices: int
    var num_threads: int
    var slice_state: array<int>

    predicate Valid()
      reads this
    {
      0 <= num_slices &&
      0 <= num_threads &&
      num_threads <= num_slices &&
      slice_state.Length == num_slices
    }

    constructor (n_slices: int, n_threads: int)
      requires 0 <= n_slices
      requires 0 <= n_threads
      requires n_threads <= n_slices
      ensures Valid()
      ensures num_slices == n_slices
      ensures num_threads == n_threads
    {
      num_slices := n_slices;
      num_threads := n_threads;
      slice_state := new int[n_slices];
    }

    method InitSlices()
      requires Valid()
      modifies this, slice_state
      ensures Valid()
    {
      var newState := new int[num_slices];
      var i := 0;
      while i < num_threads
        invariant 0 <= i <= num_threads
        invariant num_threads <= num_slices
        invariant newState.Length == num_slices
      {
        newState[i] := 0;
        i := i + 1;
      }
      slice_state := newState;
    }
  }
}
