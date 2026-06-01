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

int	main(int argc, char **argv)
{
	t_cub	map_data;

	ft_bzero(&map_data, sizeof(t_cub));
	ft_memset(map_data.floor_color, -1, sizeof(int) * 3);
	ft_memset(map_data.ceiling_color, -1, sizeof(int) * 3);
	if (file_name_and_validity_check(argc, argv))
		return (1);
	if (!parse_file(&map_data, argv[1]))
		return (free_cub_struct(&map_data), 1);
	free_cub_struct(&map_data);
	return (0);
}


