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
#include "libft.h"

int	main(int argc, char **argv)
{
	t_cub	cub;
	int		i;

	ft_bzero(&cub, sizeof(t_cub));
	ft_memset(cub.floor_color, -1, sizeof(int) * 3);
	ft_memset(cub.ceiling_color, -1, sizeof(int) * 3);
	ft_memset(cub.player_pos, -1, sizeof(int) * 2);
	if (file_name_and_validity_check(argc, argv))
		return (1);
	if (!parse_file(&cub, argv[1]))
		return (free_cub(&cub), 1);
	i = 0;
	while (cub.map[i])
		ft_printf("%s", cub.map[i++]);
	game_run(&cub);
	return (0);
}
