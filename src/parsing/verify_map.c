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

static char	**fill_back_with_zeros(char **map, int *pos, char player_direction)
{
	int	i;
	int	y;

	i = 0;
	y = 0;
	while (map[i])
	{
		while (map[i][y])
		{
			if (map[i][y] == 'X')
				map[i][y] = '0';
			y++;
		}
		y = 0;
		i++;
	}
	map[pos[0]][pos[1]] = player_direction;
	return (map);
}

static int	map_is_closed(char **m, int i, int y)
{
	if (i < 0 || !m[i] || y < 0 || y >= (int)ft_strlen(m[i]))
		return (0);
	if (m[i][y] == '1' || m[i][y] == 'X')
		return (1);
	m[i][y] = 'X';
	if (!map_is_closed(m, i, y + 1) || !map_is_closed(m, i, y - 1)
		|| !map_is_closed(m, i + 1, y) || !map_is_closed(m, i - 1, y)
		|| !map_is_closed(m, i - 1, y - 1) || !map_is_closed(m, i + 1, y + 1)
		|| !map_is_closed(m, i - 1, y + 1) || !map_is_closed(m, i + 1, y - 1))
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
			if ((cub->map[i[0]][i[1]] == 'N' || cub->map[i[0]][i[1]] == 'S'
				|| cub->map[i[0]][i[1]] == 'E' || cub->map[i[0]][i[1]] == 'W')
				&& in_map == 1)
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
	int	orientation;

	orientation = 0;
	while (cub->map[i])
	{
		if (cub->map[i][0] == 'N' || cub->map[i][0] == 'S'
			|| cub->map[i][0] == 'E' || cub->map[i][0] == 'W')
			return (err_hub(8, NULL));
		while (cub->map[i][y])
		{
			if (cub->map[i][y] == 'N' || cub->map[i][y] == 'S'
				|| cub->map[i][y] == 'E' || cub->map[i][y] == 'W')
			{
				orientation++;
				cub->player_nswe = cub->map[i][y];
			}
			y++;
		}
		i++;
		y = 0;
	}
	if (orientation != 1)
		return (err_hub(14, "in <map_has_valid_players> "), 0);
	return (1);
}

int	verify_map(t_cub *cub)
{
	int		i;
	int		indexs[2];

	i = 0;
	indexs[0] = -1;
	indexs[1] = -1;
	while (cub->map[i])
		i++;
	if (i < 3)
		return (err_hub(0, "in <verify_map> : map too small, "
				" or invalid character detected"), 0);
	if (!map_has_valid_players(cub, 0, 0))
		return (0);
	if (!find_player_position(cub, indexs, 0))
		return (0);
	if (!map_is_closed(cub->map, cub->player_pos[0], cub->player_pos[1]))
		return (err_hub(0, "in <verify_map> : Map is not closed"), 0);
	cub->map = fill_back_with_zeros(cub->map,
			cub->player_pos, cub->player_nswe);
	return (1);
}
