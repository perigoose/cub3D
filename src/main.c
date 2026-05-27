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
#include <stdio.h>

int	main(int ac, char **av)
{
	t_cub	map_data;

	ft_bzero(&map_data, sizeof(t_cub));
	if (file_name_and_validity_check(ac, av))
		return (1);
	if (!parse_file(&map_data, av[1]))
		return (free_cub_struct(&map_data), 1);

	for (int i = 0; map_data.map[i]; i++)
		printf("%s", map_data.map[i]);
	free_cub_struct(&map_data);
	return (0);
}

/* 

	printf("NO : %s\nSO : %s\nWE : %s\nEA : %s\n"
		, map_data.no_texture, map_data.so_texture,
		map_data.we_texture, map_data.ea_texture);
	printf("Floor : %d, %d, %d\nCeiling : %d, %d, %d\n"
		, map_data.floor_color[0], map_data.floor_color[1], map_data.floor_color[2]
		, map_data.ceiling_color[0], map_data.ceiling_color[1], map_data.ceiling_color[2]);
*/