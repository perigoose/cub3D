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

#include "parsing.h"

static int	is_map_row(const char *line)
{
	int	i;
	int	has_content;

	i = 0;
	has_content = 0;
	while (line[i])
	{
		if (!ft_strchr(" 01NSWE\t\n", line[i]))
			return (0);
		if (!ft_strchr(" \t\n", line[i]))
			has_content = 1;
		i++;
	}
	return (has_content);
}

static int	is_blank(const char *line)
{
	int	i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t' || line[i] == '\n')
		i++;
	return (line[i] == '\0');
}

static int	copy_map(t_cub *cub, char **lines, int start, int end)
{
	int	i;

	cub->map = ft_calloc(end - start + 1, sizeof(char *));
	if (!cub->map)
		return (err_hub(10, "in <parse_map>"));
	i = 0;
	while (start < end)
	{
		cub->map[i] = ft_strdup(lines[start++]);
		if (!cub->map[i++])
		{
			ft_arrfree(cub->map);
			cub->map = NULL;
			return (err_hub(10, "in <parse_map>"));
		}
	}
	return (1);
}

static int	validate_map_block(char **lines, int start, int end)
{
	while (start < end)
	{
		if (is_blank(lines[start]))
			return (err_hub(0, "map: empty line inside map"));
		if (!is_map_row(lines[start]) || ft_strchr(lines[start], '\t'))
			return (err_hub(0, "map: invalid character"));
		start++;
	}
	return (1);
}

int	parse_map(t_cub *cub, char **lines)
{
	int	start;
	int	end;

	start = 0;
	while (lines[start] && !is_map_row(lines[start]))
		start++;
	if (!lines[start])
		return (err_hub(7, "in <parse_map>"));
	end = (int)ft_arrlen(lines);
	while (end > start && is_blank(lines[end - 1]))
		end--;
	if (!validate_map_block(lines, start, end))
		return (0);
	return (copy_map(cub, lines, start, end));
}
