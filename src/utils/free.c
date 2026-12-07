#include "cub3d.h"

void free_cub(t_cub* cub) {
    int i;

    i = 0;
    while (i < 4)
        free(cub->tex_path[i++]);
    ft_arrfree(cub->map);
}
