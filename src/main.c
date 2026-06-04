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

#include "mlx.h"
#include "libft.h"
#include <stdlib.h>

/*
** Initialise la MiniLibX, crée la fenêtre et l'image de rendu principal.
** Retourne 0 en cas de succès, 1 en cas d'erreur.
*/
// int	init_mlx(t_cub *cube)
// {
// 	// 1. Connexion au serveur graphique
// 	cube->mlx = mlx_init();
// 	if (cube->mlx == NULL)
// 		return (1);
// 	// 2. Création de la fenêtre (Ex: 1024x768)
// 	cube->win = mlx_new_window(cube->mlx, 1024, 768, "cub3D");
// 	if (cube->win == NULL)
// 		return (1);
// 	// 3. Création de l'image de rendu (Buffer pour éviter le flickering)
// 	cube->img.img_ptr = mlx_new_image(cube->mlx, 1024, 768);
// 	if (cube->img.img_ptr == NULL)
// 		return (1);
// 	// 4. Récupération de l'adresse des pixels de l'image
// 	cube->img.addr = mlx_get_data_addr(cube->img.img_ptr,
// 			&cube->img.bpp, &cube->img.line_len, &cube->img.endian);
// 	return (0);
// }

// static void print_debugg(t_cub map_data)
// {
// 	int		i;
// 	i = 0;

// 	ft_printf("NO : %sSO : %sWE : %sEA : %s\n",
// 	map_data.no_texture, map_data.so_texture,
// 	map_data.we_texture, map_data.ea_texture);
// 	ft_printf("Floor : %d, %d, %d\nCeiling : %d, %d, %d\n\n",
// 	map_data.floor_color[0], map_data.floor_color[1],
// 	map_data.floor_color[2], map_data.ceiling_color[0],
// 	map_data.ceiling_color[1], map_data.ceiling_color[2]);
// 	while (map_data.map[i])
// 		ft_printf("%s", map_data.map[i++]);
// 	ft_printf("\n\n");
// 	i = 0;
// 	while (i < 2)
// 		ft_printf("Player pos : %d\n", map_data.player_pos[i++]);
// 	ft_printf("Player direction : %c\n", map_data.player_nswe);
// }

int	main(int ac, char **av)
{
	t_cub	map_data;

	ft_bzero(&map_data, sizeof(t_cub));
	ft_memset(map_data.floor_color, -1, sizeof(int) * 3);
	ft_memset(map_data.ceiling_color, -1, sizeof(int) * 3);
	ft_memset(map_data.player_pos, -1, sizeof(int) * 2);
	map_data.player_nswe = '0';
	if (file_name_and_validity_check(ac, av))
		return (1);
	if (!parse_file(&map_data, av[1]))
		return (free_cub_struct(&map_data), 1);
	free_cub_struct(&map_data);
	return (0);
}
// print_debugg(map_data);
// init_mlx(&map_data);
