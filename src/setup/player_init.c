/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_init.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/07 00:26:26 by lrussier          #+#    #+#             */
/*   Updated: 2026/06/07 00:26:26 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// Sets the facing vector + camera plane (perpendicular to dir, ~66 deg FOV).
// TODO: change plane_len to a MACRO?
static void	set_orientation(t_player *p, char c)
{
	double	plane_len;

	plane_len = 0.66;
	p->dir_x = (c == 'E') - (c == 'W');
	p->dir_y = (c == 'S') - (c == 'N');
	p->plane_x = -p->dir_y * plane_len;
	p->plane_y = p->dir_x * plane_len;
}

void	set_player(t_player *p, int x, int y, char c)
{
	p->x = x + 0.5;
	p->y = y + 0.5;
	set_orientation(p, c);
}
