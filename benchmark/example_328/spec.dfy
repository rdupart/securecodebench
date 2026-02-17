module MigratePage {
  class Page {
    var dirty: bool
    var zone: int

    constructor(d: bool, z: int) {
      dirty := d;
      zone := z;
    }
  }

  method Migrate(newPage: Page?, oldPage: Page?) returns (success: bool)
    requires oldPage != null
    requires newPage != null
    ensures success ==> newPage.dirty
    ensures !success ==> !oldPage.dirty
    modifies newPage
  {
    if oldPage.dirty {
      newPage.dirty := true;
      success := true;
    } else {
      newPage.dirty := false;
      success := false;
    }
  }
}
