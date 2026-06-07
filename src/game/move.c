/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/07 20:11:29 by lrussier          #+#    #+#             */
/*   Updated: 2026/06/07 20:11:29 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// Per-axis collision: commit each axis only if its target cell is floor.
// Sliding along walls comes for free (one axis can move if the other can't).
static void	try_move(t_cub *cub, double nx, double ny)
{
	if (cub->map[(int)cub->player.y][(int)nx] == '0')
		cub->player.x = nx;
	if (cub->map[(int)ny][(int)cub->player.x] == '0')
		cub->player.y = ny;
}

// Accumulates a move vector: WS = forward/back (along dir),
// AD = strafe (perpendicular to dir).
static void	accum_move(t_keys *k, t_player *p, double *dx, double *dy)
{
	if (k->w)
	{
		*dx += p->dir_x * MOVE_SPEED;
		*dy += p->dir_y * MOVE_SPEED;
	}
	if (k->s)
	{
		*dx -= p->dir_x * MOVE_SPEED;
		*dy -= p->dir_y * MOVE_SPEED;
	}
	if (k->a)
	{
		*dx += p->dir_y * MOVE_SPEED;
		*dy -= p->dir_x * MOVE_SPEED;
	}
	if (k->d)
	{
		*dx -= p->dir_y * MOVE_SPEED;
		*dy += p->dir_x * MOVE_SPEED;
	}
}

// Rotates dir and plane by angle `a` (2D rotation matrix).
void	rotate(t_player *p, double a)
{
	double	old_dx;
	double	old_px;

	old_dx = p->dir_x;
	p->dir_x = p->dir_x * cos(a) - p->dir_y * sin(a);
	p->dir_y = old_dx * sin(a) + p->dir_y * cos(a);
	old_px = p->plane_x;
	p->plane_x = p->plane_x * cos(a) - p->plane_y * sin(a);
	p->plane_y = old_px * sin(a) + p->plane_y * cos(a);
}

void	update_player(t_cub *cub)
{
	t_player	*p;
	double		dx;
	double		dy;

	p = &cub->player;
	dx = 0;
	dy = 0;
	accum_move(&cub->keys, p, &dx, &dy);
	try_move(cub, p->x + dx, p->y + dy);
	if (cub->keys.left)
		rotate(p, -ROT_SPEED);
	if (cub->keys.right)
		rotate(p, ROT_SPEED);
}
