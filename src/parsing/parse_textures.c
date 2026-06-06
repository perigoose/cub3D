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

static int	store_path(t_cub *cub, t_dir dir, const char *prefix, char *line)
{
	if (!ft_strncmp(line, prefix, 3) && !cub->tex_path[dir])
	{
		cub->tex_path[dir] = ft_strtrim(line + 3, " \t\n");
		return (1);
	}
	return (0);
}

int	parse_textures(t_cub *cub, char **lines)
{
	static const char	*prefix[4] = {"NO ", "SO ", "WE ", "EA "};
	int					i;
	t_dir				dir;

	i = 0;
	while (lines[i])
	{
		dir = 0;
		while (dir < 4)
		{
			store_path(cub, dir, prefix[dir], lines[i]);
			dir++;
		}
		i++;
	}
	dir = 0;
	while (dir < 4)
		if (!cub->tex_path[dir++])
			return (err_hub(6, NULL), 0);
	return (1);
}
