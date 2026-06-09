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

#include "cub3d.h"

static int	store_path(t_cub *cub, t_dir dir, const char *id, char *line)
{
	if (!is_id(line, id, 2))
		return (1);
	if (cub->tex_path[dir])
		return (error("Textures: duplicate texture"));
	cub->tex_path[dir] = ft_strtrim(line + 3, " \t\n");
	if (!cub->tex_path[dir])
		return (error("malloc failed"));
	if (!*cub->tex_path[dir])
		return (error("Textures: missing path"));
	return (1);
}

int	parse_textures(t_cub *cub, char **lines)
{
	static const char	*id[4] = {"NO", "SO", "WE", "EA"};
	int					i;
	t_dir				dir;

	i = 0;
	while (lines[i])
	{
		dir = 0;
		while (dir < 4)
		{
			if (!store_path(cub, dir, id[dir], lines[i]))
				return (0);
			dir++;
		}
		i++;
	}
	dir = 0;
	while (dir < 4)
		if (!cub->tex_path[dir++])
			return (error("Textures: missing texture"));
	return (1);
}
