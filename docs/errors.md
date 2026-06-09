# Parsing & edge-case test checklist

## File
- [x] No argument
- [x] More than 2 arguments
- [x] Nonexistent file
- [x] No read permission
- [x] Wrong extension (`.cub`)
- [x] Wrong extension (`wrong_extension.cu`)
- [x] Wrong extension (`wrong_extension.cube`)
- [x] Directory as argument (`dir.cub`)
- [x] Empty file (`empty.cub`)
- [x] Empty with blank characters (`blank_chars.cub`)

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
- [ ] No map at all
- [ ] Not closed: hole in a wall
- [ ] Not closed: open edge (top / bottom / left / right)
- [ ] Open via a space next to a 0
- [ ] 0 player
- [ ] 2+ players
- [ ] Invalid char (2, X)
- [ ] Tab in map
- [ ] Empty line inside map
- [ ] Map < 3 lines
- [ ] All 4 spawns N/S/W/E -> correct face renders

## Valid cases that MUST pass (not wrongly rejected)
- [ ] Jagged closed map (rows of different lengths)
- [ ] Valid internal spaces in a closed map
- [ ] Width-1 corridors
- [ ] Elements in any order (C before NO, etc.)
- [ ] Blank lines between elements / before the map
- [ ] Player against a wall

## Unknown lines / ordering
- [ ] Junk line before map (ZZZ, typo NOO ./x)
- [ ] Content after the map
- [ ] Minimal valid map -> runs

## Runtime
- [ ] ESC quits clean (no leak)
- [ ] Window close button quits clean (no leak)
- [ ] Collision: cannot walk through a wall
- [ ] valgrind/leaks at launch AND on every exit (incl. error paths)
- [ ] Leak check on partial texture load failure (texture 3/4 fails -> first 2 freed)
