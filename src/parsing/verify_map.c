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

#include "parsing.h"

static int	is_void(char **map, int x, int y)
{
	if (x < 0 || y < 0 || !map[y])
		return (1);
	if (x >= (int)ft_strlen(map[y]))
		return (1);
	return (map[y][x] == ' ' || map[y][x] == '\n');
}

// Closed iff every floor cell ('0') has a non-void neighbor on all 4 sides.
static int	map_is_closed(char **map)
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

// Outputs the single spawn coords; rejects if 0 or >1 players.
static int	locate_player(char **map, int *px, int *py)
{
	int	x;
	int	y;
	int	count;

	count = 0;
	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (ft_strchr("NSWE", map[y][x]))
			{
				*px = x;
				*py = y;
				count++;
			}
			x++;
		}
		y++;
	}
	if (count != 1)
		return (err_hub(6, NULL));
	return (1);
}

int	verify_map(t_cub *cub)
{
	int		x;
	int		y;

	if (ft_arrlen(cub->map) < 3)
		return (err_hub(0, "in <verify_map> : map too small"));
	if (!locate_player(cub->map, &x, &y))
		return (0);
	set_player(&cub->player, x, y, cub->map[y][x]);
	cub->map[y][x] = '0';
	if (!map_is_closed(cub->map))
		return (err_hub(0, "in <verify_map> : map is not closed"));
	return (1);
}
