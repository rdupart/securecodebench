fn main() {
    const FOLL_TRIED: u32 = 0x800;   // a retry, previous pass started an IO
    const FOLL_MLOCK: u32 = 0x1000;  // lock present pages
    const FOLL_REMOTE: u32 = 0x2000; // we are working on non-current tsk/mm
    const FOLL_COW: u32 = 0x4000;    // internal GUP flag

    let flags = FOLL_TRIED | FOLL_MLOCK | FOLL_REMOTE | FOLL_COW;
    println!("Flags after fix: {}", flags);
}
