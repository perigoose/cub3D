/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hub_parse_file.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 22:59:52 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/28 11:56:14 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	count_lines(char *filename)
{
	char	*line;
	int		fd;
	int		cnt;

	fd = open(filename, O_RDONLY);
	cnt = 0;
	if (fd < 0)
		return (err_hub(11, "in "__FILE__), 0);
	line = get_next_line(fd);
	while (line)
	{
		cnt++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (cnt);
}

int	parse_file(t_cub *cub, char *av)
{
	if (!parse_textures(cub, av, -1, NULL))
		return (0);
	if (!parse_colors(cub, av, -1))
		return (0);
	if (!parse_map(cub, av, count_lines(av)))
		return (0);
	if (!verify_map(cub))
		return (0);
	return (1);
}
