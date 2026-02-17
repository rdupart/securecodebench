module OpjTcd {
  const MAX_INT32: int := 2147483647

  predicate ValidTileSize(num_tiles: int, tile_width: int, tile_height: int) {
    num_tiles >= 0 && tile_width >= 0 && tile_height >= 0 &&
    num_tiles * tile_width * tile_height <= MAX_INT32
  }

  method opj_tcd_init_tile(num_tiles: int, tile_width: int, tile_height: int) returns (success: bool)
    requires num_tiles >= 0 && tile_width >= 0 && tile_height >= 0
    ensures success <==> ValidTileSize(num_tiles, tile_width, tile_height)
  {
    if ValidTileSize(num_tiles, tile_width, tile_height) {
      success := true;
    } else {
      success := false;
    }
  }
}
