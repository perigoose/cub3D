#include <stdlib.h>

#include "cub3d.h"
#include "mlx.h"

#ifdef __APPLE__
static void destroy_display(void* mlx) { (void)mlx; }
#elif __linux__
static void destroy_display(void* mlx) {
    mlx_destroy_display(mlx);
    free(mlx);
}
#else
#error "Unsupported OS"
#endif

static void mlx_cleanup(cub_t* cub) {
    int i;

    i = 0;
    while (i < 4) {
        if (cub->tex[i].ptr) {
            mlx_destroy_image(cub->mlx, cub->tex[i].ptr);
        }
        i++;
    }
    if (cub->frame.ptr) {
        mlx_destroy_image(cub->mlx, cub->frame.ptr);
    }
    if (cub->win) {
        mlx_destroy_window(cub->mlx, cub->win);
    }
    if (cub->mlx) {
        destroy_display(cub->mlx);
    }
}

int game_close(cub_t* cub, int status) {
    mlx_cleanup(cub);
    free_cub(cub);
    exit(status);
}

int on_destroy(cub_t* cub) {
    game_close(cub, 0);
    return 0;
}
