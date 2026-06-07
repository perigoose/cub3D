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
	if (ft_strncmp(line, prefix, 3))
		return (1);
	if (cub->tex_path[dir])
		return (err_hub(0, "duplicate texture identifier"));
	cub->tex_path[dir] = ft_strtrim(line + 3, " \t\n");
	if (!cub->tex_path[dir])
		return (err_hub(10, "in <store_path>"));
	return (1);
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
			if (!store_path(cub, dir, prefix[dir], lines[i]))
				return (0);
			dir++;
		}
		i++;
	}
	dir = 0;
	while (dir < 4)
		if (!cub->tex_path[dir++])
			return (err_hub(5, "in <parse_textures>"));
	return (1);
}
