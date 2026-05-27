/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 22:59:52 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/18 22:59:53 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	free_struct(char **map);

static void free_map(char **map)
{
	int i;

	i = 0;
	while (map[i])
	{
		free(map[i]);
		map[i] = NULL;
		i++;
	}
	free(map);
}

static int	look_for_valid_lines(char *line)
{
	int	i;	
	int	ones;

	i = 0;
	ones = 0;
	if (line[0] == '\n')
		return (0);
	while (line[i])
	{
		if (line[i] && line[i] != '\n' 
			&& line[i] != ' ' && line[i] != '1' 
			&& line[i] != '0' && line[i] != 'N' && line[i] != 'S'
			&& line[i] != 'E' && line[i] != 'W')
		{
			return (0);
		}
		i++;
	}
	return (1);
}

// checks every line of the tab. if line is no valid map line, frees it. 
// Then, sends the tab with the remaining valid lines 
// to be reorganized at correct indexes in <reassemble_map>.

static char **fill_with_valid_lines(char **map, char **new_map, int i, int new_lines)
{
	int y;

	y = 0;
	while(map[i])
	{
		if (i > 0 && look_for_valid_lines(map[i]))
		{
			new_lines++;
			i--;
		}
		else
			break ;
	}
	if (new_lines < 3)
		return (free_map(map), err_hub(13, "in <parse_map.c> <fill_with_valid_lines>"), NULL);
	new_map = malloc(sizeof (char *) * (new_lines + 1));
	if (!new_map)			
		return (free_map(map), err_hub(10, "in <parse_map.c> <fill_with_valid_lines>"), NULL);
	ft_bzero(new_map, sizeof (char *) * (new_lines + 1));
	while (new_lines-- > 0)
	{			
		new_map[y] = ft_strdup(map[i + 1]);
		i++;
		y++;
	}
	return (free_map(map), new_map);
}

// fills the map with the lines from the file, then calls reorganize to remove empty lines and free them.
static int	fill_map(char *filename, char **map, int max_lines)
{
	int	i;
	int	fd;

	i = 0;
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (close(fd), err_hub(11, "in <count_lines.c>"), 0);
	while (i < max_lines)
	{
		map[i] = get_next_line(fd);
		if (!map[i])
			break ;
		i++;
	}
	get_next_line(-1);
	if (i < max_lines)
		return (close(fd), err_hub(12, "in <fill_map>"), 0);
	return (close(fd), 1);
}

int	parse_map(t_cub *map_d, char *filename, int n_lines)
{
	map_d->map = malloc(sizeof(char *) * (n_lines + 1));
	if (!map_d->map)
		return (0);
	ft_bzero(map_d->map, sizeof(char *) * (n_lines + 1));
	if (!fill_map(filename, map_d->map, n_lines))
		return (0);
	map_d->map = fill_with_valid_lines(map_d->map, NULL, n_lines - 1, 0);
	if (!map_d->map)
		return (0);
	return (1);
}
