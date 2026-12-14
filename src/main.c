#include "cub3d.h"
#include "libft.h"

int main(int argc, char** argv) {
    cub_t cub;

    if (argc != 2) {
        error("Usage: ./cub3D <path/to/scene.cub>");
        return 1;
    }
    ft_bzero(&cub, sizeof(cub_t));
    if (!parse_file(&cub, argv[1])) {
        free_cub(&cub);
        return 1;
    }
    game_run(&cub);
    return 0;
}
