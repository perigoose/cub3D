/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hub_parse_file.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 22:59:52 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/18 22:59:53 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	parse_file(t_cub *map_data, char *av)
{
	if (!parse_textures(map_data, av, -1, NULL))
		return (0);
	if (!parse_colors(map_data, av, -1))
		return (0);
	if (!parse_map(map_data, av, count_lines(av, 0, 0, 0)))
		return (0);
	if (!verify_map(map_data->map))
		return (0);
	// for	(int i = 0; map_data->map[i]; i++)
	// 	printf("%s\n", map_data->map[i]);

	return (1);
}
