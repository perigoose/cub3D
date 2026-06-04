/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_close.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/05 11:47:10 by lrussier          #+#    #+#             */
/*   Updated: 2026/06/05 11:47:10 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// TODO: remove before evaluation
#ifdef __APPLE__
static void	destroy_display(void *mlx)
{
	(void)mlx;
}
#elif __linux__
static void	destroy_display(void *mlx)
{
	mlx_destroy_display(mlx);
	free(mlx);
}
#else
# error "Unsupported OS"
#endif

// NOTE: `if cub->mlx` not needed for now (func always called after mlx_init)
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
	destroy_display(cub->mlx);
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
