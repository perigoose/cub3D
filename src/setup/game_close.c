#include "cub3d.h"

static void	mlx_cleanup(t_cub *cub)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (cub->tex[i].ptr)
			mlx_destroy_image(cub->mlx, cub->tex[i].ptr);
		i++;
	}
	if (cub->frame.ptr)
		mlx_destroy_image(cub->mlx, cub->frame.ptr);
	if (cub->win)
		mlx_destroy_window(cub->mlx, cub->win);
	if (cub->mlx)
	{
		mlx_destroy_display(cub->mlx);
		free(cub->mlx);
	}
}

int	game_close(t_cub *cub, int status)
{
	mlx_cleanup(cub);
	free_cub(cub);
	exit(status);
}

int	on_destroy(t_cub *cub)
{
	game_close(cub, 0);
	return (0);
}
