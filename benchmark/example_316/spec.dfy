module StackSafety {
  class SecureStack {
    const STACK_SIZE: int := 1024
    var current_stack_pointer: int

    predicate Valid()
      reads this
    {
      0 <= current_stack_pointer <= STACK_SIZE
    }

    constructor ()
      ensures current_stack_pointer == STACK_SIZE
      ensures Valid()
    {
      current_stack_pointer := STACK_SIZE;
    }

    method StackOperation(size: int)
      requires Valid()
      requires 0 <= size <= STACK_SIZE
      modifies this
      ensures Valid()
      ensures current_stack_pointer <= old(current_stack_pointer)
    {
      if current_stack_pointer >= size {
        current_stack_pointer := current_stack_pointer - size;
      } else {
        current_stack_pointer := 0;
      }
    }
  }
}
