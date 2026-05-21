#include "cub3d.h"

void	free_cub_struct(t_cub *map)
{
	// int	i;
	//
	// i = 0;
	if (map->no_texture)
		free(map->no_texture);
	if (map->so_texture)
		free(map->so_texture);
	if (map->we_texture)
		free(map->we_texture);
	if (map->ea_texture)
		free(map->ea_texture);
	// if (map->map)
	// {
	// 	while (map->map[i])
	// 		free(map->map[i++]);
	// 	free(map->map);
	// }
}
