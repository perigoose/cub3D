/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_textures.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/05 11:55:51 by lrussier          #+#    #+#             */
/*   Updated: 2026/06/05 11:55:51 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	load_textures(t_cub *cub)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		cub->tex[i].ptr = mlx_xpm_file_to_image(cub->mlx, cub->tex_path[i],
				&cub->tex[i].width, &cub->tex[i].height);
		if (!cub->tex[i].ptr)
			return (error("Textures: failed to load (bad path or not .xpm)"));
		cub->tex[i].pixbuf = mlx_get_data_addr(cub->tex[i].ptr,
				&cub->tex[i].bpp, &cub->tex[i].line_len, &cub->tex[i].endian);
		i++;
	}
	return (1);
}
