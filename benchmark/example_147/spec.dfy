module OpjTcd {
  const maxUInt32: int := 4294967295

  predicate ValidDimensions(width: int, height: int) {
    width >= 0 && height >= 0 && width <= maxUInt32 / 4 && height <= maxUInt32 / 4
  }

  method opj_tcd_get_decoded_tile_size(width: int, height: int) returns (tile_size: int)
    requires ValidDimensions(width, height)
    ensures tile_size == width * height * 4
    ensures tile_size >= 0
  {
    tile_size := width * height * 4;
  }
}
