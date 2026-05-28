#include "cub3d.h"

void	free_cub_struct(t_cub *map)
{
	free(map->no_texture);
	free(map->so_texture);
	free(map->we_texture);
	free(map->ea_texture);
	ft_arrfree(map->map);
	ft_bzero(map, sizeof(t_cub));
}
