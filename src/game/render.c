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

void	put_pixel(t_img *img, int x, int y, int color)
{
	int		pixel_size;
	char	*pixel;

	if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT)
		return ;
	pixel_size = (img->bpp / 8);
	pixel = img->pixbuf + (y * img->line_len + x * pixel_size);
	*(int *)pixel = color;
}

static int	rgb_to_int(const int rgb[3])
{
	return (rgb[R] << 16 | rgb[G] << 8 | rgb[B]);
}

int	render_frame(t_cub *cub)
{
	int	x;
	int	y;

	update_player(cub);
	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			if (y < HEIGHT / 2)
				put_pixel(&cub->frame, x, y, rgb_to_int(cub->ceiling_color));
			else
				put_pixel(&cub->frame, x, y, rgb_to_int(cub->floor_color));
			x++;
		}
		y++;
	}
	x = 0;
	while (x < WIDTH)
		cast_ray(cub, x++);
	draw_minimap(cub);
	mlx_put_image_to_window(cub->mlx, cub->win, cub->frame.ptr, 0, 0);
	return (1);
}
