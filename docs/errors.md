# Parsing & edge-case test checklist

## File
- [x] No argument
- [x] More than 2 arguments
- [x] Nonexistent file
- [x] No read permission
- [x] Wrong extension: file name too short (`.cub`)
- [x] Wrong extension: txt (`wrong_extension.txt`)
- [x] Wrong extension: cu (`wrong_extension.cu`)
- [x] Wrong extension: cube (`wrong_extension.cube`)
- [x] Directory as argument (`dir.cub`)
- [x] Empty file (`empty.cub`)
- [x] Empty with blank characters (`blank_chars.cub`)
- [x] Unknown line (`unknown_line.cub`)

## Textures
- [x] One of the 4 missing (`no_WE.cub`)
- [x] Duplicate (`dup_SO.cub`)
- [x] No path (`no_path_SO.cub`)
- [x] Bad path (`bad_path_EA.cub`)
- [x] Not an xpm (`not_xpm_NO.cub`)

## Colors
- [x] Duplicate C (`dup_C.cub`)
- [x] Duplicate F (`dup_F.cub`)
- [x] Missing C (`missing_C.cub`)
- [x] Missing F (`missing_F.cub`)
- [x] Out of range: 256 (`out_of_range_256.cub`)
- [x] Out of range: negative (`out_of_range_negative.cub`)
- [x] Too few colors (`too_few.cub`)
- [x] Too many colors (`too_many.cub`)
- [x] Non-numeric: a (`non_numeric_a.cub`)
- [x] Non-numeric: 1a (`non_numeric_1a.cub`)
- [x] Non-numeric: a1 (`non_numeric_a1.cub`)
- [x] Float (`float.cub`)
- [x] No commas (`no_commas.cub`)
- [x] Trailing junk (`trailing_junk.cub`)

## Map
- [x] No map (`no_map.cub`)
- [x] Not closed (`not_closed.cub`)
- [x] 0 player (`no_player.cub`)
- [x] 2+ players (`2_players.cub`)
- [x] Tab in map (`tab_in_map.cub`)
- [x] Map < 3 lines (`too_small.cub`)
- [x] Wrong character: space (`wrong_char_space.cub`)
- [x] Wrong character: a (`wrong_char_a.cub`) -> error message not great, but being more precise would require a big refactoring
- [x] Horizontal split (`horizontal_split.cub`)
- [ ] Content after the map

## Valid cases
- [x] Vertical split (`vertical_split.cub`)
- [ ] Jagged closed map (rows of different lengths)
- [ ] Valid internal spaces in a closed map
- [ ] Width-1 corridors
- [ ] Elements in any order (C before NO, etc.)
- [ ] Blank lines between elements / before the map
- [ ] Player against a wall
- [ ] Hidden file (`.hidden.cub`)

## Runtime
- [ ] ESC quits clean (no leak)
- [ ] Window close button quits clean (no leak)
- [ ] Collision: cannot walk through a wall
- [ ] valgrind/leaks at launch AND on every exit (incl. error paths)
- [ ] Leak check on partial texture load failure (texture 3/4 fails -> first 2 freed)
