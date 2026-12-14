#include <math.h>

#include "cub3d.h"

#define MOVE_SPEED 0.05
#define ROT_SPEED 0.03

// Per-axis collision: commit each axis only if its target cell is floor.
// Sliding along walls comes for free (one axis can move if the other can't).
static void try_move(cub_t* cub, double new_x, double new_y) {
    if (cub->map[(int)cub->player.y][(int)new_x] == '0') {
        cub->player.x = new_x;
    }
    if (cub->map[(int)new_y][(int)cub->player.x] == '0') {
        cub->player.y = new_y;
    }
}

static void accum_move(keys_t* k, player_t* p, double* dx, double* dy) {
    if (k->w) {
        *dx += p->dir_x * MOVE_SPEED;
        *dy += p->dir_y * MOVE_SPEED;
    }
    if (k->s) {
        *dx -= p->dir_x * MOVE_SPEED;
        *dy -= p->dir_y * MOVE_SPEED;
    }
    if (k->a) {
        *dx += p->dir_y * MOVE_SPEED;
        *dy -= p->dir_x * MOVE_SPEED;
    }
    if (k->d) {
        *dx -= p->dir_y * MOVE_SPEED;
        *dy += p->dir_x * MOVE_SPEED;
    }
}

// Rotates dir and plane by an angle (2D rotation matrix).
void rotate(player_t* p, double angle) {
    double old_dir_x;
    double old_plane_x;

    old_dir_x = p->dir_x;
    p->dir_x = p->dir_x * cos(angle) - p->dir_y * sin(angle);
    p->dir_y = old_dir_x * sin(angle) + p->dir_y * cos(angle);
    old_plane_x = p->plane_x;
    p->plane_x = p->plane_x * cos(angle) - p->plane_y * sin(angle);
    p->plane_y = old_plane_x * sin(angle) + p->plane_y * cos(angle);
}

void update_player(cub_t* cub) {
    double dx;
    double dy;

    dx = 0;
    dy = 0;
    accum_move(&cub->keys, &cub->player, &dx, &dy);
    try_move(cub, cub->player.x + dx, cub->player.y + dy);
    if (cub->keys.left) {
        rotate(&cub->player, -ROT_SPEED);
    }
    if (cub->keys.right) {
        rotate(&cub->player, ROT_SPEED);
    }
}
