/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   controls.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/01 14:22:42 by lrussier          #+#    #+#             */
/*   Updated: 2026/06/05 11:50:44 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// TODO: remove before evaluation
#ifdef __APPLE__
# define MOUSE_MOVE(cub, x, y) mlx_mouse_move((cub)->win, (x), (y))
#elif __linux__
# define MOUSE_MOVE(cub, x, y) mlx_mouse_move((cub)->mlx, (cub)->win, (x), (y))
#else
# error "Unsupported OS"
#endif

int	on_keydown(int keycode, t_cub *cub)
{
	if (keycode == KEY_ESC)
		game_close(cub, 0);
	else if (keycode == KEY_W)
		cub->keys.w = 1;
	else if (keycode == KEY_S)
		cub->keys.s = 1;
	else if (keycode == KEY_A)
		cub->keys.a = 1;
	else if (keycode == KEY_D)
		cub->keys.d = 1;
	else if (keycode == KEY_LEFT)
		cub->keys.left = 1;
	else if (keycode == KEY_RIGHT)
		cub->keys.right = 1;
	return (0);
}

int	on_keyup(int keycode, t_cub *cub)
{
	if (keycode == KEY_W)
		cub->keys.w = 0;
	else if (keycode == KEY_S)
		cub->keys.s = 0;
	else if (keycode == KEY_A)
		cub->keys.a = 0;
	else if (keycode == KEY_D)
		cub->keys.d = 0;
	else if (keycode == KEY_LEFT)
		cub->keys.left = 0;
	else if (keycode == KEY_RIGHT)
		cub->keys.right = 0;
	else if (keycode == KEY_M)
		cub->mouse_on = !cub->mouse_on;
	return (0);
}

// Rotates by horizontal offset from window center, then recenters the
// cursor so it never escapes the window. The recenter fires another motion
// event with dx=0, which is a harmless no-op (no infinite loop).
int	on_mouse(int x, int y, t_cub *cub)
{
	int	mouse_offset;

	(void)y;
	if (!cub->mouse_on)
		return (0);
	mouse_offset = x - WIDTH / 2;
	if (mouse_offset != 0)
	{
		rotate(&cub->player, mouse_offset * MOUSE_SENS);
		cub->need_redraw = 1;
		MOUSE_MOVE(cub, WIDTH / 2, HEIGHT / 2);
	}
	return (0);
}
