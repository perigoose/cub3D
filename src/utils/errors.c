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

static void	parsing_error_1(int idx)
{
	if (idx == 1)
		ft_putstr_fd("Usage: ./cub3D <path_to_map.cub>", 2);
	if (idx == 2)
		ft_putstr_fd("File : invalid file name.", 2);
	if (idx == 3)
		ft_putstr_fd("File : not an existing file / invalid access rights", 2);
	if (idx == 4)
		ft_putstr_fd("File : empty file.", 2);
	if (idx == 5)
		ft_putstr_fd("File : invalid file. filename must be <*.cub>.", 2);
	if (idx == 6)
		ft_putstr_fd("<final_check_for_errors> Parsing colours : "
			"missing/wrong map instructions.", 2);
	if (idx == 7)
		ft_putstr_fd("<final_check_for_errors> Parsing colours : "
			"empty value, something went wrong in parsing.", 2);
	if (idx == 8)
		ft_putstr_fd("Invalid map : player position is invalid.", 2);
	if (idx == 9)
		ft_putstr_fd("BEWARE : Your map has some invalid characters. "
			"This program will now try to open a truncated version !", 2);
}

static void	parsing_error_2(int idx, char *message)
{
	ft_putstr_fd(message, 2);
	if (idx == 10)
		ft_putstr_fd(": malloc failed", 2);
	if (idx == 11)
		ft_putstr_fd(": open failed.", 2);
	if (idx == 12)
		ft_putstr_fd(": GNL or Read error encountered.", 2);
	if (idx == 13)
		ft_putstr_fd(": file-> map is not valid.", 2);
	if (idx == 14)
		ft_putstr_fd(": Invalid map : must contain exactly 1 player "
			"starting position (N, S, E or W).", 2);
	if (idx == 15)
		ft_putstr_fd(": character might be outside the map ,"
						"or map is not closed.", 2);
	if (idx == 16)
		ft_putstr_fd(": colors > negative value not allowed.", 2);
}

int	err_hub(int idx, char *message)
{
	ft_putstr_fd("Error\n", 2);
	if (idx == 0)
		return (ft_putstr_fd(message, 1), 1);
	else if (idx >= 1 && idx <= 9)
		return ((parsing_error_1(idx)), write(1, "\n", 1), 1);
	else if (idx >= 10 && idx <= 20)
		return ((parsing_error_2(idx, message)), write(1, "\n", 1), 1);
	else
		return (ft_putstr_fd ("message to dev : "
				"IDX for ERRORS starts from <1> or <0 + message>, "
				"or <10->20 + message>, check <errors.c>.\n", 1), 1);
	return (0);
}
