/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hub_parse_file.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 22:59:52 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/28 11:56:14 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	parse_file(t_cub *map_data, char *av)
{
	if (!parse_textures(map_data, av, -1, NULL))
		return (0);
	if (!parse_colors(map_data, av, -1))
		return (0);
	if (!parse_map(map_data, av, count_lines(av)))
		return (0);
	if (!verify_map(map_data->map))
		return (0);
	// int i = 0;
	// while (map_data->map[i])
	// 	ft_printf("%s\n", map_data->map[i++]);
	return (1);
}
