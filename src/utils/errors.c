/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/15 18:58:24 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/15 18:58:25 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	parsing_error(int idx)
{
	if (idx == 1)
		ft_putendl_fd("Usage: ./cub3D <path/to/map.cub>", 2);
	if (idx == 2)
		ft_putendl_fd("File: file does not exist, or invalid access rights", 2);
	if (idx == 3)
		ft_putendl_fd("File: empty file", 2);
	if (idx == 4)
		ft_putendl_fd("File: invalid filename (must be <*.cub>)", 2);
	if (idx == 5)
		ft_putendl_fd("Parsing: missing/wrong texture instructions", 2);
	if (idx == 6)
		ft_putendl_fd("Map: player is in 0 or more than 1 location", 2);
	if (idx == 7)
		ft_putendl_fd("Map: no map found.", 2);
	if (idx == 8)
		ft_putendl_fd("Map: additional content after map", 2);
	if (idx == 9)
		ft_putendl_fd(": open failed.", 2);
	if (idx == 10)
		ft_putendl_fd(": malloc failed", 2);
}

int	err_hub(int idx, char *message)
{
	ft_putendl_fd("Error", 2);
	if (idx == 0)
		ft_putendl_fd(message, 2);
	else if (idx >= 1 && idx <= 10)
		parsing_error(idx);
	else
		ft_putendl_fd("dev: bad err index, see " __FILE__, 2);
	return (0);
}
