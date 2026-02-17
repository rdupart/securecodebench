module TransformModule {

  class Matrix {
    constructor() { }
  }

  class Transform {
    var matrix: Matrix?

    constructor(m: Matrix)
      ensures matrix == m
    {
      matrix := m;
    }

    predicate Valid()
      reads this
    {
      matrix != null
    }

    method ApplyTransform()
      requires Valid()
      ensures Valid()
    {
      // Safe: matrix is non-null by precondition, and not modified here.
    }

    method FreeTransform()
      modifies this
      ensures matrix == null
    {
      matrix := null;
    }
  }
}
