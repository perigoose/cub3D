/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_name_and_validity.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/15 20:33:39 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/15 20:33:41 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	file_name_and_validity_check(int ac, char **av)
{
	if (ac != 2)
		return (parsing_error_hub(1, NULL), 1);
	if (!check_filename(av[1]))
		return (parsing_error_hub(2, NULL), 1);
	if (!check_file_validity(av[1]))
		return (parsing_error_hub(3, NULL), 1);
	return (0);
}
