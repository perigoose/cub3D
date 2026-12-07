#include "cub3d.h"
#include "libft.h"

int main(int argc, char** argv) {
    t_cub cub;

    if (argc != 2)
        return (error("Usage: ./cub3D <path/to/scene.cub>"), 1);
    ft_bzero(&cub, sizeof(t_cub));
    if (!parse_file(&cub, argv[1]))
        return (free_cub(&cub), 1);
    game_run(&cub);
    return 0;
}
