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

static int	look_for_valid_lines(const char *line)
{
	int	i;

	i = 0;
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

static char	**fill_in_valid_lines(char **m, char **new_m, int i, int nu_lines)
{
	int	y;

	y = 0;
	while (m[i] && i > 0 && look_for_valid_lines(m[i]))
	{
		nu_lines++;
		i--;
	}
	if (m[i] && m[i][0] != '\n')
		return (ft_arrfree(m), err_hub(14, "in <fill_in_valid_lines>"), NULL);
	new_m = malloc(sizeof (char *) * (nu_lines + 1));
	if (!new_m)
		return (ft_arrfree(m), err_hub(10, "in <fill_in_valid_lines>"), NULL);
	ft_bzero(new_m, sizeof (char *) * (nu_lines + 1));
	while (nu_lines-- > 0)
	{
		new_m[y++] = ft_strdup(m[i + 1]);
		i++;
	}
	return (ft_arrfree(m), new_m);
}

int	parse_map(t_cub *cub, char **lines)
{
	size_t	n;

	cub->map = ft_arrdup(lines);
	if (!cub->map)
		return (0);
	n = ft_arrlen(cub->map);
	cub->map = fill_with_valid_lines(cub->map, NULL, n - 1, 0);
	if (!cub->map)
		return (0);
	return (1);
}
