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

static int	parsing_error_1(int idx)
{
	if (idx == 1)
		ft_putendl_fd("Usage: ./cub3D <path_to_map.cub>", 2);
	if (idx == 2)
		ft_putendl_fd("File : invalid file name.", 2);
	if (idx == 3)
		ft_putendl_fd("File : not an existing file / invalid access rights", 2);
	if (idx == 4)
		ft_putendl_fd("File : empty file.", 2);
	if (idx == 5)
		ft_putendl_fd("File : invalid file. filename must be <*.cub>.", 2);
	if (idx == 6)
		ft_putendl_fd("<final_check_for_errors> Parsing colors : "
			"missing/wrong map instructions.", 2);
	if (idx == 7)
		ft_putendl_fd("<final_check_for_errors> Parsing colors : "
			"empty value, something went wrong in parsing.", 2);
	if (idx == 8)
		ft_putendl_fd("Invalid map : player position is invalid.", 2);
	if (idx == 9)
		ft_putendl_fd("BEWARE : Your map has some invalid characters. "
			"This program will now try to open a truncated version !", 2);
	return (1);
}

static int	parsing_error_2(int idx, char *message)
{
	ft_putendl_fd(message, 2);
	if (idx == 10)
		ft_putendl_fd(": malloc failed", 2);
	if (idx == 11)
		ft_putendl_fd(": open failed.", 2);
	if (idx == 12)
		ft_putendl_fd(": GNL or Read error encountered.", 2);
	if (idx == 13)
		ft_putendl_fd(": file-> map is not valid.", 2);
	if (idx == 14)
		ft_putendl_fd(": Invalid map : must contain exactly 1 player "
			"starting position (N, S, E or W).", 2);
	if (idx == 15)
		ft_putendl_fd(": character might be outside the map ,"
			"or map is not closed.", 2);
	if (idx == 16)
		ft_putendl_fd(": colors > negative value not allowed.", 2);
	return (1);
}

int	err_hub(int idx, char *message)
{
	ft_putendl_fd("Error", 2);
	if (idx == 0)
		return (ft_putendl_fd(message, 1), 1);
	else if (idx >= 1 && idx <= 9)
		return (parsing_error_1(idx));
	else if (idx >= 10 && idx <= 20)
		return (parsing_error_2(idx, message));
	else
		return (ft_putendl_fd ("message to dev : "
				"IDX for ERRORS starts from <1> or <0 + message>, "
				"or <10->20 + message>, check " __FILE__, 1), 1);
	return (0);
}
