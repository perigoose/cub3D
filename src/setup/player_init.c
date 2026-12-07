#include "cub3d.h"

void set_player(t_player* p, int x, int y, char c) {
    p->x = x + 0.5;
    p->y = y + 0.5;
    p->dir_x = (c == 'E') - (c == 'W');
    p->dir_y = (c == 'S') - (c == 'N');
    p->plane_x = -p->dir_y * PLANE_LEN;
    p->plane_y = p->dir_x * PLANE_LEN;
}
