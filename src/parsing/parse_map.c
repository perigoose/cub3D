/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 22:59:52 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/28 11:56:44 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_map_row(const char *line)
{
	int	i;
	int	has_content;

	i = 0;
	has_content = 0;
	while (line[i])
	{
		if (!ft_isinset(line[i], "01NSWE \t"))
			return (0);
		if (!ft_isinset(line[i], " \t"))
			has_content = 1;
		i++;
	}
	return (has_content);
}

int	is_blank_line(const char *line)
{
	int	i;

	i = 0;
	while (ft_isinset(line[i], " \t"))
		i++;
	return (line[i] == '\0');
}

static int	copy_map(t_cub *cub, char **lines, int start, int end)
{
	int	i;

	cub->map = ft_calloc(end - start + 1, sizeof(char *));
	if (!cub->map)
		return (error("malloc failed"));
	i = 0;
	while (start < end)
	{
		cub->map[i] = ft_strdup(lines[start]);
		if (!cub->map[i])
		{
			ft_arrfree(cub->map);
			cub->map = NULL;
			return (error("malloc failed"));
		}
		start++;
		i++;
	}
	return (1);
}

static int	validate_map_block(char **lines, int start, int end)
{
	while (start < end)
	{
		if (ft_strchr(lines[start], '\t'))
			return (error("Map: tabs not allowed in maps (use spaces)"));
		if (!is_map_row(lines[start]))
			return (error("Map: invalid character"));
		start++;
	}
	return (1);
}

int	parse_map(t_cub *cub, char **lines)
{
	int	start;
	int	end;
	int	i;

	start = 0;
	while (lines[start] && !is_map_row(lines[start]))
		start++;
	if (!lines[start])
		return (error("Map: no map found"));
	end = start;
	while (lines[end] && !is_blank_line(lines[end]))
		end++;
	i = end;
	while (lines[i] && is_blank_line(lines[i]))
		i++;
	if (lines[i] && is_map_row(lines[i]))
		return (error("Map: empty line inside map"));
	if (lines[i])
		return (error("Map: map must be the last element of the file"));
	if (!validate_map_block(lines, start, end))
		return (0);
	return (copy_map(cub, lines, start, end));
}
