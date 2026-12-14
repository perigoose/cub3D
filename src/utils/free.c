#include <stdlib.h>

#include "cub3d.h"
#include "libft.h"

void free_cub(cub_t* cub) {
    int i;

    i = 0;
    while (i < 4) {
        free(cub->tex_path[i++]);
    }
    ft_arrfree(cub->map);
}
