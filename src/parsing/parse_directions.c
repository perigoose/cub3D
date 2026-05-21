/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_directions.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 23:34:12 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/18 23:34:13 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	parse_direction_textures(t_cub *map, char *av, int fd)
{
	char	*temp;

	fd = open(av, O_RDONLY);
	if (fd < 0)
		return (0);
	while (1)
	{
		temp = get_next_line(fd);
		if (!temp)
			break ;
		if (ft_strncmp(temp, "NO ", 3) == 0)
			map->no_texture = temp;
		else if (ft_strncmp(temp, "SO ", 3) == 0)
			map->so_texture = temp;
		else if (ft_strncmp(temp, "WE ", 3) == 0)
			map->we_texture = temp;
		else if (ft_strncmp(temp, "EA ", 3) == 0)
			map->ea_texture = temp;
		else
			free(temp);
	}
	if (!map->no_texture
		|| !map->so_texture || !map->we_texture || !map->ea_texture)
		return (free(temp), close(fd), 0);
	return (close(fd), 1);
}
