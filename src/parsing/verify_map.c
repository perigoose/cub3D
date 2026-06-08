/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   verify_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 22:59:52 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/28 11:57:20 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_void(char **map, int x, int y)
{
	if (x < 0 || y < 0)
		return (1);
	if (x >= (int)ft_strlen(map[y]) || !map[y])
		return (1);
	return (map[y][x] == ' ' || map[y][x] == '\n');
}

// Closed iff every floor cell ('0') has non-void neighbors on all 4 sides
static int	is_map_closed(char **map)
{
	int	x;
	int	y;

	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map [y][x] == '0'
				&& (is_void(map, x, y - 1)
				|| is_void(map, x, y + 1)
				|| is_void(map, x - 1, y)
				|| is_void(map, x + 1, y)))
				return (0);
			x++;
		}
		y++;
	}
	return (1);
}

static int	locate_player(char **map, int *px, int *py)
{
	int	x;
	int	y;
	int	count;

	count = 0;
	y = -1;
	while (map[++y])
	{
		x = 0;
		while (map[y][++x])
		{
			if (ft_strchr("NSWE", map[y][x]))
			{
				*px = x;
				*py = y;
				count++;
			}
		}
	}
	if (count == 0)
		return (error("Map: no player in map"));
	if (count > 1)
		return (error("Map: more than 1 player in map"));
	return (1);
}

int	verify_map(t_cub *cub)
{
	int		x;
	int		y;

	if (ft_arrlen(cub->map) < 3)
		return (error("Map: map is too small (must be >= 3 lines)"));
	if (!locate_player(cub->map, &x, &y))
		return (0);
	set_player(&cub->player, x, y, cub->map[y][x]);
	cub->map[y][x] = '0';
	if (!is_map_closed(cub->map))
		return (error("Map: map is not closed"));
	return (1);
}
