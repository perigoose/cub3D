#include "cub3d.h"

// Camera plane half-length (~66 deg FOV)
#define PLANE_LEN 0.66

void set_player(player_t* p, int x, int y, char c) {
    p->x = x + 0.5;
    p->y = y + 0.5;
    p->dir_x = (c == 'E') - (c == 'W');
    p->dir_y = (c == 'S') - (c == 'N');
    p->plane_x = -p->dir_y * PLANE_LEN;
    p->plane_y = p->dir_x * PLANE_LEN;
}
