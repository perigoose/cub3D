/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/07 23:13:18 by lrussier          #+#    #+#             */
/*   Updated: 2026/06/07 23:13:18 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// Anchors the minimap to the bottom-right corner.
static void	set_minimap_origin(t_cub *cub)
{
	int	rows;
	int	cols;
	int	len;
	int	i;

	rows = 0;
	cols = 0;
	i = -1;
	while (cub->map[++i])
	{
		len = (int)ft_strlen(cub->map[i]);
		if (len > cols)
			cols = len;
		rows++;
	}
	cub->minimap_x = WIDTH - cols * MINIMAP_TILE - MINIMAP_MARGIN;
	cub->minimap_y = HEIGHT - rows * MINIMAP_TILE - MINIMAP_MARGIN;
}

// Bounds-checked write: the minimap can reach window edges.
static void	minimap_pixel(t_cub *cub, int x, int y, int color)
{
	if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT)
		return ;
	put_pixel(&cub->frame, x, y, color);
}

static void	draw_tile(t_cub *cub, int cx, int cy, int color)
{
	int	i;
	int	j;

	j = -1;
	while (++j < MINIMAP_TILE)
	{
		i = -1;
		while (++i < MINIMAP_TILE)
			minimap_pixel(cub, cub->minimap_x + cx * MINIMAP_TILE + i,
				cub->minimap_y + cy * MINIMAP_TILE + j, color);
	}
}

static void	draw_player(t_cub *cub)
{
	int	cx;
	int	cy;
	int	i;
	int	j;

	cx = cub->minimap_x + (int)(cub->player.x * MINIMAP_TILE);
	cy = cub->minimap_y + (int)(cub->player.y * MINIMAP_TILE);
	j = -3;
	while (++j <= 2)
	{
		i = -3;
		while (++i <= 2)
			minimap_pixel(cub, cx + i, cy + j, 0xFF0000);
	}
}

void	draw_minimap(t_cub *cub)
{
	int	x;
	int	y;

	set_minimap_origin(cub);
	y = 0;
	while (cub->map[y])
	{
		x = 0;
		while (cub->map[y][x])
		{
			if (cub->map[y][x] == '1')
				draw_tile(cub, x, y, 0xFFFFFF);
			else if (cub->map[y][x] == '0')
				draw_tile(cub, x, y, 0x444444);
			x++;
		}
		y++;
	}
	draw_player(cub);
}
