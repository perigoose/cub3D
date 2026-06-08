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
- [ ] F or C missing
- [ ] Duplicate F
- [ ] Out of range: F 256,0,0 / F -1,0,0
- [ ] Too few: F 1,2
- [ ] Too many: F 1,2,3,4
- [ ] Non-numeric: F a,b,c / F 1,x,3
- [ ] Float: F 1.5,2,3
- [ ] No commas: F 1 2 3
- [ ] Trailing junk: F 1,2,3 hello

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
