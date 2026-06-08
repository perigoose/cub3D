/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 22:59:52 by csimonne          #+#    #+#             */
/*   Updated: 2026/06/05 13:43:16 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static char	*get_basename(char *path)
{
	char	*slash;

	slash = ft_strrchr(path, '/');
	if (slash)
		return (slash + 1);
	return (path);
}

static int	is_filename_valid(char *path)
{
	char	*basename;
	size_t	len;

	basename = get_basename(path);
	len = ft_strlen(basename);
	if (len < 5 || ft_strncmp(basename + len - 4, ".cub", 4))
		return (error("File: invalid filename (must be <*.cub>)"));
	return (1);
}

int	parse_file(t_cub *cub, char *path)
{
	char	**lines;

	if (!is_filename_valid(path))
		return (0);
	lines = read_file(path);
	if (!lines)
		return (0);
	if (!check_lines(lines)
		|| !parse_textures(cub, lines)
		|| !parse_colors(cub, lines)
		|| !parse_map(cub, lines)
		|| !check_map(cub))
		return (ft_arrfree(lines), 0);
	ft_arrfree(lines);
	return (1);
}
