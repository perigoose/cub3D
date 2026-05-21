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
			": empty value, something went wrong in parsing.", 2);
}

int	parsing_error_hub(int idx, char *message)
{
	ft_putstr_fd("Error\n", 2);
	if (idx == 0)
		return (ft_putstr_fd(message, 1), 1);
	else if (idx >= 1 && idx <= 7)
		return ((parsing_error_1(idx)), write(1, "\n", 1), 1);
	else
		return (ft_putstr_fd ("message to dev : "
				"IDX for ERRORS starts from <1> or <0 + message>, "
				"check <errors.c>.\n", 1), 1);
	return (0);
}
