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

static int	find_player_position(char **map, int *pos, int *i, int in_map)
{
	while (map[++i[0]])
	{
		while (map[i[0]][++i[1]])
		{
			if (map[i[0]][i[1]] == '1')
				in_map = 1;
			if ((map[i[0]][i[1]] == 'N' || map[i[0]][i[1]] == 'S'
				|| map[i[0]][i[1]] == 'E' || map[i[0]][i[1]] == 'W')
				&& in_map == 1)
			{
				pos[0] = i[0];
				pos[1] = i[1];
				return (1);
			}
		}
		i[1] = -1;
		in_map = 0;
	}
	return (err_hub(15, "in <player_position>"), 0);
}

static int	map_has_valid_players(char **map, int i, int y, int direction)
{
	while (map[i])
	{
		if (map[i][0] == 'N' || map[i][0] == 'S'
			|| map[i][0] == 'E' || map[i][0] == 'W')
			return (err_hub(8, NULL));
		while (map[i][y])
		{
			if (map[i][y] == 'N' || map[i][y] == 'S'
				|| map[i][y] == 'E' || map[i][y] == 'W')
				direction++;
			y++;
		}
		i++;
		y = 0;
	}
	if (direction != 1)
		return (err_hub(14, "in <map_has_valid_players> "), 0);
	return (1);
}

int	verify_map(char **map)
{
	int		i;
	int		pos[2];
	int		indexs[2];
	char	player_position;

	i = 0;
	player_position = 0;
	indexs[0] = -1;
	indexs[1] = -1;
	while (map[i])
		i++;
	if (i < 3)
		return (err_hub(0, "in <verify_map> : map too small, "
				" or invalid character detected"), 0);
	if (!map_has_valid_players(map, 0, 0, 0))
		return (0);
	if (!find_player_position(map, pos, indexs, 0))
		return (0);
	player_position = map[pos[0]][pos[1]];
	if (!map_is_closed(map, pos[0], pos[1]))
		return (err_hub(0, "in <verify_map> : Map is not closed"), 0);
	map = fill_back_with_zeros(map, pos, player_position);
	return (1);
}
