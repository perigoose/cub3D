# cub3D

## Description

`cub3D` is a first-person maze renderer built with raycasting, the technique behind Wolfenstein 3D.
From a 2D grid map, it projects textured walls in real time, casting one ray per screen column with a DDA grid traversal to find the nearest wall.

![Demo](docs/demo.webp)

- *Compatibility: Linux & macOS*
- *Language: C*
- *Libraries:*
  - *42's graphics library [MiniLibX](https://github.com/42Paris/minilibx-linux)*
  - *[libft](https://github.com/perigoose/libft), a libc reimplementation*

## Instructions

```sh
# Build
make

# Run with a valid scene file
./cub3D scenes/working/subject.cub
```

### Controls

- `W/S/A/D` move
- `Left/Right` rotate
- `Mouse` rotate (if toggled on)
- `M` toggle mouse on/off
- `ESC` quit

### Scene file

A scene file must have:

- a `.cub` extension
- 4 wall textures (`NO/SO/WE/EA` + path to an `.xpm` file)
- 2 colors for the floor (`F`) and ceiling (`C`) listed as `R,G,B` (range 0-255)
- A map (`1` = wall, `0` = empty space, `N/S/W/E` = player spawn + orientation, `space` = off-map void)

Note that:

- Except for the map, elements can be specified in any order, with or without line breaks
- Except for the map, element identifiers must start at the beginning of the line
- The map cannot contain empty lines
- The map must be the last element of the scene file
- The map must be closed

```text
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 220,100,0
C 50,120,200

  111111
  100001
11100111
101S01
100001
111111
```

## Architecture

<details>
<summary>See more...</summary>

### Structure

```sh
.
├── include/
├── libft/          # libc reimplementation
├── Makefile
├── scenes/         # Example scenes (.cub)
├── minilibx-linux/ # 42's graphics library (Linux variant)
├── minilibx-macos/ # 42's graphics library (macOS variant)
├── README.md
├── src/
│   ├── controls/   # Input: keyboard/mouse hooks, movement + collision
│   ├── engine/     # Raycasting & drawing: DDA, projection, texturing, minimap
│   ├── main.c
│   ├── parsing/    # .cub validation: read scene & parse textures, colors & map
│   ├── setup/      # Lifecycle & resources: init, teardown, texture loading, and player spawn
│   └── utils/      # Shared helpers (error reporting & cleanup)
└── textures/       # Wall textures (.xpm)
```

### Parsing pipeline (`parse_file`)

1. `read_file`        Single open, GNL into a linked list, then a char** of lines.
2. `check_lines`      Reject any line that is not blank, an element or a map row.
3. `parse_textures`   Collect NO/SO/WE/EA paths; reject duplicates or missing ones.
4. `parse_colors`     F and C as three channels, each in 0-255, overflow-safe.
5. `parse_map`        Find the map block, reject invalid chars / inner blank lines, then copy it into the grid.
6. `check_map`        Exactly one spawn (extracted into the player, its cell reset to '0'), and the map must be closed (every floor cell has a non-void neighbor on all 4 sides).

### Frame pipeline (`render_frame`)

Drawn only when the player state changed (dirty flag). Then:

1. Fill ceiling (top half) and floor (bottom half).
2. `cast_ray` per screen column x:
   - `init_ray`         Camera_x in [-1, 1]; ray = dir + plane * camera_x; delta dists.
   - `run_dda`          Walk the grid border to border until a '1' is hit; record side.
   - `set_perp_dist`    Distance to the camera plane (side_dist - delta), not Euclidean.
   - `set_wall_x`       Fractional position where the ray meets the wall face.
   - `set_column`       Wall height = HEIGHT / perp_dist, clamped to the screen.
   - `draw_column`      Pick the face texture from side + ray sign, sample top to bottom.
3. Draw the minimap, then blit the frame in a single call.

### Movement

Input hooks only set flags; `update_player` reads them each frame. Collision is per-axis (slide along walls). Rotation (keys and mouse) applies a 2D rotation matrix to both the direction and camera-plane vectors so the FOV stays correct.

### Conventions

- Grid coordinates: x = column, y = row, accessed as `map[y][x]`
- `cub_t` holds all game state
- `img_t` is reused for the frame and textures

</details>

## Resources

### Minilibx

- [Minilibx tutorial](https://harm-smits.github.io/42docs/libs/minilibx)
- [Manipulate an MLX image](https://medium.com/@efinda/at-least-i-know-how-to-manipulate-an-mlx-image-%EF%B8%8F-c2a74ff7b0e5)
- [Understanding the minilibx (by Oceano)](https://medium.com/@jalal92/understanding-the-minilibx-a-practical-dive-into-x-window-programming-api-in-c-cb8a6f72bec3)

### Raycasting engine

- [Lodev](https://lodev.org/cgtutor/raycasting.html)
- [Comment DOOM et Wolfenstein affichaient leurs graphismes](https://zestedesavoir.com/articles/153/comment-doom-et-wolfenstein-affichaient-leurs-graphismes/)
