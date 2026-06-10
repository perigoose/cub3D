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
	return (rgb[0] << 16 | rgb[1] << 8 | rgb[2]);
}

static int	has_state_changed(t_cub *cub)
{
	return (cub->keys.w
		|| cub->keys.s
		|| cub->keys.a
		|| cub->keys.d
		|| cub->keys.left
		|| cub->keys.right
		|| cub->need_redraw);
}

static void	draw_background(t_cub *cub)
{
	int	x;
	int	y;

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
}

int	render_frame(t_cub *cub)
{
	int	x;

	if (!has_state_changed(cub))
		return (0);
	update_player(cub);
	draw_background(cub);
	x = 0;
	while (x < WIDTH)
		cast_ray(cub, x++);
	draw_minimap(cub);
	mlx_put_image_to_window(cub->mlx, cub->win, cub->frame.ptr, 0, 0);
	cub->need_redraw = 0;
	return (1);
}
