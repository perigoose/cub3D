/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_lines.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/08 19:05:56 by lrussier          #+#    #+#             */
/*   Updated: 2026/06/08 19:06:34 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_element(const char *line)
{
	return (is_id(line, "NO", 2)
		|| is_id(line, "SO", 2)
		|| is_id(line, "WE", 2)
		|| is_id(line, "EA", 2)
		|| is_id(line, "F", 1)
		|| is_id(line, "C", 1));
}

int	check_lines(char **lines)
{
	int	i;

	i = 0;
	while (lines[i])
	{
		if (!is_blank_line(lines[i])
			&& !is_map_row(lines[i])
			&& !is_element(lines[i]))
			return (error("File: Unknown line in file"));
		i++;
	}
	return (1);
}
