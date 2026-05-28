#include "parsing.h"

char	**fill_back_with_zeros(char **map, int *pos, char player_direction)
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
