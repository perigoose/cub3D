/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: csimonne <csimonne@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/15 18:55:32 by csimonne          #+#    #+#             */
/*   Updated: 2026/05/15 18:55:33 by csimonne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(int ac, char **av)
{
	t_cub	map;

	ft_bzero(&map, sizeof(t_cub));
	if (file_name_and_validity_check(ac, av))
		return (1);
	if (!parsing_file(&map, av[1]))
		return (free_cub_struct(&map), 1);

	printf("NO : %s\nSO : %s\nWE : %s\nEA : %s\n"
		, map.no_texture, map.so_texture,
		map.we_texture, map.ea_texture);
	printf("Floor : %d, %d, %d\nCeiling : %d, %d, %d\n"
		, map.floor_color[0], map.floor_color[1], map.floor_color[2]
		, map.ceiling_color[0], map.ceiling_color[1], map.ceiling_color[2]);
	free_cub_struct(&map);
	return (0);
}
