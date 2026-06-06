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

static char	**fill_back_with_zeros(t_cub *cub)
{
	int	i;
	int	y;

	i = 0;
	y = 0;
	while (cub->map[i])
	{
		while (cub->map[i][y])
		{
			if (cub->map[i][y] == 'X')
				cub->map[i][y] = '0';
			y++;
		}
		y = 0;
		i++;
	}
	cub->map[cub->player_pos[0]][cub->player_pos[1]] = cub->player_nswe;
	return (cub->map);
}

static int	map_is_closed(char **map, int x, int y)
{
	if (x < 0 || !map[x] || y < 0 || y >= (int)ft_strlen(map[x]))
		return (0);
	if (map[x][y] == '1' || map[x][y] == 'X')
		return (1);
	map[x][y] = 'X';
	if (!map_is_closed(map, x, y + 1)
		|| !map_is_closed(map, x, y - 1)
		|| !map_is_closed(map, x + 1, y)
		|| !map_is_closed(map, x - 1, y)
		|| !map_is_closed(map, x - 1, y - 1)
		|| !map_is_closed(map, x + 1, y + 1)
		|| !map_is_closed(map, x - 1, y + 1)
		|| !map_is_closed(map, x + 1, y - 1))
		return (0);
	return (1);
}

static int	find_player_position(t_cub *cub, int *i, int in_map)
{
	while (cub->map[++i[0]])
	{
		while (cub->map[i[0]][++i[1]])
		{
			if (cub->map[i[0]][i[1]] == '1')
				in_map = 1;
			if (ft_strchr("NSWE", cub->map[i[0]][i[1]]) && in_map == 1)
			{
				cub->player_pos[0] = i[0];
				cub->player_pos[1] = i[1];
				return (1);
			}
		}
		i[1] = -1;
		in_map = 0;
	}
	return (err_hub(15, "in <player_position>"), 0);
}

static int	map_has_valid_players(t_cub *cub, int i, int y)
{
	int	dir;

	dir = 0;
	while (cub->map[i])
	{
		if (ft_strchr("NSWE", cub->map[i][0]))
			return (err_hub(8, NULL));
		while (cub->map[i][y])
		{
			if (ft_strchr("NSWE", cub->map[i][y]))
			{
				dir++;
				cub->player_nswe = cub->map[i][y];
			}
			y++;
		}
		i++;
		y = 0;
	}
	if (dir != 1)
		return (err_hub(14, "in <map_has_valid_players> "), 0);
	return (1);
}

int	verify_map(t_cub *cub)
{
	int		i;
	int		indexes[2];

	i = 0;
	while (cub->map[i])
		i++;
	if (i < 3)
		return (err_hub(0, "in <verify_map> : map too small, "
				" or invalid character detected"), 0);
	if (!map_has_valid_players(cub, 0, 0))
		return (0);
	indexes[0] = -1;
	indexes[1] = -1;
	if (!find_player_position(cub, indexes, 0))
		return (0);
	if (!map_is_closed(cub->map, cub->player_pos[0], cub->player_pos[1]))
		return (err_hub(0, "in <verify_map> : Map is not closed"), 0);
	cub->map = fill_back_with_zeros(cub);
	return (1);
}
