/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/05 11:50:01 by lrussier          #+#    #+#             */
/*   Updated: 2026/06/05 11:50:01 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	put_pixel(t_img *img, int x, int y, int color)
{
	int		pixel_size;
	char	*pixel;

	pixel_size = (img->bpp / 8);
	pixel = img->pixbuf + (y * img->line_len + x * pixel_size);
	*(int *)pixel = color;
}

static int	rgb_to_int(const int rgb[3])
{
	return (rgb[R] << 16 | rgb[G] << 8 | rgb[B]);
}

static void	show_loaded_textures(t_cub *cub)
{
	int	i;
	int	x;
	int	y;

	i = 0;
	while (i < 4)
	{
		x = WIN_WIDTH / 2 - cub->tex[i].width + (i % 2) * cub->tex[i].width;
		y = WIN_HEIGHT / 2 - cub->tex[i].height + (i / 2) * cub->tex[i].height;
		mlx_put_image_to_window(cub->mlx, cub->win, cub->tex[i].ptr, x, y);
		i++;
	}
}

int	render_frame(t_cub *cub)
{
	int	x;
	int	y;

	y = 0;
	while (y < WIN_HEIGHT)
	{
		x = 0;
		while (x < WIN_WIDTH)
		{
			if (y < WIN_HEIGHT / 2)
				put_pixel(&cub->frame, x, y, rgb_to_int(cub->ceiling_color));
			else
				put_pixel(&cub->frame, x, y, rgb_to_int(cub->floor_color));
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(cub->mlx, cub->win, cub->frame.ptr, 0, 0);
	show_loaded_textures(cub);
	return (1);
}
