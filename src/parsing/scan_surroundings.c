/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scan_surroundings.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 23:34:12 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/18 23:34:13 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	is_void(char **map, int i, int y)
{
	// Si on sort du tableau en haut ou en bas
	if (i < 0 || map[i] == NULL)
		return (1);
	// Si on sort de la ligne à gauche, à droite
	if (y < 0 || map[i][y] == '\0' || map[i][y] == '\n')
		return (1);
	return (0);
}

int scan_surroundings(char **map, int i, int y)
{
	if (is_void(map, i - 1, y)
		|| is_void(map, i, y - 1)
		|| is_void(map, i, y + 1)
		|| is_void(map, i + 1, y))
			return (err_hub(0, "in <verify_map.c> <map_is_closed> "
				"<scan_surroundings> : Map is not closed, "
				"check your walls !\n"), 0);
	if (is_void(map, i - 1, y - 1)
		|| is_void(map, i - 1, y + 1)
		|| is_void(map, i + 1, y - 1)
		|| is_void(map, i + 1, y + 1))
			return (err_hub(0, "in <verify_map.c> <map_is_closed> "
				"<scan_surroundings> : Map is not closed, "
				"check your diagonals !\n"), 0);
	return (1);
}
