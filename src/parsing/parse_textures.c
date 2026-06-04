/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 23:34:12 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/28 11:56:59 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	parse_textures(t_cub *map_d, char *av, int fd, char *temp)
{
	fd = open(av, O_RDONLY);
	if (fd < 0)
		return (err_hub(0, "in " __FILE__", 'open' failed."), 0);
	while (1)
	{
		temp = get_next_line(fd);
		if (!temp)
			break ;
		if (read(fd, NULL, 0) < 0)
			return (err_hub(12, __FILE__ " (read error)"), close(fd), 0);
		if (ft_strncmp(temp, "NO ", 3) == 0 && !map_d->tex_path[NO])
			map_d->tex_path[NO] = temp;
		else if (ft_strncmp(temp, "SO ", 3) == 0 && !map_d->tex_path[SO])
			map_d->tex_path[SO] = temp;
		else if (ft_strncmp(temp, "WE ", 3) == 0 && !map_d->tex_path[WE])
			map_d->tex_path[WE] = temp;
		else if (ft_strncmp(temp, "EA ", 3) == 0 && !map_d->tex_path[EA])
			map_d->tex_path[EA] = temp;
		else
			free(temp);
	}
	if (!map_d->tex_path[NO] || !map_d->tex_path[WE]
		|| !map_d->tex_path[WE] || !map_d->tex_path[EA])
		return (free(temp), close(fd), 0);
	return (close(fd), 1);
}
