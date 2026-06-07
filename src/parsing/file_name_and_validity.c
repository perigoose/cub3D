/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_name_and_validity.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/15 20:33:39 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/28 11:56:10 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static char	*get_basename(char *path)
{
	char	*slash;

	slash = ft_strrchr(path, '/');
	if (slash)
		return (slash + 1);
	return (path);
}

// File must be "<name>.cub", with at least 1 char before ".cub".
static int	has_cub_extension(char *path)
{
	char	*basename;
	size_t	len;

	basename = get_basename(path);
	len = ft_strlen(basename);
	if (len < 5 || ft_strncmp(basename + len - 4, ".cub", 4))
		return (err_hub(4, NULL));
	return (1);
}

// Opens the file and confirms it is non-empty.
static int	is_readable_nonempty(char *path)
{
	int		fd;
	char	c;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (err_hub(2, NULL));
	if (read(fd, &c, 1) <= 0)
		return (close(fd), err_hub(3, NULL));
	close (fd);
	return (1);
}

int	file_name_and_validity_check(int argc, char *path)
{
	if (argc != 2)
		return (err_hub(1, NULL));
	if (!has_cub_extension(path))
		return (0);
	if (!is_readable_nonempty(path))
		return (0);
	return (1);
}
