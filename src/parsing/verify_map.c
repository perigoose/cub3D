/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   verify_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 22:59:52 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/18 22:59:53 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "parsing.h"

// a ce stade la, tous les '0 et ' ' de la maps sont transformes en 'X' 
// sauf les eventuels exterieurs.
static int from_outside_diagonal_leaks(char **map, int i, int y)
{
	i = 1;
	y = 1;
	while(map[i + 1])
	{
		while(map[i][y])
		{
			if (map[i][y] == '0' || map[i][y] == ' ')
			{
				if (map[i - 1][y - 1] == 'X' || map[i - 1][y] == 'X'
					|| map[i - 1][y + 1] == 'X' || map[i][y - 1] == 'X'
					|| map[i][y + 1] == 'X' || map[i + 1][y - 1] == 'X'
					|| map[i + 1][y] == 'X' || map[i + 1][y + 1] == 'X')
					{
						printf("\nInvalid map : diagonal detected"
							" in row : %d, column : %d\n\n", i + 1, y + 1);
						return (err_hub(0, "in <verify_map.c> "
							"<from_outside_diagonal_leaks> : aborting.\n"), 0);
					}
			}
			y++;
		}
		y = 0;
		i++;
	}
	return (1);
}

static int map_is_closed(char **map, int i, int y, int *pos)
{
	if (i < 0 || y < 0)
		return (0);
	if (!map[i][y] || map[i][y] == '\n')
		return (0);
	while (map[i][y])
	{
		if (map[i][y] != '1' && map[i][y] != 'X')
		{
			map[i][y] = 'X';
			if (!scan_surroundings(map, i, y))
				return (0);
			if (!map_is_closed(map, i, y + 1, pos)
				|| !map_is_closed(map, i, y - 1, pos)
				|| !map_is_closed(map, i - 1, y, pos))
				return (0);
			y = pos[1];
			i = pos[0];
		}
		if (map[i][y] == '1')
				return (1);
		i++;
	}
	return (0);
}

static int character_position(char **map, int *pos, int *i, int in_map)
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
					pos[0] = i[0], pos[1] = i[1];
					while (map[i[0]][i[1]] && map[i[0]][i[1]] != '\n')
					{
						if (map[i[0]][i[1]++] == '1')
							in_map = 0;
					}
					if (in_map == 0)
						return (1);
					return (err_hub(15, "in <character_position>"), 0);
				}
		}
		i[1] = -1;
		in_map = 0;
	}
	return (err_hub(15, "in <character_position>"), 0);
}

static int map_has_valid_elements(char **map, int i, int y, int direction)
{
	i = 0;
	while (map[i])
	{
		if (map[i][0] == 'N' || map[i][0] == 'S'
			|| map[i][0] == 'E' || map[i][0] == 'W')
			return(err_hub(8, NULL));
		while (map[i][y])
		{
			if (map[i][y] && map[i][y] != '\n'
				&& map[i][y] != ' ' && map[i][y] != '1' 
				&& map[i][y] != '0' && map[i][y] != 'N' && map[i][y] != 'S'
				&& map[i][y] != 'E' && map[i][y] != 'W')
				return (err_hub(13, "in <map_has_valid_elements> "), 0);
			if (map[i][y] == 'N' || map[i][y] == 'S'
				|| map[i][y] == 'E' || map[i][y] == 'W')
				direction++;
			y++;
		}
		i++;
		y = 0;
	}
	if (direction != 1)
		return(err_hub(14, "in <map_has_valid_elements> "), 0);
    return(1);
}

int	verify_map(char **map)
{
	int		i;
	int		pos[2];
	int		indexs[2];
	char	player_direction;

	i = 0;
	player_direction = 0;
	indexs[0] = -1;
	indexs[1] = -1;
	while (map[i])
		i++;
	if (i < 3)
		return (err_hub(0, "in <verify_map> : map too small, or invalid character detected\n"), 0);
	if (!map_has_valid_elements(map, 0, 0, 0))
		return (0);
	if (!character_position(map, pos, indexs, 0))
		return (0);
	player_direction = map[pos[0]][pos[1]];
	if (!map_is_closed(map, pos[0], pos[1], pos))
		return (0);
	if (!from_outside_diagonal_leaks(map, pos[0], pos[1]))
		return (0);
	map = fill_back_with_zeros(map, pos, player_direction);
	return (1);
}
