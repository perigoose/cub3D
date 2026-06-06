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

static char	*get_filename_raw(char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == '/')
		{
			while (s[i] == '/')
				i++;
			if (s[i])
			{
				s += i;
				i = 0;
			}
			else
				return (s);
		}
		i++;
	}
	return (s);
}

static int	check_filename(char *s)
{
	size_t	y;

	y = 0;
	if (!s)
		return (err_hub(2, NULL), 0);
	s = get_filename_raw(s);
	if (!s)
		return (err_hub(2, NULL), 0);
	y = ft_strlen(s);
	if (y < 5 || s[y - 4] != '.' || !s[y - 5])
		return (err_hub(5, NULL), 0);
	return (1);
}

static int	check_file_validity(char *filename)
{
	int		fd;
	ssize_t	ret;
	char	temp[1];

	if (!filename)
		return (0);
	fd = 0;
	ret = 0;
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (err_hub(3, NULL), 0);
	ret = read(fd, temp, 1);
	if (ret <= 0)
		return (err_hub(4, NULL), 0);
	close (fd);
	return (1);
}

int	file_name_and_validity_check(int argc, char **argv)
{
	if (argc != 2)
		return (err_hub(1, NULL));
	if (!check_filename(argv[1]))
		return (1);
	if (!check_file_validity(argv[1]))
		return (1);
	return (0);
}
