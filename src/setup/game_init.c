/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/05 11:45:25 by lrussier          #+#    #+#             */
/*   Updated: 2026/06/05 11:45:25 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	mlx_failure(t_cub *cub, char *message)
{
	error(message);
	game_close(cub, 1);
}

static void	setup_hooks(t_cub *cub)
{
	mlx_hook(cub->win, EV_KEYDOWN, MASK_KEYDOWN, on_keydown, cub);
	mlx_hook(cub->win, EV_KEYUP, MASK_KEYUP, on_keyup, cub);
	mlx_hook(cub->win, EV_MOUSEMOVE, MASK_MOUSEMOVE, on_mouse, cub);
	mlx_hook(cub->win, EV_DESTROY, 0, on_destroy, cub);
	mlx_loop_hook(cub->mlx, render_frame, cub);
}

void	game_init(t_cub *cub)
{
	cub->mlx = mlx_init();
	if (!cub->mlx)
		mlx_failure(cub, "MLX: init failed");
	cub->win = mlx_new_window(cub->mlx, WIDTH, HEIGHT, "cub3D");
	if (!cub->win)
		mlx_failure(cub, "MLX: window creation failed");
	cub->frame.ptr = mlx_new_image(cub->mlx, WIDTH, HEIGHT);
	if (!cub->frame.ptr)
		mlx_failure(cub, "MLX: image creation failed");
	cub->frame.pixbuf = mlx_get_data_addr(cub->frame.ptr,
			&cub->frame.bpp, &cub->frame.line_len, &cub->frame.endian);
	if (!load_textures(cub))
		mlx_failure(cub, "Textures: invalid .xpm file");
	cub->need_redraw = 1;
}

void	game_run(t_cub *cub)
{
	game_init(cub);
	setup_hooks(cub);
	mlx_loop(cub->mlx);
}
