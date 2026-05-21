/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_file_validity.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/15 20:33:39 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/15 20:33:41 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	check_file_validity(char *filename)
{
	int		fd;
	int		red;
	char	temp[1];

	if (!filename)
		return (0);
	fd = 0;
	red = 0;
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (parsing_error_hub(3, NULL), 0);
	red = read(fd, temp, 1);
	if (red <= 0)
	{
		return (parsing_error_hub(4, NULL), 0);
	}
	close (fd);
	return (1);
}
