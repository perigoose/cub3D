/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/05 13:33:08 by lrussier          #+#    #+#             */
/*   Updated: 2026/06/05 13:33:08 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "libft.h"

static int	count_lines(char *filename)
{
	int		n;
	int		fd;
	char	*line;

	n = 0;
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (err_hub(11, "in "__FILE__), 0);
	line = get_next_line(fd);
	while (line)
	{
		n++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (n);
}

char	**read_file(char *path)
{
	int		n;
	int		fd;
	char	**lines;
	char	*line;

	n = count_lines(path);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (err_hub(11, "in " __FILE__), NULL);
	lines = ft_calloc((n + 1), sizeof(char *));
	if (!lines)
		return (close(fd), NULL);
	n = 0;
	line = get_next_line(fd);
	while (line)
	{
		lines[n++] = line;
		line = get_next_line(fd);
	}
	close(fd);
	return (lines);
}
